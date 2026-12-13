#include "Precomp.h"
#include "HexagonNpuUpscaler.h"
#include "VulkanRenderDevice.h"
#include "RuneVisualEffects.h"

#ifndef __ANDROID__

struct HexagonNpuUpscaler::Impl
{
	std::string status = "Android only";
};

HexagonNpuUpscaler::HexagonNpuUpscaler(VulkanRenderDevice*) : impl(std::make_unique<Impl>()) {}
HexagonNpuUpscaler::~HexagonNpuUpscaler() = default;
bool HexagonNpuUpscaler::EnsureReady(int, int, int, int) { return false; }
bool HexagonNpuUpscaler::IsReady() const { return false; }
bool HexagonNpuUpscaler::HasCompletedOutput() const { return false; }
void HexagonNpuUpscaler::RecordPrepass(VulkanCommandBuffer*, VulkanImage*, VulkanImageView*, int) {}
void HexagonNpuUpscaler::RecordPostpass(VulkanCommandBuffer*, int) {}
VulkanDescriptorSet* HexagonNpuUpscaler::GetPresentDescriptorSet() { return nullptr; }
void HexagonNpuUpscaler::KickAsync(int) {}
void HexagonNpuUpscaler::WaitSlot(int) {}
void HexagonNpuUpscaler::ResetPipelineState() {}
void HexagonNpuUpscaler::SetPendingFrameSlots(int, int) {}
void HexagonNpuUpscaler::OnGpuIdleAfterWait() {}
void HexagonNpuUpscaler::OnBeforeGpuSubmit() {}
double HexagonNpuUpscaler::LastInferenceMs() const { return 0.0; }
const std::string& HexagonNpuUpscaler::StatusMessage() const { return impl->status; }

#else // __ANDROID__

#include <surrealgpu/vulkanbuilders.h>
#include <surrealgpu/vulkandevice.h>
#include <surrealgpu/vulkanobjects.h>

#include <android/dlext.h>
#include <android/hardware_buffer.h>
#include <vulkan/vulkan_android.h>
#include <android/log.h>
#include <dlfcn.h>
#include <pthread.h>
#include <sched.h>
#include <sys/mman.h>
#include <sys/socket.h>
#include <unistd.h>

#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <thread>
#include <vector>

#define NPU_TAG "OpenRuneNPU"
#define NPU_LOGI(...) __android_log_print(ANDROID_LOG_INFO, NPU_TAG, __VA_ARGS__)
#define NPU_LOGW(...) __android_log_print(ANDROID_LOG_WARN, NPU_TAG, __VA_ARGS__)
#define NPU_LOGE(...) __android_log_print(ANDROID_LOG_ERROR, NPU_TAG, __VA_ARGS__)

namespace
{
// ---- Clean-room Qualcomm QNN C ABI (matches QAIRT 2.42+ / HTP v79 & v81; zero external headers) ----
// QNN C ABI struct layouts, sphal linker-namespace loading, AHardwareBuffer dmabuf_fd extraction,
// and Hexagon HTP DCVS v3 / HMX v2 power-profile patterns adapted from michaelisomer-cyber/Winlator-NeuralScale
// (which credits BananaNative). Qualcomm QNN / AI Engine Direct and QuickSRNet binaries are distributed
// separately in the optional org.runeclassic.port.npu companion plugin APK, not in Open Rune core.

typedef uint64_t Qnn_ErrorHandle_t;
typedef void* Qnn_Handle_t;
typedef Qnn_Handle_t Qnn_BackendHandle_t;
typedef Qnn_Handle_t Qnn_ContextHandle_t;
typedef Qnn_Handle_t Qnn_DeviceHandle_t;
typedef Qnn_Handle_t Qnn_GraphHandle_t;
typedef Qnn_Handle_t Qnn_LogHandle_t;
typedef Qnn_Handle_t Qnn_MemHandle_t;
typedef Qnn_Handle_t Qnn_ProfileHandle_t;
typedef Qnn_Handle_t Qnn_SignalHandle_t;
typedef void* QnnSystemContext_Handle_t;
typedef uint64_t Qnn_ContextBinarySize_t;

enum
{
	QNN_SUCCESS_CODE = 0,
	QNN_DEFINITION_DEFINED = 1,
	QNN_LOG_LEVEL_ERROR = 1,
	QNN_LOG_LEVEL_WARN = 2,
	QNN_TENSOR_VERSION_1 = 1,
	QNN_TENSOR_VERSION_2 = 2,
	QNN_TENSORMEMTYPE_RAW = 0,
	QNN_TENSORMEMTYPE_MEMHANDLE = 1,
	QNN_MEM_TYPE_CUSTOM = 2,
	QNN_HTP_MEM_SHARED_BUFFER = 1,
	QNN_DEVICE_CONFIG_OPTION_CUSTOM = 0,
	QNN_HTP_DEVICE_CONFIG_OPTION_SIGNEDPD = 2,
	QNN_HTP_DEVICE_INFRA_TYPE_PERF = 0,
	QNN_QUANT_ENC_AXIS_SCALE_OFFSET = 1,
	QNN_HTP_POWER_OPT_DCVS_V3 = 1,
	QNN_HTP_POWER_OPT_RPC_CONTROL_LATENCY = 2,
	QNN_HTP_POWER_OPT_RPC_POLLING_TIME = 3,
	QNN_HTP_POWER_OPT_HMX_TIMEOUT_INTERVAL_US = 4,
	QNN_HTP_POWER_OPT_HMX_V2 = 5,
	QNN_HTP_POWERMODE_POWER_SAVER = 0x04,
	QNN_HTP_POWERMODE_PERF = 0x10,
	QNN_HTP_CLK_PERF_HIGH = 0,
	QNN_HTP_CLK_PERF_LOW = 1,
	QNN_HTP_VCORNER_DISABLE = 0x10,
	QNN_HTP_VCORNER_SVS2 = 0x30,
	QNN_HTP_VCORNER_SVS = 0x40,
	QNN_HTP_VCORNER_NOM = 0x60,
	QNN_HTP_EXP_VCORNER_DISABLE = 0,
	QNN_HTP_EXP_VCORNER_LOW_SVS = 0x140,
	QNN_HTP_EXP_VCORNER_SVS = 0x180,
	QNN_HTP_EXP_VCORNER_NOM = 0x200,
};

struct Qnn_Version_t { uint32_t major, minor, patch; };
struct Qnn_ApiVersion_t { Qnn_Version_t coreApiVersion; Qnn_Version_t backendApiVersion; };
struct Qnn_ScaleOffset_t { float scale; int32_t offset; };
struct Qnn_BwScaleOffset_t { uint32_t bitwidth; float scale; int32_t offset; };
struct Qnn_AxisScaleOffset_t { int32_t axis; uint32_t numScaleOffsets; Qnn_ScaleOffset_t* scaleOffset; };
struct Qnn_BwAxisScaleOffset_t { uint32_t bitwidth; int32_t axis; uint32_t numElements; float* scales; int32_t* offsets; };
struct Qnn_BlockEncoding_t { uint32_t* blockSize; Qnn_ScaleOffset_t* scaleOffset; };
struct Qnn_FloatScaleOffset_t { float scale; float offset; };
struct Qnn_FloatBlockEncoding_t { uint32_t* blockSize; Qnn_FloatScaleOffset_t* floatScaleOffset; };
struct Qnn_BwFloatBlockEncoding_t { uint32_t bitwidth; uint32_t* blockSize; Qnn_FloatScaleOffset_t* floatScaleOffset; };

struct Qnn_QuantizeParams_t
{
	uint32_t encodingDefinition;
	uint32_t quantizationEncoding;
	union
	{
		Qnn_ScaleOffset_t scaleOffsetEncoding;
		Qnn_AxisScaleOffset_t axisScaleOffsetEncoding;
		Qnn_BwScaleOffset_t bwScaleOffsetEncoding;
		Qnn_BwAxisScaleOffset_t bwAxisScaleOffsetEncoding;
		Qnn_BlockEncoding_t blockEncoding;
		void* blockwiseExpansion;
		void* vectorEncoding;
		Qnn_FloatBlockEncoding_t floatBlockEncoding;
		void* bwAxisScaleOffsetMappedEncoding;
		void* bwBlockMappedEncoding;
		void* bwBlockwiseExpansionMappedEncoding;
		Qnn_BwFloatBlockEncoding_t bwFloatBlockEncoding;
		void* microScalingEncoding;
		void* arrayOfEncoding;
	};
};

struct Qnn_ClientBuffer_t { void* data; uint32_t dataSize; };
struct Qnn_SparseParams_t
{
	uint32_t type;
	struct { uint32_t numSpecifiedElements; uint32_t numSparseDimensions; } hybridCoo;
};

struct Qnn_TensorV1_t
{
	uint32_t id;
	const char* name;
	uint32_t type;
	uint32_t dataFormat;
	uint32_t dataType;
	Qnn_QuantizeParams_t quantizeParams;
	uint32_t rank;
	uint32_t* dimensions;
	uint32_t memType;
	union { Qnn_ClientBuffer_t clientBuf; Qnn_MemHandle_t memHandle; };
};

struct Qnn_TensorV2_t
{
	uint32_t id;
	const char* name;
	uint32_t type;
	uint32_t dataFormat;
	uint32_t dataType;
	Qnn_QuantizeParams_t quantizeParams;
	uint32_t rank;
	uint32_t* dimensions;
	uint32_t memType;
	union { Qnn_ClientBuffer_t clientBuf; Qnn_MemHandle_t memHandle; void* retrieveRaw; };
	uint8_t* isDynamicDimensions;
	Qnn_SparseParams_t sparseParams;
	uint8_t isProduced;
};

struct Qnn_Tensor_t
{
	uint32_t version;
	union { Qnn_TensorV1_t v1; Qnn_TensorV2_t v2; };
};

struct Qnn_MemShape_t { uint32_t numDim; uint32_t* dimSize; const char* shapeConfig; };

struct Qnn_MemDescriptor_t
{
	Qnn_MemShape_t memShape;
	uint32_t dataType;
	uint32_t memType;
	union
	{
		struct { int32_t fd; } ionInfo;
		void* customInfo;
		struct { int32_t fd; void* data; } dmaBufInfo;
		void* dx12BufInfo;
	};
};

struct QnnMemHtp_Descriptor_t
{
	uint32_t type;
	uint64_t size;
	union
	{
		uint32_t qurtAddress;
		struct { int32_t fd; uint64_t offset; } sharedBufferConfig;
		uint8_t raw[16];
	};
};

struct QnnHtpDevice_CustomConfig_t
{
	uint32_t option;
	union
	{
		uint32_t socModel;
		struct { uint32_t deviceId, arch; } arch;
		struct { uint32_t deviceId; bool useSignedProcessDomain; } useSignedProcessDomain;
		struct { uint32_t deviceId; bool useSecureProcessDomain; } useSecureProcessDomain;
		struct { uint32_t deviceId; bool enableAsyncExecute; } asyncExecute;
		void* htpExtension;
	};
};

struct QnnDevice_Config_t
{
	uint32_t option;
	union { void* customConfig; void* hardwareInfo; };
};

struct QnnHtpPerfInfrastructure_DcvsV3_t
{
	uint32_t contextId;
	uint32_t setDcvsEnable, dcvsEnable;
	uint32_t powerMode;
	uint32_t setSleepLatency, sleepLatency;
	uint32_t setSleepDisable, sleepDisable;
	uint32_t setBusParams, busVoltageCornerMin, busVoltageCornerTarget, busVoltageCornerMax;
	uint32_t setCoreParams, coreVoltageCornerMin, coreVoltageCornerTarget, coreVoltageCornerMax;
};

struct QnnHtpPerfInfrastructure_HmxV2_t
{
	uint32_t hmxPickDefault;
	uint32_t hmxVoltageCornerMin, hmxVoltageCornerTarget, hmxVoltageCornerMax;
	uint32_t hmxPerfMode;
};

struct QnnHtpPerfInfrastructure_PowerConfig_t
{
	uint32_t option;
	union
	{
		QnnHtpPerfInfrastructure_DcvsV3_t dcvsV3Config;
		uint32_t rpcControlLatencyConfig;
		uint32_t rpcPollingTimeConfig;
		uint32_t hmxTimeoutIntervalUsConfig;
		QnnHtpPerfInfrastructure_HmxV2_t hmxV2Config;
		uint32_t raw[16];
	};
};

typedef Qnn_ErrorHandle_t (*QnnHtpPerf_CreatePowerConfigIdFn_t)(uint32_t deviceId, uint32_t coreId, uint32_t* powerConfigId);
typedef Qnn_ErrorHandle_t (*QnnHtpPerf_DestroyPowerConfigIdFn_t)(uint32_t powerConfigId);
typedef Qnn_ErrorHandle_t (*QnnHtpPerf_SetPowerConfigFn_t)(uint32_t powerConfigId, const QnnHtpPerfInfrastructure_PowerConfig_t** config);
typedef Qnn_ErrorHandle_t (*QnnHtpPerf_SetMemoryConfigFn_t)(uint32_t deviceId, uint32_t coreId, const void** config);

struct QnnHtpDevice_PerfInfrastructure_t
{
	QnnHtpPerf_CreatePowerConfigIdFn_t createPowerConfigId;
	QnnHtpPerf_DestroyPowerConfigIdFn_t destroyPowerConfigId;
	QnnHtpPerf_SetPowerConfigFn_t setPowerConfig;
	QnnHtpPerf_SetMemoryConfigFn_t setMemoryConfig;
};

struct QnnHtpDevice_Infrastructure_t
{
	uint32_t infraType;
	union { QnnHtpDevice_PerfInfrastructure_t perfInfra; };
};

typedef void (*QnnLog_Callback_t)(const char* fmt, uint32_t level, uint64_t timestamp, va_list args);

struct QnnSystemContext_GraphInfoV1_t
{
	const char* graphName;
	uint32_t numGraphInputs; Qnn_Tensor_t* graphInputs;
	uint32_t numGraphOutputs; Qnn_Tensor_t* graphOutputs;
};

struct QnnSystemContext_GraphInfoV2_t
{
	const char* graphName;
	uint32_t numGraphInputs; Qnn_Tensor_t* graphInputs;
	uint32_t numGraphOutputs; Qnn_Tensor_t* graphOutputs;
	uint32_t numUpdateableTensors; Qnn_Tensor_t* updateableTensors;
};

struct QnnSystemContext_GraphInfoV3_t
{
	const char* graphName;
	uint32_t numGraphInputs; Qnn_Tensor_t* graphInputs;
	uint32_t numGraphOutputs; Qnn_Tensor_t* graphOutputs;
	uint32_t numUpdateableTensors; Qnn_Tensor_t* updateableTensors;
	uint32_t graphBlobInfoSize; void* graphBlobInfo;
	uint32_t startOpIndex; uint32_t endOpIndex;
};

struct QnnSystemContext_GraphInfo_t
{
	uint32_t version;
	union
	{
		QnnSystemContext_GraphInfoV1_t graphInfoV1;
		QnnSystemContext_GraphInfoV2_t graphInfoV2;
		QnnSystemContext_GraphInfoV3_t graphInfoV3;
	};
};

struct QnnSystemContext_BinaryInfoV1_t
{
	uint32_t backendId; const char* buildId;
	Qnn_Version_t coreApiVersion; Qnn_Version_t backendApiVersion;
	const char* socVersion;
	Qnn_Version_t hwInfoBlobVersion; Qnn_Version_t contextBlobVersion;
	uint32_t hwInfoBlobSize; void* hwInfoBlob;
	uint64_t contextBlobSize;
	uint32_t numContextTensors; Qnn_Tensor_t* contextTensors;
	uint32_t numGraphs; QnnSystemContext_GraphInfo_t* graphs;
};

struct QnnSystemContext_BinaryInfoV2_t
{
	uint32_t backendId; const char* buildId;
	Qnn_Version_t coreApiVersion; Qnn_Version_t backendApiVersion;
	const char* socVersion;
	Qnn_Version_t hwInfoBlobVersion; Qnn_Version_t contextBlobVersion;
	uint32_t hwInfoBlobSize; void* hwInfoBlob;
	uint64_t contextBlobSize;
	uint32_t numContextTensors; Qnn_Tensor_t* contextTensors;
	uint32_t numGraphs; QnnSystemContext_GraphInfo_t* graphs;
	void* platformInfo;
};

struct QnnSystemContext_BinaryInfoV3_t
{
	uint32_t backendId; const char* buildId;
	Qnn_Version_t coreApiVersion; Qnn_Version_t backendApiVersion;
	const char* socVersion;
	Qnn_Version_t contextBlobVersion;
	uint64_t contextBlobSize;
	uint32_t numContextTensors; Qnn_Tensor_t* contextTensors;
	uint32_t numGraphs; QnnSystemContext_GraphInfo_t* graphs;
	void* platformInfo;
	uint32_t contextMetadataSize; void* contextMetadata;
	uint32_t socModel;
};

struct QnnSystemContext_BinaryInfo_t
{
	uint32_t version;
	union
	{
		QnnSystemContext_BinaryInfoV1_t contextBinaryInfoV1;
		QnnSystemContext_BinaryInfoV2_t contextBinaryInfoV2;
		QnnSystemContext_BinaryInfoV3_t contextBinaryInfoV3;
	};
};

struct QnnSystemInterface_ImplV1_11_t
{
	Qnn_ErrorHandle_t (*systemContextCreate)(QnnSystemContext_Handle_t* sysCtxHandle);
	Qnn_ErrorHandle_t (*systemContextGetBinaryInfo)(QnnSystemContext_Handle_t sysCtxHandle, void* binaryBuffer, uint64_t binaryBufferSize,
		const QnnSystemContext_BinaryInfo_t** binaryInfo, Qnn_ContextBinarySize_t* binaryInfoSize);
	Qnn_ErrorHandle_t (*systemContextGetMetaData)(QnnSystemContext_Handle_t sysCtxHandle, const void* binaryBuffer, uint64_t binaryBufferSize,
		const QnnSystemContext_BinaryInfo_t** binaryInfo);
	Qnn_ErrorHandle_t (*systemContextFree)(QnnSystemContext_Handle_t sysCtxHandle);
	void (*reserved_slot[22])(void);
};

struct QnnSystemInterface_t
{
	uint32_t backendId;
	const char* providerName;
	Qnn_Version_t systemApiVersion;
	union { QnnSystemInterface_ImplV1_11_t v1_11; };
};

struct QnnInterface_ImplV2_36_t
{
	void (*propertyHasCapability)(void);
	Qnn_ErrorHandle_t (*backendCreate)(Qnn_LogHandle_t logger, const void** config, Qnn_BackendHandle_t* backend);
	void (*backendSetConfig)(void);
	void (*backendGetApiVersion)(void);
	void (*backendGetBuildId)(void);
	void (*backendRegisterOpPackage)(void);
	void (*backendGetSupportedOperations)(void);
	void (*backendValidateOpConfig)(void);
	Qnn_ErrorHandle_t (*backendFree)(Qnn_BackendHandle_t backend);
	Qnn_ErrorHandle_t (*contextCreate)(Qnn_BackendHandle_t backend, Qnn_DeviceHandle_t device, const void** config, Qnn_ContextHandle_t* context);
	void (*contextSetConfig)(void);
	Qnn_ErrorHandle_t (*contextGetBinarySize)(Qnn_ContextHandle_t context, Qnn_ContextBinarySize_t* binaryBufferSize);
	Qnn_ErrorHandle_t (*contextGetBinary)(Qnn_ContextHandle_t context, void* binaryBuffer, Qnn_ContextBinarySize_t binaryBufferSize, Qnn_ContextBinarySize_t* writtenBufferSize);
	Qnn_ErrorHandle_t (*contextCreateFromBinary)(Qnn_BackendHandle_t backend, Qnn_DeviceHandle_t device, const void** config, const void* binaryBuffer,
		Qnn_ContextBinarySize_t binaryBufferSize, Qnn_ContextHandle_t* context, Qnn_ProfileHandle_t profile);
	Qnn_ErrorHandle_t (*contextFree)(Qnn_ContextHandle_t context, Qnn_ProfileHandle_t profile);
	void (*graphCreate)(void);
	void (*graphCreateSubgraph)(void);
	void (*graphSetConfig)(void);
	void (*graphAddNode)(void);
	void (*graphFinalize)(void);
	Qnn_ErrorHandle_t (*graphRetrieve)(Qnn_ContextHandle_t contextHandle, const char* graphName, Qnn_GraphHandle_t* graphHandle);
	Qnn_ErrorHandle_t (*graphExecute)(Qnn_GraphHandle_t graphHandle, const Qnn_Tensor_t* inputs, uint32_t numInputs,
		Qnn_Tensor_t* outputs, uint32_t numOutputs, Qnn_ProfileHandle_t profileHandle, Qnn_SignalHandle_t signalHandle);
	void (*graphExecuteAsync)(void);
	void (*tensorCreateContextTensor)(void);
	void (*tensorCreateGraphTensor)(void);
	Qnn_ErrorHandle_t (*logCreate)(QnnLog_Callback_t callback, uint32_t maxLogLevel, Qnn_LogHandle_t* logger);
	void (*logSetLogLevel)(void);
	Qnn_ErrorHandle_t (*logFree)(Qnn_LogHandle_t logger);
	void (*profile_slots[7])(void);
	Qnn_ErrorHandle_t (*memRegister)(Qnn_ContextHandle_t context, const Qnn_MemDescriptor_t* memDescriptors, uint32_t numDescriptors, Qnn_MemHandle_t* memHandles);
	Qnn_ErrorHandle_t (*memDeRegister)(const Qnn_MemHandle_t* memHandles, uint32_t numHandles);
	void (*deviceGetPlatformInfo)(void);
	void (*deviceFreePlatformInfo)(void);
	Qnn_ErrorHandle_t (*deviceGetInfrastructure)(const QnnHtpDevice_Infrastructure_t** deviceInfra);
	Qnn_ErrorHandle_t (*deviceCreate)(Qnn_LogHandle_t logger, const QnnDevice_Config_t** config, Qnn_DeviceHandle_t* device);
	void (*deviceSetConfig)(void);
	void (*deviceGetInfo)(void);
	Qnn_ErrorHandle_t (*deviceFree)(Qnn_DeviceHandle_t device);
	void (*tail_slots[28])(void);
};

struct QnnInterface_t
{
	uint32_t backendId;
	const char* providerName;
	Qnn_ApiVersion_t apiVersion;
	union { QnnInterface_ImplV2_36_t v2_36; };
};

static_assert(sizeof(Qnn_QuantizeParams_t) == 40, "Qnn_QuantizeParams_t ABI");
static_assert(sizeof(QnnMemHtp_Descriptor_t) == 32, "QnnMemHtp_Descriptor_t ABI");
static_assert(sizeof(QnnHtpPerfInfrastructure_PowerConfig_t) == 68, "PowerConfig ABI");
static_assert(sizeof(QnnSystemInterface_ImplV1_11_t) == 26 * sizeof(void*), "QnnSystemInterface ABI");
static_assert(sizeof(QnnInterface_ImplV2_36_t) == 72 * sizeof(void*), "QnnInterface ABI");

struct NativeHandle
{
	int version;
	int numFds;
	int numInts;
	int data[];
};

typedef int (*pfn_remote_handle_control)(uint32_t req, void* data, uint32_t len);
typedef Qnn_ErrorHandle_t (*pfn_qnn_get_providers)(const QnnInterface_t*** list, uint32_t* n);
typedef Qnn_ErrorHandle_t (*pfn_qnn_sys_get_providers)(const QnnSystemInterface_t*** list, uint32_t* n);
typedef const NativeHandle* (*pfn_ahb_get_native_handle)(const AHardwareBuffer* buf);
typedef struct android_namespace_t* (*pfn_get_exported_ns)(const char* name);

static constexpr int kNumSlots = 3;
static constexpr uint64_t kPageAlign = 4096ull;
static uint64_t alignUp(uint64_t v, uint64_t a) { return (v + a - 1) & ~(a - 1); }

static struct android_namespace_t* getSphalNs()
{
	static bool probed = false;
	static struct android_namespace_t* ns = nullptr;
	if (probed) return ns;
	probed = true;
	auto fn = (pfn_get_exported_ns)dlsym(RTLD_DEFAULT, "android_get_exported_namespace");
	if (!fn)
	{
		void* h = dlopen("libdl_android.so", RTLD_NOW | RTLD_LOCAL);
		if (!h) h = dlopen("/system/lib64/libdl_android.so", RTLD_NOW | RTLD_LOCAL);
		if (h) fn = (pfn_get_exported_ns)dlsym(h, "android_get_exported_namespace");
	}
	if (fn) ns = fn("sphal");
	return ns;
}

static void* dlopenInSphal(const char* path, int flags)
{
	auto* ns = getSphalNs();
	if (!ns) return nullptr;
	android_dlextinfo ext{};
	ext.flags = ANDROID_DLEXT_USE_NAMESPACE;
	ext.library_namespace = ns;
	return android_dlopen_ext(path, flags, &ext);
}

static void* dlopenQnn(const std::string& libDir, const char* soname)
{
	if (!libDir.empty())
	{
		std::string full = libDir + "/" + soname;
		if (access(full.c_str(), R_OK) == 0)
		{
			void* h = dlopenInSphal(full.c_str(), RTLD_NOW | RTLD_LOCAL);
			if (h) return h;
			h = dlopen(full.c_str(), RTLD_NOW | RTLD_LOCAL);
			if (h) return h;
		}
	}
	void* h = dlopenInSphal(soname, RTLD_NOW | RTLD_LOCAL);
	if (h) return h;
	return dlopen(soname, RTLD_NOW | RTLD_LOCAL);
}

static void qnnLogCb(const char* fmt, uint32_t level, uint64_t, va_list args)
{
	if (!fmt || level > QNN_LOG_LEVEL_WARN) return;
	char msg[512];
	vsnprintf(msg, sizeof(msg), fmt, args);
	if (level <= QNN_LOG_LEVEL_ERROR) NPU_LOGE("QNN: %s", msg);
	else NPU_LOGW("QNN: %s", msg);
}

static int extractAhbDmabuf(AHardwareBuffer* ahb, uint64_t minBytes, void** outNativeWinLib)
{
	auto getNh = (pfn_ahb_get_native_handle)dlsym(RTLD_DEFAULT, "AHardwareBuffer_getNativeHandle");
	if (!getNh)
	{
		*outNativeWinLib = dlopen("libnativewindow.so", RTLD_NOW | RTLD_LOCAL);
		if (*outNativeWinLib)
			getNh = (pfn_ahb_get_native_handle)dlsym(*outNativeWinLib, "AHardwareBuffer_getNativeHandle");
	}
	if (getNh)
	{
		const NativeHandle* nh = getNh(ahb);
		if (nh && nh->numFds > 0 && nh->numFds <= 32)
		{
			for (int i = 0; i < nh->numFds; i++)
			{
				int f = nh->data[i];
				if (f < 0) continue;
				off_t sz = lseek(f, 0, SEEK_END);
				if (sz >= 0) lseek(f, 0, SEEK_SET);
				if (sz >= (off_t)minBytes)
				{
					int dupfd = dup(f);
					if (dupfd >= 0) return dupfd;
				}
			}
		}
	}
	int sv[2] = { -1, -1 };
	if (socketpair(AF_UNIX, SOCK_STREAM, 0, sv) != 0) return -1;
	if (AHardwareBuffer_sendHandleToUnixSocket(ahb, sv[0]) != 0)
	{
		close(sv[0]); close(sv[1]);
		return -1;
	}
	char payload[256], cbuf[CMSG_SPACE(sizeof(int) * 16)];
	struct iovec iov = { payload, sizeof(payload) };
	struct msghdr msg{};
	msg.msg_iov = &iov;
	msg.msg_iovlen = 1;
	msg.msg_control = cbuf;
	msg.msg_controllen = sizeof(cbuf);
	ssize_t nr = recvmsg(sv[1], &msg, MSG_CMSG_CLOEXEC);
	close(sv[0]); close(sv[1]);
	if (nr < 0) return -1;
	int outFd = -1;
	for (struct cmsghdr* cm = CMSG_FIRSTHDR(&msg); cm; cm = CMSG_NXTHDR(&msg, cm))
	{
		if (cm->cmsg_level == SOL_SOCKET && cm->cmsg_type == SCM_RIGHTS)
		{
			int n = (int)((cm->cmsg_len - CMSG_LEN(0)) / sizeof(int));
			int* fds = (int*)CMSG_DATA(cm);
			for (int i = 0; i < n; i++)
			{
				off_t sz = fds[i] >= 0 ? lseek(fds[i], 0, SEEK_END) : -1;
				if (fds[i] >= 0 && sz >= 0) lseek(fds[i], 0, SEEK_SET);
				if (outFd < 0 && fds[i] >= 0 && sz >= (off_t)minBytes) outFd = fds[i];
				else if (fds[i] >= 0) close(fds[i]);
			}
		}
	}
	return outFd;
}

static void pinThreadOffPrime()
{
	long ncpusL = sysconf(_SC_NPROCESSORS_CONF);
	int ncpus = (ncpusL > 0 && ncpusL <= 32) ? (int)ncpusL : 8;
	if (ncpus < 4) return;
	long freqs[32] = {};
	long maxFreq = 0;
	int count = 0;
	for (int i = 0; i < ncpus; i++)
	{
		char path[96];
		snprintf(path, sizeof(path), "/sys/devices/system/cpu/cpu%d/cpufreq/cpuinfo_max_freq", i);
		if (FILE* f = fopen(path, "r"))
		{
			long khz = 0;
			if (fscanf(f, "%ld", &khz) == 1 && khz > 0)
			{
				freqs[i] = khz;
				if (khz > maxFreq) maxFreq = khz;
				count++;
			}
			fclose(f);
		}
	}
	cpu_set_t set;
	CPU_ZERO(&set);
	int pinned = 0;
	if (count >= 4 && maxFreq > 0)
	{
		for (int i = 0; i < ncpus; i++)
			if (freqs[i] > 0 && freqs[i] < maxFreq) { CPU_SET(i, &set); pinned++; }
	}
	if (pinned < 2 && ncpus >= 8)
	{
		CPU_ZERO(&set);
		pinned = 0;
		for (int i = 0; i < 6; i++) { CPU_SET(i, &set); pinned++; }
	}
	if (pinned >= 2) sched_setaffinity(0, sizeof(set), &set);
}

static void tensorFields(const Qnn_Tensor_t* t, uint32_t* rank, uint32_t** dims, uint32_t* dtype, const char** name, uint8_t** dyn, Qnn_QuantizeParams_t** qp)
{
	if (t->version == QNN_TENSOR_VERSION_2)
	{
		if (rank) *rank = t->v2.rank;
		if (dims) *dims = t->v2.dimensions;
		if (dtype) *dtype = t->v2.dataType;
		if (name) *name = t->v2.name;
		if (dyn) *dyn = t->v2.isDynamicDimensions;
		if (qp) *qp = (Qnn_QuantizeParams_t*)&t->v2.quantizeParams;
	}
	else
	{
		if (rank) *rank = t->v1.rank;
		if (dims) *dims = t->v1.dimensions;
		if (dtype) *dtype = t->v1.dataType;
		if (name) *name = t->v1.name;
		if (dyn) *dyn = nullptr;
		if (qp) *qp = (Qnn_QuantizeParams_t*)&t->v1.quantizeParams;
	}
}

struct OwnedTensor
{
	Qnn_Tensor_t tensor{};
	std::string name;
	std::vector<uint32_t> dims;
	std::vector<uint8_t> dyn;
	std::vector<Qnn_ScaleOffset_t> axisScales;

	bool cloneFrom(const Qnn_Tensor_t& src)
	{
		tensor = src;
		uint32_t r = 0, dt = 0;
		uint32_t* sd = nullptr;
		uint8_t* sdy = nullptr;
		const char* sn = nullptr;
		Qnn_QuantizeParams_t* sqp = nullptr;
		tensorFields(&src, &r, &sd, &dt, &sn, &sdy, &sqp);
		if (r > 8) return false;
		name = sn ? sn : "";
		if (r && sd) dims.assign(sd, sd + r);
		if (r && sdy) dyn.assign(sdy, sdy + r);
		Qnn_QuantizeParams_t qp = *sqp;
		if (qp.encodingDefinition == QNN_DEFINITION_DEFINED &&
			qp.quantizationEncoding == QNN_QUANT_ENC_AXIS_SCALE_OFFSET &&
			qp.axisScaleOffsetEncoding.numScaleOffsets && qp.axisScaleOffsetEncoding.scaleOffset)
		{
			axisScales.assign(qp.axisScaleOffsetEncoding.scaleOffset,
				qp.axisScaleOffsetEncoding.scaleOffset + qp.axisScaleOffsetEncoding.numScaleOffsets);
			qp.axisScaleOffsetEncoding.scaleOffset = axisScales.data();
		}
		if (tensor.version == QNN_TENSOR_VERSION_2)
		{
			tensor.v2.name = name.c_str();
			tensor.v2.dimensions = dims.empty() ? nullptr : dims.data();
			tensor.v2.isDynamicDimensions = dyn.empty() ? nullptr : dyn.data();
			tensor.v2.quantizeParams = qp;
		}
		else
		{
			tensor.v1.name = name.c_str();
			tensor.v1.dimensions = dims.empty() ? nullptr : dims.data();
			tensor.v1.quantizeParams = qp;
		}
		return true;
	}
};

// Zero-copy prepass compute shader:
// Packs 4 horizontal pixels (12 RGB8 bytes = 3 uint32_t) per thread straight into AHB buffer.
// Note: 960 is divisible by 4 (240 groups of 4 pixels per row).
static const char* kPrepassCompGlsl = R"(#version 450
layout(local_size_x = 16, local_size_y = 8, local_size_z = 1) in;
layout(set = 0, binding = 0) uniform sampler2D uSrc;
layout(set = 0, binding = 1, std430) writeonly buffer AhbBuf { uint data[]; } uAhb;
layout(push_constant) uniform PC {
    uint width;
    uint height;
    uint wordOffset; // byteOffset / 4
    uint pad;
} pc;

uvec3 toU8(vec3 c) {
    vec3 s = pow(clamp(c, 0.0, 1.0), vec3(1.0 / 2.2));
    return uvec3(clamp(s * 255.0 + 0.5, 0.0, 255.0));
}

void main() {
    uint gx = gl_GlobalInvocationID.x;
    uint y  = gl_GlobalInvocationID.y;
    uint x0 = gx * 4u;
    if (x0 + 3u >= pc.width || y >= pc.height) return;

    vec2 invSize = vec2(1.0 / float(pc.width), 1.0 / float(pc.height));
    float fy = (float(y) + 0.5) * invSize.y;
    uvec3 p0 = toU8(texture(uSrc, vec2((float(x0 + 0u) + 0.5) * invSize.x, fy)).rgb);
    uvec3 p1 = toU8(texture(uSrc, vec2((float(x0 + 1u) + 0.5) * invSize.x, fy)).rgb);
    uvec3 p2 = toU8(texture(uSrc, vec2((float(x0 + 2u) + 0.5) * invSize.x, fy)).rgb);
    uvec3 p3 = toU8(texture(uSrc, vec2((float(x0 + 3u) + 0.5) * invSize.x, fy)).rgb);

    uint w0 = p0.r | (p0.g << 8u) | (p0.b << 16u) | (p1.r << 24u);
    uint w1 = p1.g | (p1.b << 8u) | (p2.r << 16u) | (p2.g << 24u);
    uint w2 = p2.b | (p3.r << 8u) | (p3.g << 16u) | (p3.b << 24u);

    uint base = pc.wordOffset + (y * (pc.width / 4u) + gx) * 3u;
    uAhb.data[base + 0u] = w0;
    uAhb.data[base + 1u] = w1;
    uAhb.data[base + 2u] = w2;
}
)";

// Zero-copy postpass compute shader:
// Unpacks 4 horizontal pixels (3 uint32_t = 12 RGB8 bytes) per thread straight from AHB buffer
// and writes linear HDR RGB into the 1920x1080 rgba16f output image.
static const char* kPostpassCompGlsl = R"(#version 450
layout(local_size_x = 16, local_size_y = 8, local_size_z = 1) in;
layout(set = 0, binding = 0, std430) readonly buffer AhbBuf { uint data[]; } uAhb;
layout(set = 0, binding = 1, rgba16f) writeonly uniform image2D uDst;
layout(push_constant) uniform PC {
    uint width;
    uint height;
    uint wordOffset; // byteOffset / 4
    uint pad;
} pc;

vec3 toLinear(uvec3 p) {
    vec3 s = vec3(p) * (1.0 / 255.0);
    return pow(clamp(s, 0.0, 1.0), vec3(2.2));
}

void main() {
    uint gx = gl_GlobalInvocationID.x;
    uint y  = gl_GlobalInvocationID.y;
    uint x0 = gx * 4u;
    if (x0 + 3u >= pc.width || y >= pc.height) return;

    uint base = pc.wordOffset + (y * (pc.width / 4u) + gx) * 3u;
    uint w0 = uAhb.data[base + 0u];
    uint w1 = uAhb.data[base + 1u];
    uint w2 = uAhb.data[base + 2u];

    uvec3 p0 = uvec3( w0 & 255u,         (w0 >> 8u) & 255u,  (w0 >> 16u) & 255u);
    uvec3 p1 = uvec3((w0 >> 24u) & 255u,  w1 & 255u,         (w1 >> 8u) & 255u);
    uvec3 p2 = uvec3((w1 >> 16u) & 255u, (w1 >> 24u) & 255u,  w2 & 255u);
    uvec3 p3 = uvec3((w2 >> 8u) & 255u,  (w2 >> 16u) & 255u, (w2 >> 24u) & 255u);

    imageStore(uDst, ivec2(int(x0 + 0u), int(y)), vec4(toLinear(p0), 1.0));
    imageStore(uDst, ivec2(int(x0 + 1u), int(y)), vec4(toLinear(p1), 1.0));
    imageStore(uDst, ivec2(int(x0 + 2u), int(y)), vec4(toLinear(p2), 1.0));
    imageStore(uDst, ivec2(int(x0 + 3u), int(y)), vec4(toLinear(p3), 1.0));
}
)";

struct NpuPushConstants
{
	uint32_t width;
	uint32_t height;
	uint32_t wordOffset;
	uint32_t pad;
};
} // namespace

struct HexagonNpuUpscaler::Impl
{
	VulkanRenderDevice* renderer = nullptr;
	bool initAttempted = false;
	bool ready = false;
	std::string status = "Not initialized";
	std::string cachedLibDir;
	std::string cachedModelDir;

	int inW = 0, inH = 0, outW = 0, outH = 0;
	uint64_t inBytes = 0, outBytes = 0;
	uint64_t inOff[kNumSlots] = {};
	uint64_t outOff[kNumSlots] = {};
	uint64_t totalAhbBytes = 0;

	// Shared AHardwareBuffer (zero-copy between Adreno Vulkan & Hexagon QNN)
	AHardwareBuffer* ahb = nullptr;
	void* libNativeWin = nullptr;
	int dmabufFd = -1;

	// Vulkan imported buffer & compute pipelines
	VkBuffer vkBuf = VK_NULL_HANDLE;
	VkDeviceMemory vkMem = VK_NULL_HANDLE;
	std::unique_ptr<VulkanSampler> pointSampler;
	std::unique_ptr<VulkanDescriptorSetLayout> preLayout;
	std::unique_ptr<VulkanDescriptorSetLayout> postLayout;
	std::unique_ptr<VulkanPipelineLayout> prePipeLayout;
	std::unique_ptr<VulkanPipelineLayout> postPipeLayout;
	std::unique_ptr<VulkanPipeline> prePipeline;
	std::unique_ptr<VulkanPipeline> postPipeline;
	std::unique_ptr<VulkanDescriptorPool> descPool;
	std::unique_ptr<VulkanDescriptorSet> preDescSet;
	std::unique_ptr<VulkanDescriptorSet> postDescSet;
	std::unique_ptr<VulkanDescriptorSet> presentDescSet;
	std::unique_ptr<VulkanImage> npuOutImage;
	std::unique_ptr<VulkanImageView> npuOutView;
	bool npuOutLayoutInit = false;
	VulkanImageView* boundPreSrc = nullptr;
	VulkanImageView* boundPresentDepth = nullptr;

	// QNN runtime handles
	void* libCdsp = nullptr;
	void* libSys = nullptr;
	void* libHtp = nullptr;
	const QnnSystemInterface_ImplV1_11_t* S = nullptr;
	const QnnInterface_ImplV2_36_t* Q = nullptr;
	Qnn_LogHandle_t logger = nullptr;
	Qnn_BackendHandle_t backend = nullptr;
	Qnn_DeviceHandle_t device = nullptr;
	const QnnHtpDevice_PerfInfrastructure_t* perf = nullptr;
	uint32_t powerId = 0;
	bool hasPowerId = false;
	Qnn_ContextHandle_t ctx = nullptr;
	Qnn_GraphHandle_t graph = nullptr;
	OwnedTensor inT[kNumSlots];
	OwnedTensor outT[kNumSlots];
	OwnedTensor auxInT;
	std::vector<uint8_t> auxInData;
	bool hasAuxIn = false;
	Qnn_MemHandle_t inMh[kNumSlots] = {};
	Qnn_MemHandle_t outMh[kNumSlots] = {};

	// Async non-Prime worker thread
	std::thread worker;
	std::mutex mu;
	std::condition_variable cvReq;
	std::condition_variable cvDone;
	bool stopWorker = false;
	int pendingSlot = -1;
	bool slotBusy[kNumSlots] = {};
	bool slotValid[kNumSlots] = {};
	int recordingPrepassSlot = -1;
	int submittedPrepassSlot = -1;
	int queuedPostpassSlot = -1;
	int completedCount = 0;
	std::atomic<double> lastMs{ 0.0 };

	void setStatus(const std::string& msg)
	{
		status = msg;
		NPU_LOGE("STATUS: %s", msg.c_str());
		std::lock_guard<std::mutex> lock(RuneVisualEffects::HexagonNpuPathMutex);
		RuneVisualEffects::HexagonNpuStatus = msg;
	}

	void workerLoop()
	{
		pinThreadOffPrime();
		NPU_LOGI("Hexagon NPU worker thread started");
		while (true)
		{
			int slot = -1;
			{
				std::unique_lock<std::mutex> lk(mu);
				cvReq.wait(lk, [&]() { return stopWorker || pendingSlot >= 0; });
				if (stopWorker) break;
				slot = pendingSlot;
				pendingSlot = -1;
			}
			auto t0 = std::chrono::steady_clock::now();
			Qnn_ErrorHandle_t rc;
			if (hasAuxIn)
			{
				Qnn_Tensor_t ins[2] = { inT[slot].tensor, auxInT.tensor };
				rc = Q->graphExecute(graph, ins, 2, &outT[slot].tensor, 1, nullptr, nullptr);
			}
			else
			{
				rc = Q->graphExecute(graph, &inT[slot].tensor, 1, &outT[slot].tensor, 1, nullptr, nullptr);
			}
			auto t1 = std::chrono::steady_clock::now();
			double ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
			lastMs.store(ms, std::memory_order_relaxed);
			RuneVisualEffects::HexagonNpuLastMs.store((float)ms, std::memory_order_relaxed);
			if (rc != QNN_SUCCESS_CODE)
			{
				NPU_LOGE("QnnGraph_execute(slot=%d) failed rc=0x%llx", slot, (unsigned long long)rc);
			}
			{
				std::lock_guard<std::mutex> lk(mu);
				slotBusy[slot] = false;
				if (rc == QNN_SUCCESS_CODE)
				{
					slotValid[slot] = true;
					completedCount++;
				}
			}
			cvDone.notify_all();
		}
		NPU_LOGI("Hexagon NPU worker thread exited");
	}

	void shutdown()
	{
		if (worker.joinable())
		{
			{
				std::lock_guard<std::mutex> lk(mu);
				stopWorker = true;
			}
			cvReq.notify_all();
			worker.join();
		}

		if (renderer && renderer->Device)
		{
			VkDevice dev = renderer->Device->device;
			if (vkBuf != VK_NULL_HANDLE) { vkDestroyBuffer(dev, vkBuf, nullptr); vkBuf = VK_NULL_HANDLE; }
			if (vkMem != VK_NULL_HANDLE) { vkFreeMemory(dev, vkMem, nullptr); vkMem = VK_NULL_HANDLE; }
		}
		preDescSet.reset();
		postDescSet.reset();
		presentDescSet.reset();
		npuOutView.reset();
		npuOutImage.reset();
		npuOutLayoutInit = false;
		descPool.reset();
		prePipeline.reset();
		postPipeline.reset();
		prePipeLayout.reset();
		postPipeLayout.reset();
		preLayout.reset();
		postLayout.reset();
		pointSampler.reset();
		boundPreSrc = nullptr;
		boundPresentDepth = nullptr;

		for (int s = 0; s < kNumSlots; s++)
		{
			if (inMh[s] && Q && Q->memDeRegister) Q->memDeRegister(&inMh[s], 1);
			if (outMh[s] && Q && Q->memDeRegister) Q->memDeRegister(&outMh[s], 1);
			inMh[s] = outMh[s] = nullptr;
		}
		if (ctx && Q && Q->contextFree) { Q->contextFree(ctx, nullptr); ctx = nullptr; }
		if (hasPowerId && perf)
		{
			if (perf->destroyPowerConfigId) perf->destroyPowerConfigId(powerId);
			hasPowerId = false;
		}
		if (device && Q && Q->deviceFree) { Q->deviceFree(device); device = nullptr; }
		if (backend && Q && Q->backendFree) { Q->backendFree(backend); backend = nullptr; }
		if (logger && Q && Q->logFree) { Q->logFree(logger); logger = nullptr; }
		if (libHtp) { dlclose(libHtp); libHtp = nullptr; }
		if (libSys) { dlclose(libSys); libSys = nullptr; }
		if (libCdsp) { dlclose(libCdsp); libCdsp = nullptr; }

		if (dmabufFd >= 0) { close(dmabufFd); dmabufFd = -1; }
		if (ahb) { AHardwareBuffer_release(ahb); ahb = nullptr; }
		if (libNativeWin) { dlclose(libNativeWin); libNativeWin = nullptr; }

		ready = false;
		RuneVisualEffects::HexagonNpuActive.store(false);
	}

	bool initInternal(const std::string& libDir, const std::string& modelDir, int iw, int ih, int ow, int oh)
	{
		if (libDir.empty() && modelDir.empty())
		{
			setStatus("Plugin not installed — using SGSR v2");
			return false;
		}

		// QuickSRNet Medium 2x U8 context binary runs at 960x540 -> 1920x1080;
		// Prepass samples any lower-resolution scene via normalized UV so all displays work.
		NPU_LOGE("Init requested: scene=%dx%d display=%dx%d", iw, ih, ow, oh);
		if (iw >= ow && ih >= oh)
		{
			setStatus("Native 100% — NPU bypassed");
			return false;
		}
		iw = 960; ih = 540; ow = 1920; oh = 1080;

		std::string modelPath = modelDir + "/quicksrnet_medium_u8_v79_ctx_qnn.bin";
		if (access(modelPath.c_str(), R_OK) != 0)
		{
			setStatus("QuickSRNet model missing — using SGSR v2");
			NPU_LOGW("Model not readable: %s", modelPath.c_str());
			return false;
		}

		if (access("/dev/fastrpc-cdsp", R_OK | W_OK) != 0)
		{
			setStatus("CDSP device locked — enable via O3PTools");
			NPU_LOGW("/dev/fastrpc-cdsp not accessible");
			return false;
		}

		auto* dev = renderer->Device.get();
		if (!dev)
		{
			setStatus("Vulkan device unavailable");
			return false;
		}

		auto vkGetAhbProps = (PFN_vkGetAndroidHardwareBufferPropertiesANDROID)
			vkGetDeviceProcAddr(dev->device, "vkGetAndroidHardwareBufferPropertiesANDROID");
		if (!vkGetAhbProps)
		{
			setStatus("VK_ANDROID_external_memory_android_hardware_buffer unavailable");
			NPU_LOGW("vkGetAndroidHardwareBufferPropertiesANDROID not available");
			return false;
		}

		// Set ADSP_LIBRARY_PATH so Hexagon DSP finds libQnnHtpV79Skel.so
		{
			std::string adsp = modelDir;
			if (!libDir.empty() && libDir != modelDir) adsp += ";" + libDir;
			adsp += ";/vendor/dsp/cdsp;/vendor/lib/rfsa/adsp;/system/lib/rfsa/adsp;/dsp";
			setenv("ADSP_LIBRARY_PATH", adsp.c_str(), 1);
			NPU_LOGI("ADSP_LIBRARY_PATH=%s", adsp.c_str());
		}

		// Request unsigned PD on CDSP
		libCdsp = dlopenInSphal("libcdsprpc.so", RTLD_NOW | RTLD_GLOBAL);
		if (!libCdsp) libCdsp = dlopen("/vendor/lib64/libcdsprpc.so", RTLD_NOW | RTLD_GLOBAL);
		if (!libCdsp) libCdsp = dlopen("libcdsprpc.so", RTLD_NOW | RTLD_GLOBAL);
		if (libCdsp)
		{
			auto ctl = (pfn_remote_handle_control)dlsym(libCdsp, "remote_handle_control");
			if (ctl)
			{
				struct { uint32_t domain; uint32_t enable; } req = { 3u, 1u };
				ctl(4u, &req, (uint32_t)sizeof(req));
			}
		}

		libSys = dlopenQnn(libDir, "libQnnSystem.so");
		libHtp = dlopenQnn(libDir, "libQnnHtp.so");
		if (!libSys || !libHtp)
		{
			setStatus("QNN runtime load failed — install NPU plugin APK");
			NPU_LOGE("dlopen QNN failed (libDir=%s): %s", libDir.c_str(), dlerror());
			shutdown();
			return false;
		}

		auto sysGp = (pfn_qnn_sys_get_providers)dlsym(libSys, "QnnSystemInterface_getProviders");
		auto qnnGp = (pfn_qnn_get_providers)dlsym(libHtp, "QnnInterface_getProviders");
		const QnnSystemInterface_t** slist = nullptr;
		const QnnInterface_t** qlist = nullptr;
		uint32_t nsys = 0, nqnn = 0;
		if (!sysGp || !qnnGp || sysGp(&slist, &nsys) != QNN_SUCCESS_CODE || qnnGp(&qlist, &nqnn) != QNN_SUCCESS_CODE)
		{
			setStatus("QNN provider discovery failed");
			shutdown();
			return false;
		}
		for (uint32_t i = 0; i < nsys; i++)
			if (slist[i] && slist[i]->systemApiVersion.major == 1) { S = &slist[i]->v1_11; break; }
		for (uint32_t i = 0; i < nqnn; i++)
			if (qlist[i] && qlist[i]->apiVersion.coreApiVersion.major == 2) { Q = &qlist[i]->v2_36; break; }
		if (!S || !Q || !S->systemContextCreate || !S->systemContextGetBinaryInfo || !S->systemContextFree ||
			!Q->backendCreate || !Q->deviceCreate || !Q->contextCreateFromBinary || !Q->graphRetrieve ||
			!Q->graphExecute || !Q->memRegister)
		{
			setStatus("QNN interface version mismatch");
			shutdown();
			return false;
		}

		if (Q->logCreate) Q->logCreate(qnnLogCb, QNN_LOG_LEVEL_WARN, &logger);
		if (Q->backendCreate(logger, nullptr, &backend) != QNN_SUCCESS_CODE || !backend)
		{
			setStatus("QNN backendCreate failed");
			shutdown();
			return false;
		}

		QnnHtpDevice_CustomConfig_t pdCfg{};
		pdCfg.option = QNN_HTP_DEVICE_CONFIG_OPTION_SIGNEDPD;
		pdCfg.useSignedProcessDomain.deviceId = 0;
		pdCfg.useSignedProcessDomain.useSignedProcessDomain = false;
		QnnDevice_Config_t devCfg{};
		devCfg.option = QNN_DEVICE_CONFIG_OPTION_CUSTOM;
		devCfg.customConfig = &pdCfg;
		const QnnDevice_Config_t* devCfgs[] = { &devCfg, nullptr };
		if (Q->deviceCreate(logger, devCfgs, &device) != QNN_SUCCESS_CODE || !device)
		{
			device = nullptr;
			if (Q->deviceCreate(logger, nullptr, &device) != QNN_SUCCESS_CODE || !device)
			{
				setStatus("Hexagon HTP deviceCreate failed");
				shutdown();
				return false;
			}
		}

		// Configure balanced low-power async HTP profile (POWER_SAVER, rpcPoll=0, HMX timeout=500us)
		if (Q->deviceGetInfrastructure)
		{
			const QnnHtpDevice_Infrastructure_t* infra = nullptr;
			if (Q->deviceGetInfrastructure(&infra) == QNN_SUCCESS_CODE && infra &&
				infra->infraType == QNN_HTP_DEVICE_INFRA_TYPE_PERF)
			{
				perf = &infra->perfInfra;
				if (perf->createPowerConfigId && perf->setPowerConfig &&
					perf->createPowerConfigId(0, 0, &powerId) == QNN_SUCCESS_CODE)
				{
					hasPowerId = true;
					QnnHtpPerfInfrastructure_PowerConfig_t dcvs{}, lat{}, poll{}, hmx{}, hmxTo{};
					dcvs.option = QNN_HTP_POWER_OPT_DCVS_V3;
					dcvs.dcvsV3Config.contextId = powerId;
					dcvs.dcvsV3Config.setDcvsEnable = 1; dcvs.dcvsV3Config.dcvsEnable = 1;
					dcvs.dcvsV3Config.powerMode = QNN_HTP_POWERMODE_POWER_SAVER;
					dcvs.dcvsV3Config.setSleepLatency = 1; dcvs.dcvsV3Config.sleepLatency = 200;
					dcvs.dcvsV3Config.setSleepDisable = 1; dcvs.dcvsV3Config.sleepDisable = 0;
					dcvs.dcvsV3Config.setBusParams = 1;
					dcvs.dcvsV3Config.busVoltageCornerMin = QNN_HTP_VCORNER_SVS2;
					dcvs.dcvsV3Config.busVoltageCornerTarget = QNN_HTP_VCORNER_NOM;
					dcvs.dcvsV3Config.busVoltageCornerMax = QNN_HTP_VCORNER_NOM;
					dcvs.dcvsV3Config.setCoreParams = 1;
					dcvs.dcvsV3Config.coreVoltageCornerMin = QNN_HTP_VCORNER_SVS2;
					dcvs.dcvsV3Config.coreVoltageCornerTarget = QNN_HTP_VCORNER_NOM;
					dcvs.dcvsV3Config.coreVoltageCornerMax = QNN_HTP_VCORNER_NOM;

					lat.option = QNN_HTP_POWER_OPT_RPC_CONTROL_LATENCY;
					lat.rpcControlLatencyConfig = 200;
					poll.option = QNN_HTP_POWER_OPT_RPC_POLLING_TIME;
					poll.rpcPollingTimeConfig = 0;

					hmx.option = QNN_HTP_POWER_OPT_HMX_V2;
					hmx.hmxV2Config.hmxPickDefault = 0;
					hmx.hmxV2Config.hmxVoltageCornerMin = QNN_HTP_EXP_VCORNER_LOW_SVS;
					hmx.hmxV2Config.hmxVoltageCornerTarget = QNN_HTP_EXP_VCORNER_NOM;
					hmx.hmxV2Config.hmxVoltageCornerMax = QNN_HTP_EXP_VCORNER_NOM;
					hmx.hmxV2Config.hmxPerfMode = QNN_HTP_CLK_PERF_LOW;

					hmxTo.option = QNN_HTP_POWER_OPT_HMX_TIMEOUT_INTERVAL_US;
					hmxTo.hmxTimeoutIntervalUsConfig = 500;

					const QnnHtpPerfInfrastructure_PowerConfig_t* cfgs[] = { &dcvs, &lat, &poll, &hmx, &hmxTo, nullptr };
					if (perf->setPowerConfig(powerId, cfgs) != QNN_SUCCESS_CODE)
					{
						const QnnHtpPerfInfrastructure_PowerConfig_t* cfgs3[] = { &dcvs, &lat, &poll, nullptr };
						perf->setPowerConfig(powerId, cfgs3);
					}
				}
			}
		}

		// Read QNN context binary & extract graph metadata
		std::vector<uint8_t> bin;
		if (FILE* f = fopen(modelPath.c_str(), "rb"))
		{
			fseek(f, 0, SEEK_END);
			long sz = ftell(f);
			fseek(f, 0, SEEK_SET);
			if (sz > 0 && sz < 128 * 1024 * 1024)
			{
				bin.resize((size_t)sz);
				if (fread(bin.data(), 1, (size_t)sz, f) != (size_t)sz) bin.clear();
			}
			fclose(f);
		}
		if (bin.empty())
		{
			setStatus("Failed to read QuickSRNet context binary");
			shutdown();
			return false;
		}

		QnnSystemContext_Handle_t sysCtx = nullptr;
		const QnnSystemContext_BinaryInfo_t* bi = nullptr;
		Qnn_ContextBinarySize_t biSz = 0;
		if (S->systemContextCreate(&sysCtx) != QNN_SUCCESS_CODE || !sysCtx ||
			S->systemContextGetBinaryInfo(sysCtx, bin.data(), (uint64_t)bin.size(), &bi, &biSz) != QNN_SUCCESS_CODE || !bi)
		{
			if (sysCtx) S->systemContextFree(sysCtx);
			setStatus("QNN binary metadata inspection failed");
			shutdown();
			return false;
		}

		uint32_t ngraphs = 0;
		QnnSystemContext_GraphInfo_t* graphs = nullptr;
		if (bi->version == 1) { ngraphs = bi->contextBinaryInfoV1.numGraphs; graphs = bi->contextBinaryInfoV1.graphs; }
		else if (bi->version == 2) { ngraphs = bi->contextBinaryInfoV2.numGraphs; graphs = bi->contextBinaryInfoV2.graphs; }
		else if (bi->version == 3) { ngraphs = bi->contextBinaryInfoV3.numGraphs; graphs = bi->contextBinaryInfoV3.graphs; }

		const char* gname = nullptr;
		uint32_t nin = 0;
		Qnn_Tensor_t* gin = nullptr;
		Qnn_Tensor_t* gout = nullptr;
		if (ngraphs >= 1 && graphs)
		{
			if (graphs[0].version == 1) { gname = graphs[0].graphInfoV1.graphName; nin = graphs[0].graphInfoV1.numGraphInputs; gin = graphs[0].graphInfoV1.graphInputs; gout = graphs[0].graphInfoV1.graphOutputs; }
			else if (graphs[0].version == 2) { gname = graphs[0].graphInfoV2.graphName; nin = graphs[0].graphInfoV2.numGraphInputs; gin = graphs[0].graphInfoV2.graphInputs; gout = graphs[0].graphInfoV2.graphOutputs; }
			else if (graphs[0].version == 3) { gname = graphs[0].graphInfoV3.graphName; nin = graphs[0].graphInfoV3.numGraphInputs; gin = graphs[0].graphInfoV3.graphInputs; gout = graphs[0].graphInfoV3.graphOutputs; }
		}
		if (!gname || !gin || !gout || nin < 1)
		{
			S->systemContextFree(sysCtx);
			setStatus("Invalid QNN graph metadata");
			shutdown();
			return false;
		}

		std::string graphName(gname);
		for (int s = 0; s < kNumSlots; s++)
		{
			if (!inT[s].cloneFrom(gin[0]) || !outT[s].cloneFrom(gout[0]))
			{
				S->systemContextFree(sysCtx);
				setStatus("Failed to clone QNN tensors");
				shutdown();
				return false;
			}
		}
		hasAuxIn = false;
		auxInData.clear();
		if (nin >= 2)
		{
			if (!auxInT.cloneFrom(gin[1]))
			{
				S->systemContextFree(sysCtx);
				setStatus("Failed to clone QNN aux input tensor");
				shutdown();
				return false;
			}
			std::string auxPath = modelDir + "/quicksrnet_medium_u8_v79_w_dq_6.bin";
			if (FILE* af = fopen(auxPath.c_str(), "rb"))
			{
				fseek(af, 0, SEEK_END);
				long asz = ftell(af);
				fseek(af, 0, SEEK_SET);
				if (asz > 0 && asz < 1024 * 1024)
				{
					auxInData.resize((size_t)asz);
					if (fread(auxInData.data(), 1, (size_t)asz, af) != (size_t)asz) auxInData.clear();
				}
				fclose(af);
			}
			if (auxInData.empty())
			{
				S->systemContextFree(sysCtx);
				setStatus("Missing QuickSRNet aux weight tensor");
				shutdown();
				return false;
			}
			if (auxInT.tensor.version == QNN_TENSOR_VERSION_2)
			{
				auxInT.tensor.v2.memType = QNN_TENSORMEMTYPE_RAW;
				auxInT.tensor.v2.clientBuf.data = auxInData.data();
				auxInT.tensor.v2.clientBuf.dataSize = (uint32_t)auxInData.size();
			}
			else
			{
				auxInT.tensor.v1.memType = QNN_TENSORMEMTYPE_RAW;
				auxInT.tensor.v1.clientBuf.data = auxInData.data();
				auxInT.tensor.v1.clientBuf.dataSize = (uint32_t)auxInData.size();
			}
			hasAuxIn = true;
		}
		S->systemContextFree(sysCtx);

		Qnn_ErrorHandle_t ce = Q->contextCreateFromBinary(backend, device, nullptr, bin.data(), (uint64_t)bin.size(), &ctx, nullptr);
		bin.clear();
		if (ce != QNN_SUCCESS_CODE || !ctx)
		{
			setStatus("QNN contextCreateFromBinary failed");
			NPU_LOGE("contextCreateFromBinary failed rc=0x%llx", (unsigned long long)ce);
			shutdown();
			return false;
		}
		if (Q->graphRetrieve(ctx, graphName.c_str(), &graph) != QNN_SUCCESS_CODE || !graph)
		{
			setStatus("QNN graphRetrieve failed");
			shutdown();
			return false;
		}

		// Allocate 3-slot zero-copy AHardwareBuffer (4096-byte page-aligned per tensor!)
		inW = iw; inH = ih; outW = ow; outH = oh;
		inBytes = (uint64_t)inW * (uint64_t)inH * 3ull;
		outBytes = (uint64_t)outW * (uint64_t)outH * 3ull;
		uint64_t inAligned = alignUp(inBytes, kPageAlign);
		uint64_t outAligned = alignUp(outBytes, kPageAlign);
		uint64_t stride = inAligned + outAligned;
		totalAhbBytes = stride * kNumSlots;
		for (int s = 0; s < kNumSlots; s++)
		{
			inOff[s] = s * stride;
			outOff[s] = s * stride + inAligned;
		}

		AHardwareBuffer_Desc ahbDesc{};
		ahbDesc.width = (uint32_t)totalAhbBytes;
		ahbDesc.height = 1;
		ahbDesc.layers = 1;
		ahbDesc.format = AHARDWAREBUFFER_FORMAT_BLOB;
		// GPU_DATA_BUFFER (1ULL << 24) + CPU_READ/WRITE for zero-copy Adreno + Hexagon FastRPC
		ahbDesc.usage = AHARDWAREBUFFER_USAGE_CPU_READ_OFTEN | AHARDWAREBUFFER_USAGE_CPU_WRITE_OFTEN | (1ULL << 24);
		if (AHardwareBuffer_allocate(&ahbDesc, &ahb) != 0 || !ahb)
		{
			ahbDesc.usage = AHARDWAREBUFFER_USAGE_CPU_READ_OFTEN | AHARDWAREBUFFER_USAGE_CPU_WRITE_OFTEN;
			if (AHardwareBuffer_allocate(&ahbDesc, &ahb) != 0 || !ahb)
			{
				setStatus("AHardwareBuffer allocation failed");
				shutdown();
				return false;
			}
		}

		dmabufFd = extractAhbDmabuf(ahb, totalAhbBytes, &libNativeWin);
		if (dmabufFd < 0)
		{
			setStatus("AHardwareBuffer dmabuf_fd extraction failed");
			shutdown();
			return false;
		}

		// Register all 6 zero-copy tensor slices with QNN HTP
		for (int s = 0; s < kNumSlots; s++)
		{
			Qnn_Tensor_t* ts[2] = { &inT[s].tensor, &outT[s].tensor };
			Qnn_MemHandle_t* mhs[2] = { &inMh[s], &outMh[s] };
			uint64_t offs[2] = { inOff[s], outOff[s] };
			for (int io = 0; io < 2; io++)
			{
				uint32_t r = 0, dt = 0;
				uint32_t* dims = nullptr;
				tensorFields(ts[io], &r, &dims, &dt, nullptr, nullptr, nullptr);

				QnnMemHtp_Descriptor_t hd{};
				hd.type = QNN_HTP_MEM_SHARED_BUFFER;
				hd.size = totalAhbBytes;
				hd.sharedBufferConfig.fd = dmabufFd;
				hd.sharedBufferConfig.offset = offs[io];

				Qnn_MemDescriptor_t md{};
				md.memShape.numDim = r;
				md.memShape.dimSize = dims;
				md.dataType = dt;
				md.memType = QNN_MEM_TYPE_CUSTOM;
				md.customInfo = &hd;

				Qnn_ErrorHandle_t mr = Q->memRegister(ctx, &md, 1, mhs[io]);
				if (mr != QNN_SUCCESS_CODE || !(*mhs[io]))
				{
					setStatus("QNN zero-copy memRegister failed");
					NPU_LOGE("QnnMem_register(slot=%d, io=%d) failed rc=0x%llx", s, io, (unsigned long long)mr);
					shutdown();
					return false;
				}
				if (ts[io]->version == QNN_TENSOR_VERSION_2)
				{
					ts[io]->v2.memType = QNN_TENSORMEMTYPE_MEMHANDLE;
					ts[io]->v2.memHandle = *mhs[io];
				}
				else
				{
					ts[io]->v1.memType = QNN_TENSORMEMTYPE_MEMHANDLE;
					ts[io]->v1.memHandle = *mhs[io];
				}
			}
		}

		// Import the exact same AHardwareBuffer into Vulkan as a storage VkBuffer
		VkExternalMemoryBufferCreateInfo extBufInfo{};
		extBufInfo.sType = VK_STRUCTURE_TYPE_EXTERNAL_MEMORY_BUFFER_CREATE_INFO;
		extBufInfo.handleTypes = VK_EXTERNAL_MEMORY_HANDLE_TYPE_ANDROID_HARDWARE_BUFFER_BIT_ANDROID;

		VkBufferCreateInfo bufInfo{};
		bufInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
		bufInfo.pNext = &extBufInfo;
		bufInfo.size = totalAhbBytes;
		bufInfo.usage = VK_BUFFER_USAGE_STORAGE_BUFFER_BIT;
		bufInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
		if (vkCreateBuffer(dev->device, &bufInfo, nullptr, &vkBuf) != VK_SUCCESS)
		{
			setStatus("Vulkan external AHB VkBuffer creation failed");
			shutdown();
			return false;
		}

		VkAndroidHardwareBufferPropertiesANDROID ahbProps{};
		ahbProps.sType = VK_STRUCTURE_TYPE_ANDROID_HARDWARE_BUFFER_PROPERTIES_ANDROID;
		if (vkGetAhbProps(dev->device, ahb, &ahbProps) != VK_SUCCESS)
		{
			setStatus("vkGetAndroidHardwareBufferPropertiesANDROID failed");
			shutdown();
			return false;
		}

		uint32_t memTypeIdx = UINT32_MAX;
		for (uint32_t i = 0; i < 32; i++)
		{
			if (ahbProps.memoryTypeBits & (1u << i)) { memTypeIdx = i; break; }
		}
		if (memTypeIdx == UINT32_MAX)
		{
			setStatus("No compatible Vulkan memory type for AHB");
			shutdown();
			return false;
		}

		VkImportAndroidHardwareBufferInfoANDROID importInfo{};
		importInfo.sType = VK_STRUCTURE_TYPE_IMPORT_ANDROID_HARDWARE_BUFFER_INFO_ANDROID;
		importInfo.buffer = ahb;

		VkMemoryDedicatedAllocateInfo dedicatedInfo{};
		dedicatedInfo.sType = VK_STRUCTURE_TYPE_MEMORY_DEDICATED_ALLOCATE_INFO;
		dedicatedInfo.pNext = &importInfo;
		dedicatedInfo.buffer = vkBuf;

		VkMemoryAllocateInfo allocInfo{};
		allocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
		allocInfo.pNext = &dedicatedInfo;
		allocInfo.allocationSize = ahbProps.allocationSize;
		allocInfo.memoryTypeIndex = memTypeIdx;
		if (vkAllocateMemory(dev->device, &allocInfo, nullptr, &vkMem) != VK_SUCCESS ||
			vkBindBufferMemory(dev->device, vkBuf, vkMem, 0) != VK_SUCCESS)
		{
			setStatus("Vulkan AHB memory import/bind failed");
			shutdown();
			return false;
		}

		// Build compute pipelines (Prepass & Postpass)
		try
		{
			pointSampler = SamplerBuilder()
				.MinFilter(VK_FILTER_LINEAR)
				.MagFilter(VK_FILTER_LINEAR)
				.AddressMode(VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE)
				.DebugName("NpuLinearSampler")
				.Create(dev);

			preLayout = DescriptorSetLayoutBuilder()
				.AddBinding(0, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_COMPUTE_BIT)
				.AddBinding(1, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 1, VK_SHADER_STAGE_COMPUTE_BIT)
				.DebugName("NpuPrepassLayout")
				.Create(dev);

			postLayout = DescriptorSetLayoutBuilder()
				.AddBinding(0, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 1, VK_SHADER_STAGE_COMPUTE_BIT)
				.AddBinding(1, VK_DESCRIPTOR_TYPE_STORAGE_IMAGE, 1, VK_SHADER_STAGE_COMPUTE_BIT)
				.DebugName("NpuPostpassLayout")
				.Create(dev);

			prePipeLayout = PipelineLayoutBuilder()
				.AddSetLayout(preLayout.get())
				.AddPushConstantRange(VK_SHADER_STAGE_COMPUTE_BIT, 0, sizeof(NpuPushConstants))
				.DebugName("NpuPrepassPipeLayout")
				.Create(dev);

			postPipeLayout = PipelineLayoutBuilder()
				.AddSetLayout(postLayout.get())
				.AddPushConstantRange(VK_SHADER_STAGE_COMPUTE_BIT, 0, sizeof(NpuPushConstants))
				.DebugName("NpuPostpassPipeLayout")
				.Create(dev);

			auto preShader = GLSLCompiler().Type(ShaderType::Compute).AddSource("NpuPrepass.comp", kPrepassCompGlsl).Compile(dev);
			auto postShader = GLSLCompiler().Type(ShaderType::Compute).AddSource("NpuPostpass.comp", kPostpassCompGlsl).Compile(dev);

			prePipeline = ComputePipelineBuilder()
				.Layout(prePipeLayout.get())
				.ComputeShader(preShader)
				.DebugName("NpuPrepassPipeline")
				.Create(dev);

			postPipeline = ComputePipelineBuilder()
				.Layout(postPipeLayout.get())
				.ComputeShader(postShader)
				.DebugName("NpuPostpassPipeline")
				.Create(dev);

			descPool = DescriptorPoolBuilder()
				.AddPoolSize(VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 8)
				.AddPoolSize(VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 4)
				.AddPoolSize(VK_DESCRIPTOR_TYPE_STORAGE_IMAGE, 2)
				.AddPoolSize(VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, 2)
				.MaxSets(4)
				.DebugName("NpuDescPool")
				.Create(dev);

			npuOutImage = ImageBuilder()
				.Size(outW, outH)
				.Samples(VK_SAMPLE_COUNT_1_BIT)
				.Format(VK_FORMAT_R16G16B16A16_SFLOAT)
				.Usage(VK_IMAGE_USAGE_STORAGE_BIT | VK_IMAGE_USAGE_SAMPLED_BIT)
				.DebugName("NpuOutImage")
				.Create(dev);

			npuOutView = ImageViewBuilder()
				.Image(npuOutImage.get(), VK_FORMAT_R16G16B16A16_SFLOAT, VK_IMAGE_ASPECT_COLOR_BIT)
				.DebugName("NpuOutView")
				.Create(dev);
			npuOutLayoutInit = false;

			preDescSet = descPool->allocate(preLayout.get());
			postDescSet = descPool->allocate(postLayout.get());
			presentDescSet = descPool->allocate(renderer->DescriptorSets->GetPresentLayout());

			{
				VkDescriptorBufferInfo bufInfo{};
				bufInfo.buffer = vkBuf;
				bufInfo.offset = 0;
				bufInfo.range = VK_WHOLE_SIZE;

				VkDescriptorImageInfo imgInfo{};
				imgInfo.imageView = npuOutView->view;
				imgInfo.imageLayout = VK_IMAGE_LAYOUT_GENERAL;

				VkWriteDescriptorSet writes[2] = {};
				writes[0].sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
				writes[0].dstSet = postDescSet->set;
				writes[0].dstBinding = 0;
				writes[0].descriptorCount = 1;
				writes[0].descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
				writes[0].pBufferInfo = &bufInfo;

				writes[1].sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
				writes[1].dstSet = postDescSet->set;
				writes[1].dstBinding = 1;
				writes[1].descriptorCount = 1;
				writes[1].descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_IMAGE;
				writes[1].pImageInfo = &imgInfo;

				vkUpdateDescriptorSets(dev->device, 2, writes, 0, nullptr);
			}
		}
		catch (const std::exception& e)
		{
			setStatus(std::string("NPU compute shader init failed: ") + e.what());
			NPU_LOGE("NPU Vulkan compute init failed: %s", e.what());
			shutdown();
			return false;
		}

		stopWorker = false;
		pendingSlot = -1;
		completedCount = 0;
		for (int s = 0; s < kNumSlots; s++) { slotBusy[s] = false; slotValid[s] = false; }
		worker = std::thread(&Impl::workerLoop, this);

		ready = true;
		setStatus("Hexagon NPU active (QuickSRNet 2x zero-copy AHB)");
		NPU_LOGI("Hexagon NPU zero-copy AHB initialized (%dx%d -> %dx%d, %.1f MB AHB, graph=%s)",
			inW, inH, outW, outH, (double)totalAhbBytes / (1024.0 * 1024.0), graphName.c_str());
		return true;
	}
};

HexagonNpuUpscaler::HexagonNpuUpscaler(VulkanRenderDevice* renderer)
	: impl(std::make_unique<Impl>())
{
	impl->renderer = renderer;
}

HexagonNpuUpscaler::~HexagonNpuUpscaler()
{
	if (impl) impl->shutdown();
}

bool HexagonNpuUpscaler::EnsureReady(int inW, int inH, int outW, int outH)
{
	if (!RuneVisualEffects::HexagonNpuEnabled.load(std::memory_order_relaxed))
	{
		RuneVisualEffects::HexagonNpuActive.store(false, std::memory_order_relaxed);
		return false;
	}

	std::string libDir, modelDir;
	{
		std::lock_guard<std::mutex> lk(RuneVisualEffects::HexagonNpuPathMutex);
		libDir = RuneVisualEffects::HexagonNpuLibDir;
		modelDir = RuneVisualEffects::HexagonNpuModelDir;
	}

	if (impl->ready)
	{
		if (inW < outW && impl->cachedLibDir == libDir && impl->cachedModelDir == modelDir)
		{
			RuneVisualEffects::HexagonNpuActive.store(true, std::memory_order_relaxed);
			return true;
		}
		impl->shutdown();
		impl->initAttempted = false;
	}

	if (impl->initAttempted && impl->cachedLibDir == libDir && impl->cachedModelDir == modelDir)
	{
		RuneVisualEffects::HexagonNpuActive.store(false, std::memory_order_relaxed);
		return false;
	}

	impl->initAttempted = true;
	impl->cachedLibDir = libDir;
	impl->cachedModelDir = modelDir;

	bool ok = impl->initInternal(libDir, modelDir, inW, inH, outW, outH);
	RuneVisualEffects::HexagonNpuActive.store(ok, std::memory_order_relaxed);
	return ok;
}

bool HexagonNpuUpscaler::IsReady() const { return impl && impl->ready; }

bool HexagonNpuUpscaler::HasCompletedOutput() const
{
	if (!impl || !impl->ready) return false;
	std::lock_guard<std::mutex> lk(impl->mu);
	return impl->completedCount >= 1;
}

void HexagonNpuUpscaler::RecordPrepass(VulkanCommandBuffer* cmd, VulkanImage*, VulkanImageView* srcView, int slot)
{
	if (!impl->ready || slot < 0 || slot >= kNumSlots) return;
	auto* dev = impl->renderer->Device.get();
	if (impl->boundPreSrc != srcView)
	{
		VkDescriptorImageInfo imgInfo{};
		imgInfo.sampler = impl->pointSampler->sampler;
		imgInfo.imageView = srcView->view;
		imgInfo.imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;

		VkDescriptorBufferInfo bufInfo{};
		bufInfo.buffer = impl->vkBuf;
		bufInfo.offset = 0;
		bufInfo.range = VK_WHOLE_SIZE;

		VkWriteDescriptorSet writes[2] = {};
		writes[0].sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
		writes[0].dstSet = impl->preDescSet->set;
		writes[0].dstBinding = 0;
		writes[0].descriptorCount = 1;
		writes[0].descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
		writes[0].pImageInfo = &imgInfo;

		writes[1].sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
		writes[1].dstSet = impl->preDescSet->set;
		writes[1].dstBinding = 1;
		writes[1].descriptorCount = 1;
		writes[1].descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
		writes[1].pBufferInfo = &bufInfo;

		vkUpdateDescriptorSets(dev->device, 2, writes, 0, nullptr);
		impl->boundPreSrc = srcView;
	}

	NpuPushConstants pc{ (uint32_t)impl->inW, (uint32_t)impl->inH, (uint32_t)(impl->inOff[slot] / 4ull), 0u };
	cmd->bindPipeline(VK_PIPELINE_BIND_POINT_COMPUTE, impl->prePipeline.get());
	cmd->bindDescriptorSet(VK_PIPELINE_BIND_POINT_COMPUTE, impl->prePipeLayout.get(), 0, impl->preDescSet.get());
	cmd->pushConstants(impl->prePipeLayout.get(), VK_SHADER_STAGE_COMPUTE_BIT, 0, sizeof(pc), &pc);
	cmd->dispatch(((impl->inW / 4) + 15) / 16, (impl->inH + 7) / 8, 1);

	VkMemoryBarrier mb{};
	mb.sType = VK_STRUCTURE_TYPE_MEMORY_BARRIER;
	mb.srcAccessMask = VK_ACCESS_SHADER_WRITE_BIT;
	mb.dstAccessMask = VK_ACCESS_MEMORY_READ_BIT;
	vkCmdPipelineBarrier(cmd->buffer, VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT, VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT, 0, 1, &mb, 0, nullptr, 0, nullptr);
}

void HexagonNpuUpscaler::RecordPostpass(VulkanCommandBuffer* cmd, int slot)
{
	if (!impl->ready || slot < 0 || slot >= kNumSlots || !impl->npuOutImage) return;

	PipelineBarrier()
		.AddImage(impl->npuOutImage.get(),
			impl->npuOutLayoutInit ? VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL : VK_IMAGE_LAYOUT_UNDEFINED,
			VK_IMAGE_LAYOUT_GENERAL,
			impl->npuOutLayoutInit ? VK_ACCESS_SHADER_READ_BIT : 0,
			VK_ACCESS_SHADER_WRITE_BIT)
		.Execute(cmd,
			impl->npuOutLayoutInit ? VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT : VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT,
			VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT);
	impl->npuOutLayoutInit = true;

	NpuPushConstants pc{ (uint32_t)impl->outW, (uint32_t)impl->outH, (uint32_t)(impl->outOff[slot] / 4ull), 0u };
	cmd->bindPipeline(VK_PIPELINE_BIND_POINT_COMPUTE, impl->postPipeline.get());
	cmd->bindDescriptorSet(VK_PIPELINE_BIND_POINT_COMPUTE, impl->postPipeLayout.get(), 0, impl->postDescSet.get());
	cmd->pushConstants(impl->postPipeLayout.get(), VK_SHADER_STAGE_COMPUTE_BIT, 0, sizeof(pc), &pc);
	cmd->dispatch(((impl->outW / 4) + 15) / 16, (impl->outH + 7) / 8, 1);

	PipelineBarrier()
		.AddImage(impl->npuOutImage.get(), VK_IMAGE_LAYOUT_GENERAL, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL, VK_ACCESS_SHADER_WRITE_BIT, VK_ACCESS_SHADER_READ_BIT)
		.Execute(cmd, VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT, VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT);
}

VulkanDescriptorSet* HexagonNpuUpscaler::GetPresentDescriptorSet()
{
	if (!impl->ready || !impl->presentDescSet || !impl->renderer->Textures->Scene) return nullptr;
	auto* textures = impl->renderer->Textures.get();
	auto* samplers = impl->renderer->Samplers.get();
	if (impl->boundPresentDepth != textures->Scene->DepthBufferView.get())
	{
		WriteDescriptors write;
		auto* pset = impl->presentDescSet.get();
		write.AddCombinedImageSampler(pset, 0, impl->npuOutView.get(), samplers->PPLinearClamp.get(), VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
		write.AddCombinedImageSampler(pset, 1, textures->DitherImageView.get(), samplers->PPNearestRepeat.get(), VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
		write.AddCombinedImageSampler(pset, 2, textures->Scene->DepthBufferView.get(), samplers->PPLinearClamp.get(), VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
		write.AddCombinedImageSampler(pset, 3, impl->npuOutView.get(), samplers->PPLinearClamp.get(), VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
		write.AddCombinedImageSampler(pset, 4, textures->Scene->AoImageView.get(), samplers->PPLinearClamp.get(), VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
		if (auto* reprojectBuf = impl->renderer->DescriptorSets->GetPresentReprojectBuffer())
			write.AddBuffer(pset, 5, VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, reprojectBuf);
		write.Execute(impl->renderer->Device.get());
		impl->boundPresentDepth = textures->Scene->DepthBufferView.get();
	}
	return impl->presentDescSet.get();
}

void HexagonNpuUpscaler::KickAsync(int slot)
{
	if (!impl->ready || slot < 0 || slot >= kNumSlots) return;
	{
		std::lock_guard<std::mutex> lk(impl->mu);
		impl->slotBusy[slot] = true;
		impl->pendingSlot = slot;
	}
	impl->cvReq.notify_one();
}

void HexagonNpuUpscaler::WaitSlot(int slot)
{
	if (!impl->ready || slot < 0 || slot >= kNumSlots) return;
	std::unique_lock<std::mutex> lk(impl->mu);
	impl->cvDone.wait(lk, [&]() { return !impl->slotBusy[slot] || impl->stopWorker; });
}

void HexagonNpuUpscaler::ResetPipelineState()
{
	if (!impl || !impl->ready) return;
	for (int s = 0; s < kNumSlots; s++) WaitSlot(s);
	std::lock_guard<std::mutex> lk(impl->mu);
	for (int s = 0; s < kNumSlots; s++) impl->slotValid[s] = false;
	impl->completedCount = 0;
	impl->recordingPrepassSlot = -1;
	impl->submittedPrepassSlot = -1;
	impl->queuedPostpassSlot = -1;
}

void HexagonNpuUpscaler::SetPendingFrameSlots(int prepassSlot, int postpassSlot)
{
	if (!impl) return;
	impl->recordingPrepassSlot = prepassSlot;
	impl->queuedPostpassSlot = postpassSlot;
}

void HexagonNpuUpscaler::OnGpuIdleAfterWait()
{
	if (!impl || !impl->ready) return;
	if (impl->submittedPrepassSlot >= 0)
	{
		int s = impl->submittedPrepassSlot;
		impl->submittedPrepassSlot = -1;
		KickAsync(s);
	}
}

void HexagonNpuUpscaler::OnBeforeGpuSubmit()
{
	if (!impl || !impl->ready) return;
	if (impl->queuedPostpassSlot >= 0)
	{
		int s = impl->queuedPostpassSlot;
		impl->queuedPostpassSlot = -1;
		WaitSlot(s);
	}
	if (impl->recordingPrepassSlot >= 0)
	{
		impl->submittedPrepassSlot = impl->recordingPrepassSlot;
		impl->recordingPrepassSlot = -1;
	}
}

double HexagonNpuUpscaler::LastInferenceMs() const { return impl ? impl->lastMs.load(std::memory_order_relaxed) : 0.0; }
const std::string& HexagonNpuUpscaler::StatusMessage() const { return impl->status; }

#endif // __ANDROID__
