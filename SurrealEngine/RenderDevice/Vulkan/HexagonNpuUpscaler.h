#pragma once

#include <cstdint>
#include <memory>
#include <string>

class VulkanRenderDevice;
class VulkanCommandBuffer;
class VulkanDescriptorSet;
class VulkanImage;
class VulkanImageView;

// Optional Qualcomm Hexagon HTP NPU neural upscaler (Direct QNN C API + Zero-Copy AHardwareBuffer).
// Dynamically dlopen()s QNN runtime libraries from the optional org.runeclassic.port.npu plugin
// (or portable/npu/ fallback) with zero static QNN dependency and zero ONNX Runtime.
// Automatically falls back to Tier 2 SGSR v2 whenever unavailable or unsupported.
class HexagonNpuUpscaler
{
public:
	enum class ModelKind
	{
		QuickSRNet2x = 0,
		Fsr412Lite = 1, // Reserved for next-gen temporal neural model
	};

	HexagonNpuUpscaler(VulkanRenderDevice* renderer);
	~HexagonNpuUpscaler();

	// Lazily initialize if HexagonNpuEnabled is true and plugin paths are configured.
	// Returns true when ready to upscale inW x inH -> outW x outH.
	bool EnsureReady(int inW, int inH, int outW, int outH);

	bool IsReady() const;
	bool HasCompletedOutput() const;

	// Record zero-copy GPU compute prepass: PPImage[0] (inW x inH) -> AHB.in[slot].
	void RecordPrepass(VulkanCommandBuffer* cmd, VulkanImage* srcImage, VulkanImageView* srcView, int slot);

	// Record zero-copy GPU compute postpass: AHB.out[slot] -> internal 1080p rgba16f output image.
	// Leaves output image in VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL.
	void RecordPostpass(VulkanCommandBuffer* cmd, int slot);

	// Returns a Present.Layout-compatible descriptor set sampling the NPU output image.
	VulkanDescriptorSet* GetPresentDescriptorSet();

	// Called right after WaitForPending() confirms GPU finished writing AHB.in[slot].
	void KickAsync(int slot);

	// Called right before SubmitCommands() submits a frame whose Postpass reads AHB.out[slot].
	void WaitSlot(int slot);

	// Reset async state on scene resize / menu pause / toggle off.
	void ResetPipelineState();

	// Mark the current frame's slot indices for CommandBufferManager synchronization.
	void SetPendingFrameSlots(int prepassSlot, int postpassSlot);
	void OnGpuIdleAfterWait();
	void OnBeforeGpuSubmit();

	double LastInferenceMs() const;
	const std::string& StatusMessage() const;

private:
	struct Impl;
	std::unique_ptr<Impl> impl;
};
