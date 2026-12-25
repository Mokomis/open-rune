
#include "Precomp.h"
#include "VulkanRenderDevice.h"
#include "HexagonNpuUpscaler.h"
#include "Math/hsb.h"
#include "ShaderOptimizationDefaults.h"
#include "RenderDevice/VisualComparison.h"
#include "CachedTexture.h"
#include "Utils/Logger.h"
#include "Utils/CommandLine.h"
#include "Packages/Engine/Resources/Level/UModel.h"
#include <surrealgpu/vulkanbuilders.h>
#include <surrealgpu/vulkanswapchain.h>
#include <surrealgpu/vulkansurface.h>
#include <surrealwidgets/core/widget.h>
#include <cmath>
#include "ShadowReceiverBounds.h"
#include "Light/LightSystem.h"
#include "Engine.h"
#include "RuneMenu.h"
#include "RuneVisualEffects.h"
#include "RuneCrashReporter.h"
#include "Packages/Engine/Resources/Level/ULevel.h"
#include <cstring>
#include <stdexcept>
#include "Package/Package.h"
#include <cctype>
#include <bit>
#include "CrestWater.h"
#include "Utils/File.h"
#include "Utils/JsonValue.h"

static bool WantsCrestWaterInit()
{
	if (commandline->HasArg("", "--water-model"))
		return commandline->GetArgInt("", "--water-model", 1) == 3;
#if defined(_WIN32) || defined(__APPLE__)
	static const bool saved = []() {
		try {
			auto cfg = Directory::localAppData() / "SurrealEngine/DesktopMenu.json";
			if (std::filesystem::is_regular_file(cfg)) {
				auto j = JsonValue::parse(File::read_all_text(cfg.string()));
				if (j["water"].type() == JsonType::number)
					return j["water"].to_int() == 3;
			}
		} catch (...) {}
		return true; // Default to Crest 3D water on fresh desktop installs.
	}();
	return saved;
#else
	return false;
#endif
}
#include <fstream>
#include "TextureUploader.h"
#include "Packages/Engine/Resources/Textures/UTexture.h"

VulkanRenderDevice::VulkanRenderDevice(Widget* InViewport)
{
	Viewport = InViewport;

	try
	{
		UseDebugLayer = UseDebugLayer || commandline->HasArg("", "--vulkan-validation");
		std::shared_ptr<VulkanInstance> instance = VulkanInstanceBuilder()
			.RequireExtensions(Viewport->GetVulkanInstanceExtensions())
			.OptionalSwapchainColorspace()
			.DebugLayer(UseDebugLayer)
			.Create();
		if (UseDebugLayer)
		{
			if (!instance->DebugLayerActive)
				throw std::runtime_error("Requested Vulkan validation layer is unavailable");
			LogMessage("RUNE_VULKAN_VALIDATION active=1 synchronization=1");
		}

		auto surface = std::make_shared<VulkanSurface>(instance, Viewport->CreateVulkanSurface(instance->Instance));
		if (!surface)
			throw std::runtime_error("No vulkan surface found");

		auto deviceBuilder = VulkanDeviceBuilder();
		deviceBuilder.OptionalDescriptorIndexing();
		deviceBuilder.OptionalRayQuery();
#ifdef __ANDROID__
		deviceBuilder.OptionalExtension("VK_KHR_external_memory");
		deviceBuilder.OptionalExtension("VK_KHR_dedicated_allocation");
		deviceBuilder.OptionalExtension("VK_KHR_get_memory_requirements2");
		deviceBuilder.OptionalExtension("VK_KHR_sampler_ycbcr_conversion");
		deviceBuilder.OptionalExtension("VK_KHR_bind_memory2");
		deviceBuilder.OptionalExtension("VK_KHR_maintenance1");
		deviceBuilder.OptionalExtension("VK_EXT_queue_family_foreign");
		deviceBuilder.OptionalExtension("VK_ANDROID_external_memory_android_hardware_buffer");
#endif
		deviceBuilder.Surface(surface);
		deviceBuilder.SelectDevice(VkDeviceIndex);
		Device = deviceBuilder.Create(surface->Instance);

		SupportsBindless =
			!commandline->HasArg("", "--vulkan-no-bindless") &&
			Device->EnabledFeatures.DescriptorIndexing.descriptorBindingPartiallyBound &&
			Device->EnabledFeatures.DescriptorIndexing.runtimeDescriptorArray &&
			Device->EnabledFeatures.DescriptorIndexing.shaderSampledImageArrayNonUniformIndexing;
#ifdef OPENRUNE_APPLE_MOBILE
		{
			// Apple GPUs before A13 only have tier-1 Metal argument buffers (16 samplers and 96
			// textures per stage). MoltenVK still reports large update-after-bind limits, and the
			// 256-entry combined-sampler array then fails pipeline compilation on an A12 Apple TV.
			const auto& limits = Device->PhysicalDevice.Properties.Properties.limits;
			LogMessage("RUNE_APPLE_DESCRIPTOR_LIMITS samplers=" + std::to_string(limits.maxPerStageDescriptorSamplers) +
				" images=" + std::to_string(limits.maxPerStageDescriptorSampledImages));
			if (limits.maxPerStageDescriptorSamplers < 256 || limits.maxPerStageDescriptorSampledImages < 256)
				SupportsBindless = false;
		}
#endif

		LogMessage("RUNE_VULKAN_BINDLESS enabled=" + std::to_string(SupportsBindless ? 1 : 0));

		// Most Mali/PowerVR GPUs can't sample BC (DXT). Use the original uncompressed
		// mips when a texture has them, and decode BC1-BC3 on the CPU otherwise.
		// --render-disable-bc forces this path for testing on BC-capable GPUs.
		const bool bcSupported = Device->EnabledFeatures.Features.textureCompressionBC && !commandline->HasArg("", "--render-disable-bc");
		const bool etc2Supported = Device->EnabledFeatures.Features.textureCompressionETC2 != VK_FALSE;
		const bool etc2Transcode = !bcSupported && etc2Supported && commandline->GetArgInt("", "--render-etc2-transcode", 1) != 0;
		UTexture::PreferUncompressed = !bcSupported && !etc2Transcode;
		TextureUploader::DecodeBC = !bcSupported;
		TextureUploader::TranscodeBCtoETC2 = etc2Transcode;
		// Test hook: keep the compressed mips but decode them on the CPU.
		if (commandline->HasArg("", "--render-force-bc-decode")) { UTexture::PreferUncompressed = false; TextureUploader::DecodeBC = true; }
		LogMessage("RUNE_TEXTURE_BC supported=" + std::to_string(bcSupported ? 1 : 0) +
			" device=" + std::to_string(Device->EnabledFeatures.Features.textureCompressionBC ? 1 : 0) +
			" etc2_transcode=" + std::to_string(etc2Transcode ? 1 : 0));

        // Packed positive HDR halves scene/bloom bandwidth. Android is validated
        // with it; other platforms keep their existing format until tested.
#ifdef __ANDROID__
        constexpr int packedHdrDefault=1;
#else
        constexpr int packedHdrDefault=0;
#endif
        if(commandline->GetArgInt("","--render-packed-hdr",packedHdrDefault)!=0) {
            VkFormatProperties properties{};
            vkGetPhysicalDeviceFormatProperties(Device->PhysicalDevice.Device,VK_FORMAT_B10G11R11_UFLOAT_PACK32,&properties);
            const auto required=VK_FORMAT_FEATURE_COLOR_ATTACHMENT_BIT|VK_FORMAT_FEATURE_COLOR_ATTACHMENT_BLEND_BIT|
                VK_FORMAT_FEATURE_SAMPLED_IMAGE_BIT|VK_FORMAT_FEATURE_SAMPLED_IMAGE_FILTER_LINEAR_BIT;
            VkImageFormatProperties image{};
            auto supported=vkGetPhysicalDeviceImageFormatProperties(Device->PhysicalDevice.Device,VK_FORMAT_B10G11R11_UFLOAT_PACK32,
                VK_IMAGE_TYPE_2D,VK_IMAGE_TILING_OPTIMAL,VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT|VK_IMAGE_USAGE_SAMPLED_BIT|
                VK_IMAGE_USAGE_TRANSFER_SRC_BIT|VK_IMAGE_USAGE_TRANSFER_DST_BIT,0,&image);
            const auto& limits=Device->PhysicalDevice.Properties.Properties.limits;
            // Require the sample counts actually exposed for mobile/desktop MSAA (up to 4x)
            // rather than failing packed HDR on Mali/mobile drivers that omit unused 8x/16x bits.
            const auto deviceSamples=limits.sampledImageColorSampleCounts & limits.sampledImageDepthSampleCounts & limits.sampledImageStencilSampleCounts & limits.sampledImageIntegerSampleCounts;
            const auto requiredSamples=VK_SAMPLE_COUNT_1_BIT | (deviceSamples & (VK_SAMPLE_COUNT_2_BIT | VK_SAMPLE_COUNT_4_BIT));
            if(supported==VK_SUCCESS && (properties.optimalTilingFeatures&required)==required &&
                (image.sampleCounts&requiredSamples)==requiredSamples)
                SceneColorFormat=VK_FORMAT_B10G11R11_UFLOAT_PACK32;
        }
        LogMessage("RUNE_PACKED_HDR enabled="+std::to_string(SceneColorFormat==VK_FORMAT_B10G11R11_UFLOAT_PACK32));
        // These transforms and contact-light values are shared by every draw.
        // A uniform buffer avoids repeated general-purpose storage-buffer reads.
#ifdef __ANDROID__
        constexpr int uniformShadowDefault=1;
#else
        constexpr int uniformShadowDefault=0;
#endif
        UniformShadowData=commandline->GetArgInt("","--render-uniform-shadow-data",uniformShadowDefault)!=0;
        LogMessage("RUNE_UNIFORM_SHADOW_DATA enabled="+std::to_string(UniformShadowData));
		Commands.reset(new CommandBufferManager(this));
		Samplers.reset(new SamplerManager(this));
		Textures.reset(new TextureManager(this));
		Buffers.reset(new BufferManager(this));
		int defaultOverlap = 0;
#if defined(__ANDROID__) || defined(__APPLE__) || defined(__linux__)
		defaultOverlap = 1;
#endif
		PreferMailbox = commandline->GetArgInt("", "--render-mailbox", defaultOverlap) != 0;
        CullShadowReceivers=commandline->GetArgInt("","--render-shadow-receivers",1)!=0;
        LogMessage("RUNE_SHADOW_RECEIVERS enabled="+std::to_string(CullShadowReceivers));
#ifdef __ANDROID__
        constexpr int groupShadowsDefault = 1;
#else
        constexpr int groupShadowsDefault = 0;
#endif
        GroupShadowPasses=commandline->GetArgInt("","--render-group-shadows",groupShadowsDefault)!=0;
        LogMessage("RUNE_SHADOW_GROUPING enabled="+std::to_string(GroupShadowPasses));
        // Qualified tile-renderer paths avoid a separate MSAA color resolve/store.
        // Keep unqualified devices and drivers on their previous defaults.
        const int inPassResolveDefault = UsesQualifiedShaderDefaults(*Device) ? 1 : 0;
        InPassResolve = commandline->GetArgInt("", "--render-inpass-resolve", inPassResolveDefault) != 0;
		LogMessage("RUNE_VULKAN_INPASS_RESOLVE enabled=" + std::to_string(InPassResolve));
		OmitUnusedHit = commandline->GetArgInt("", "--render-omit-hit", defaultOverlap) != 0;
		LogMessage("RUNE_VULKAN_OMIT_HIT enabled=" + std::to_string(OmitUnusedHit));
		DiscardUnusedHit = commandline->GetArgInt("", "--render-discard-hit", 0) != 0;
		LogMessage("RUNE_VULKAN_DISCARD_HIT enabled=" + std::to_string(DiscardUnusedHit));
		OverlapFrames = commandline->GetArgInt("", "--render-overlap", defaultOverlap) != 0;
		if (OverlapFrames)
			AlternateBuffers = std::make_unique<BufferManager>(this);
		LogMessage("RUNE_VULKAN_OVERLAP enabled=" + std::to_string(OverlapFrames));
        if(WantsCrestWaterInit()) {
            try {
                Crest=std::make_unique<CrestWater>(Device.get());
                LogMessage("RUNE_CREST_NATIVE initialized=1 version=4.23.0 fft=128 cascades=16 unity_runtime=0");
            } catch (const std::exception& e) {
                Crest.reset();
                LogMessage(std::string("RUNE_CREST_NATIVE initialized=0 fallback=enhanced reason=") + e.what());
            }
        }
		Shaders.reset(new ShaderManager(this));
		Uploads.reset(new UploadManager(this));
		CreateShadowImage();
        CreateWaterImage();
		DescriptorSets.reset(new DescriptorSetManager(this));
		SceneStoreOverride = clamp(commandline->GetArgInt("", "--render-scene-stores", -1), -1, 2);
#ifdef __ANDROID__
		QualifiedSceneStores = UsesQualifiedShaderDefaults(*Device);
#endif
		ProfileSceneStores = commandline->HasArg("", "--frame-benchmark");
		RenderPasses.reset(new RenderPassManager(this));
		Framebuffers.reset(new FramebufferManager(this));
		HexagonNpu = std::make_unique<HexagonNpuUpscaler>(this);
        CreateShadowPass();

		const auto& props = Device->PhysicalDevice.Properties.Properties;
		{
			bool hasRQ = false, hasAS = false;
			for (const auto& ext : Device->PhysicalDevice.Extensions)
			{
				if (std::strcmp(ext.extensionName, "VK_KHR_ray_query") == 0) hasRQ = true;
				else if (std::strcmp(ext.extensionName, "VK_KHR_acceleration_structure") == 0) hasAS = true;
			}
			RayQuerySupported = hasRQ && hasAS;
			LogMessage("RUNE_VULKAN_RAY_QUERY supported=" + std::to_string(RayQuerySupported ? 1 : 0));
		}

		std::string deviceType;
		switch (props.deviceType)
		{
		case VK_PHYSICAL_DEVICE_TYPE_OTHER: deviceType = "other"; break;
		case VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU: deviceType = "integrated gpu"; break;
		case VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU: deviceType = "discrete gpu"; break;
		case VK_PHYSICAL_DEVICE_TYPE_VIRTUAL_GPU: deviceType = "virtual gpu"; break;
		case VK_PHYSICAL_DEVICE_TYPE_CPU: deviceType = "cpu"; break;
		default: deviceType = std::to_string((int)props.deviceType); break;
		}

		std::string apiVersion = std::to_string(VK_VERSION_MAJOR(props.apiVersion)) + "." + std::to_string(VK_VERSION_MINOR(props.apiVersion)) + "." + std::to_string(VK_VERSION_PATCH(props.apiVersion));
		std::string driverVersion = std::to_string(VK_VERSION_MAJOR(props.driverVersion)) + "." + std::to_string(VK_VERSION_MINOR(props.driverVersion)) + "." + std::to_string(VK_VERSION_PATCH(props.driverVersion));

		LogMessage(std::string("Vulkan device: ") + props.deviceName);
		RuneCrashReporter::SetGpuInfo(props.deviceName, "Vulkan " + apiVersion + " / driver " + driverVersion);
		{
			std::string devLower = props.deviceName;
			for (char& c : devLower) c = (char)std::tolower((unsigned char)c);
			if (devLower.find("vangogh") != std::string::npos || devLower.find("custom gpu 0932") != std::string::npos ||
				devLower.find("sephiroth") != std::string::npos || devLower.find("galileo") != std::string::npos)
			{
				RuneShadows::DetectedSteamDeckGpu.store(true);
				LogMessage("RUNE_STEAM_DECK_PROFILE active=1 source=vulkan_gpu");
			}
		}
#ifdef __ANDROID__
        VkPhysicalDeviceDriverProperties driver = {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DRIVER_PROPERTIES};
        VkPhysicalDeviceProperties2 properties = {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2};
        properties.pNext = &driver;
        vkGetPhysicalDeviceProperties2(Device->PhysicalDevice.Device, &properties);
        std::fprintf(stderr, "RUNE_VULKAN_DRIVER gpu=%s id=%d name=%s info=%s\n",
            props.deviceName, int(driver.driverID), driver.driverName, driver.driverInfo);
        const char* requested = std::getenv("OPENRUNE_VULKAN_DRIVER");
        if (requested && std::strcmp(requested, "turnip") == 0 && driver.driverID != VK_DRIVER_ID_MESA_TURNIP)
            Exception::Throw("Turnip requested but a different driver was loaded");
#endif
		LogMessage("Vulkan device type: " + deviceType);
		LogMessage("Vulkan version: " + apiVersion + " (api) " + driverVersion + " (driver)");
	}
	catch (const std::exception& e)
	{
		Exception::Throw(std::string("Could not create vulkan renderer: ") + e.what());
	}
}

VulkanRenderDevice::~VulkanRenderDevice()
{
	if (Commands)
		Commands->WaitForPending();
	if (Device)
		vkDeviceWaitIdle(Device->device);

	HexagonNpu.reset();
	WaterFramebuffer.reset(); WaterColorView.reset(); WaterDepthView.reset(); WaterHitView.reset();
    WaterColor.reset(); WaterDepth.reset(); WaterHit.reset();
    ShadowFramebuffer.reset(); ShadowPipeline.Pipeline.reset();
    ShadowPass.reset(); ShadowPassContinue.reset();
    Framebuffers.reset();
	RenderPasses.reset();
	DescriptorSets.reset();
	Uploads.reset();
	Shaders.reset();
	Buffers.reset();
	AlternateBuffers.reset();
	Textures.reset();
	Samplers.reset();
	RecordedScene.reset();
	if (ProfileSceneStores)
		LogMessage("RUNE_SCENE_STORES mode=" + std::to_string(SceneStoreMode) +
			" recorded=" + std::to_string(RecordedSceneSegments) +
			" color_discard=" + std::to_string(DiscardedSceneColor) +
			" depth_discard=" + std::to_string(DiscardedSceneDepth));
	Commands.reset();

    Crest.reset();
	WaterView.reset(); WaterImage.reset();
    ShadowView.reset(); ShadowImage.reset(); ShadowSampler.reset();
    StaticBspShadow.vertexBuffer.reset(); StaticBspShadow.ranges.clear(); StaticBspShadow.model = nullptr;
    StaticBspSurfaceCache.clear();
	Device.reset();
}

void VulkanPrintLog(const char* typestr, const std::string& msg)
{
	LogMessage(std::string("[") + typestr + "] " + msg);
}

void VulkanError(const char* text)
{
	throw std::runtime_error(text);
}

void VulkanRenderDevice::SubmitFrame(bool present, int presentWidth, int presentHeight, bool presentFullscreen)
{
	Commands->SubmitCommands(present, presentWidth, presentHeight, presentFullscreen, !OverlapFrames || !present || HitData);
	if (present && OverlapFrames)
		Buffers.swap(AlternateBuffers);

	Batch.SceneIndexStart = 0;
	Buffers->MeshLightCount = 0;
	SceneVertexPos = 0;
	SceneIndexPos = 0;
}

void VulkanRenderDevice::Flush(bool AllowPrecache)
{
	if (IsLocked)
	{
        if (ScenePassDeferred && !DrawingShadow && !WaterReflectionActive) StartScenePass();
		DrawBatch(Commands->GetDrawCommands());
		EndSceneSegment();
		SubmitFrame(false, 0, 0, false);

		ClearTextureCache();
        if(DrawingShadow){BeginShadowPass(true);return;}
        if(WaterReflectionActive){BeginWaterPass(true);return;}

		ResumeScenePass();
	}
	else
	{
		ClearTextureCache();
	}

	if (AllowPrecache && UsePrecache)
		PrecacheOnFlip = 1;
}

void VulkanRenderDevice::Lock(vec4 InFlashScale, vec4 InFlashFog, vec4 ScreenClear, uint8_t* InHitData, int* InHitSize)
{
	*Buffers->ShadowLighting = {};
    Buffers->ShadowLighting->CameraPosition.w = (WorldFeatures & 512) ? 1.0f : 0.0f;
    if (!ShadowInitialized)
    {
        PipelineBarrier().AddImage(ShadowImage.get(), VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,
            0, VK_ACCESS_SHADER_READ_BIT, VK_IMAGE_ASPECT_DEPTH_BIT)
            .Execute(Commands->GetDrawCommands(), VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT, VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT);
        ShadowInitialized = true;
    }
    if (!WaterInitialized) {
        PipelineBarrier().AddImage(WaterImage.get(),VK_IMAGE_LAYOUT_UNDEFINED,VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,0,VK_ACCESS_SHADER_READ_BIT)
            .Execute(Commands->GetDrawCommands(),VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT,VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT);
        WaterInitialized=true;
    }
    if(Crest && !Crest->Initialized) {
        Commands->SetProfilePass(CommandBufferManager::GpuPass::Water);
        Crest->Update(Commands->GetDrawCommands(),WaterViewTime);
        if(Crest->Frames==1 || (commandline->HasArg("","--trace-rune-water") && Crest->Frames%120==0))
            LogMessage("RUNE_CREST_FFT frame="+std::to_string(Crest->Frames)+" time="+std::to_string(WaterViewTime));
    }
    HitData = InHitData;
	DiscardHitThisFrame = DiscardUnusedHit && !InHitData;
	OmitHitThisFrame = OmitUnusedHit && !InHitData;
	HitSize = InHitSize;

    if(commandline->HasArg("","--trace-rune-water") && Textures->Scene) {
        static int width=0,height=0,samples=0;
        if(width!=Textures->Scene->Width || height!=Textures->Scene->Height || samples!=int(Textures->Scene->SceneSamples)) {
            width=Textures->Scene->Width;height=Textures->Scene->Height;samples=int(Textures->Scene->SceneSamples);
            LogMessage("RUNE_WATER_TARGET width="+std::to_string(width)+" height="+std::to_string(height)+" samples="+std::to_string(samples));
        }
    }
	FlashScale = InFlashScale;
	FlashFog = InFlashFog;

	pushconstants.hitIndex = 0;
	ForceHitIndex = -1;

	// If frame textures no longer match the window or user settings, recreate them along with the swap chain
	int renderWidth = GetRenderWidth();
	int renderHeight = GetRenderHeight();
	if (!Textures->Scene || Textures->Scene->Width != renderWidth || Textures->Scene->Height != renderHeight || Textures->Scene->Multisample != GetSettingsMultisample())
	{
		Commands->WaitForPending();
		Framebuffers->DestroySceneFramebuffer();
        WaterFramebuffer.reset(); CachedWaterValid=false;
		Textures->Scene.reset();
		Textures->Scene.reset(new SceneTextures(this, renderWidth, renderHeight, GetSettingsMultisample()));
#ifdef __ANDROID__
		LogMessage("ANDROID_RENDER_TARGET size=" + std::to_string(renderWidth) + "x" + std::to_string(renderHeight) + " scale=" + std::to_string(ResolutionScale) + " samples=" + std::to_string(Textures->Scene->SceneSamples));
#endif
		// Discard final MSAA color/depth stores when resolving in-pass on qualified tile GPUs.
		const bool defaultDiscard = QualifiedSceneStores && UsesInPassResolve() &&
			(Textures->Scene->SceneSamples == VK_SAMPLE_COUNT_4_BIT || Textures->Scene->SceneSamples == VK_SAMPLE_COUNT_2_BIT);
		SceneStoreMode = SceneStoreOverride >= 0 ? SceneStoreOverride : int(defaultDiscard);
		RenderPasses->CreateRenderPass();
		RenderPasses->CreatePipelines();
		Framebuffers->CreateSceneFramebuffer();
		DescriptorSets->UpdateFrameDescriptors();
	}

	auto cmdbuffer = Commands->GetDrawCommands();
    if(Crest)Crest->InitializeCapture(cmdbuffer);

	// Special thanks to Khronos and AMD for making this absolute hell to use.
	VkAccessFlags srcColorAccess = VK_ACCESS_TRANSFER_READ_BIT | VK_ACCESS_SHADER_READ_BIT | VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_COLOR_ATTACHMENT_READ_BIT;
	VkAccessFlags dstColorAccess = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_COLOR_ATTACHMENT_READ_BIT;
	VkAccessFlags srcDepthAccess = VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_READ_BIT | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
	VkAccessFlags dstDepthAccess = VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_READ_BIT | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
	VkPipelineStageFlags srcStages = VK_PIPELINE_STAGE_TRANSFER_BIT | VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT | VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT | VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT;
	VkPipelineStageFlags dstStages = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT | VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT;

	PipelineBarrier()
		.AddImage(Textures->Scene->ColorBuffer.get(), VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, srcColorAccess, dstColorAccess)
		.AddImage(Textures->Scene->HitBuffer.get(), VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, srcColorAccess, dstColorAccess)
		.AddImage(Textures->Scene->DepthBuffer.get(), VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL, srcDepthAccess, dstDepthAccess, VK_IMAGE_ASPECT_DEPTH_BIT)
		.Execute(cmdbuffer, srcStages, dstStages);

    DeferredScreenClear = ScreenClear;
    // On tile GPUs an empty MSAA color pass before the shadow pass needlessly
    // stores/reloads the full native color and depth targets. Delay it until
    // after shadows unless a PreRender script actually draws something.
    ScenePassDeferred = true;
    if (!(WorldFeatures & (512|2048))) StartScenePass();
    IsLocked = true;
}

void VulkanRenderDevice::StartScenePass()
{
	if (Buffers && Buffers->ShadowLighting)
	{
		// Forward+ dynamic moving lights (weapon clashes, carried torches, projectiles, magic glows).
		int dynCount = 0;
		if (engine && engine->LaunchInfo.IsRune() && (WorldFeatures & 512) != 0 && engine->Level)
		{
			RuneClashPresentation::FlashLight flashes[6];
			int nFlash = RuneClashPresentation::CollectFlashLights(flashes, 6, engine->TotalTime);
			for (int i = 0; i < nFlash && dynCount < 16; ++i)
			{
				Buffers->ShadowLighting->DynamicLightPosRadius[dynCount] = vec4(flashes[i].pos, flashes[i].invRadiusSq);
				Buffers->ShadowLighting->DynamicLightColor[dynCount] = vec4(flashes[i].color, 1.0f);
				++dynCount;
			}
			const vec3 cam = engine->CameraLocation;
			for (UActor* a : engine->Level->Actors)
			{
				if (dynCount >= 16) break;
				if (!a || a->bDeleteMe() || a->bHidden() || a->LightType() == LT_None || a->LightBrightness() == 0 || a->LightRadius() == 0)
					continue;
				// Only collect moving/dynamic lights here so static level torches are not double-lit.
				const bool dynamicActor = (a->Physics() != PHYS_None) || (a->Owner() != nullptr);
				if (!dynamicActor) continue;
				const float radius = std::max(float(a->LightRadius()) * 25.0f, 64.0f);
				const vec3 d = a->Location() - cam;
				if (dot(d, d) > (radius + 1400.0f) * (radius + 1400.0f)) continue;
				const float h = (float(a->LightHue()) / 255.0f) * 6.0f;
				const float s = 1.0f - (float(a->LightSaturation()) / 255.0f);
				const float v = (float(a->LightBrightness()) / 255.0f) * 0.85f;
				const int hi = int(h) % 6;
				const float f = h - std::floor(h);
				const float p = v * (1.0f - s), q = v * (1.0f - f * s), t = v * (1.0f - (1.0f - f) * s);
				vec3 rgb;
				switch (hi) {
				case 0: rgb = vec3(v, t, p); break; case 1: rgb = vec3(q, v, p); break;
				case 2: rgb = vec3(p, v, t); break; case 3: rgb = vec3(p, q, v); break;
				case 4: rgb = vec3(t, p, v); break; default: rgb = vec3(v, p, q); break;
				}
				Buffers->ShadowLighting->DynamicLightPosRadius[dynCount] = vec4(a->Location(), 1.0f / (radius * radius));
				Buffers->ShadowLighting->DynamicLightColor[dynCount] = vec4(rgb, 1.0f);
				++dynCount;
			}
		}
		Buffers->ShadowLighting->DynamicLightMeta = vec4(float(dynCount), 0.0f, 0.0f, 0.0f);
		CpuShadowLighting = *Buffers->ShadowLighting;
	}
	LastMeshLightIndex = -1;
	ActiveFlashLightCount = (engine && engine->LaunchInfo.IsRune()) ? RuneClashPresentation::CollectFlashLights(ActiveFlashLights, 2, engine->TotalTime) : 0;
	BeginSceneSegment(false);
}

void VulkanRenderDevice::BeginSceneRenderPass(VulkanCommandBuffer* commands, VulkanRenderPass* pass, VkSubpassContents contents)
{
	PrepareResolveTarget(commands, SceneContinuation);
	RenderPassBegin()
		.RenderPass(pass)
		.Framebuffer(Framebuffers->GetSceneFramebuffer(OmitHitThisFrame))
		.RenderArea(0, 0, Textures->Scene->Width, Textures->Scene->Height)
		.AddClearColor(DeferredScreenClear.x, DeferredScreenClear.y, DeferredScreenClear.z, DeferredScreenClear.w)
		.AddClearColor(0.0f, 0.0f, 0.0f, 0.0f)
		.AddClearDepthStencil(1.0f, 0)
		.Execute(commands, contents);
}

void VulkanRenderDevice::BindSceneBuffers(VulkanCommandBuffer* commands)
{
	VkBuffer vertexBuffers[] = { Buffers->SceneVertexBuffer->buffer };
	VkDeviceSize offsets[] = { 0 };
	commands->bindVertexBuffers(0, 1, vertexBuffers, offsets);
	commands->bindIndexBuffer(Buffers->SceneIndexBuffer->buffer, 0, VK_INDEX_TYPE_UINT32);
}

void VulkanRenderDevice::BeginSceneSegment(bool continuation)
{
	Commands->SetProfilePass(CommandBufferManager::GpuPass::Scene);
	SceneContinuation = continuation;
	auto* pass = RenderPasses->GetScenePass(continuation, DiscardHitThisFrame, OmitHitThisFrame);
	if (SceneStoreMode && OmitHitThisFrame)
	{
		// Record a segment before deciding whether another pass will load it.
		// A water capture or an overflow flush keeps the original store ops.
		RecordedScene = Commands->BeginSceneCommands(pass, Framebuffers->GetSceneFramebuffer(true));
		BindSceneBuffers(RecordedScene.get());
		if (viewportdesc.width > 0.0f && viewportdesc.height > 0.0f)
			RecordedScene->setViewport(0, 1, &viewportdesc);
	}
	else
	{
		auto* commands = Commands->GetDrawCommands();
		BeginSceneRenderPass(commands, pass, VK_SUBPASS_CONTENTS_INLINE);
		BindSceneBuffers(commands);
		if (continuation) commands->setViewport(0, 1, &viewportdesc);
	}
	ScenePassDeferred = false;
	ScenePassActive = true;
}

void VulkanRenderDevice::EndSceneSegment(bool final)
{
	if (!ScenePassActive && !RecordedScene && !DrawingShadow && !WaterReflectionActive)
		return;
	auto* commands = Commands->GetDrawCommands();
	if (RecordedScene)
	{
		auto* pass = RenderPasses->GetScenePass(SceneContinuation, DiscardHitThisFrame, OmitHitThisFrame);
		if (final && SceneStoreMode == 1)
		{
			const bool needsDepth = AmbientOcclusionMode() != 0;
			auto* optimized = needsDepth ? RenderPasses->Scene.FinalNoHitKeepDepth[SceneContinuation].get() :
				RenderPasses->Scene.FinalNoHit[SceneContinuation].get();
			if (optimized)
			{
				pass = optimized;
				DiscardedSceneColor += UsesInPassResolve();
				DiscardedSceneDepth += !needsDepth;
			}
		}

		RecordedScene->end();
		BeginSceneRenderPass(commands, pass, VK_SUBPASS_CONTENTS_SECONDARY_COMMAND_BUFFERS);
		commands->executeCommands(1, &RecordedScene->buffer);
		Commands->FrameDeleteList->sceneCommands.push_back(std::move(RecordedScene));
		++RecordedSceneSegments;
	}
	commands->endRenderPass();
	ScenePassActive = false;
}

void VulkanRenderDevice::FlushDrawBatchAndWait()
{
    if (ScenePassDeferred && !DrawingShadow && !WaterReflectionActive) StartScenePass();
	DrawBatch(Commands->GetDrawCommands());
	EndSceneSegment();
	SubmitFrame(false, 0, 0, false);

	if (DrawingShadow) { BeginShadowPass(true); return; }
    if (WaterReflectionActive) { BeginWaterPass(true); return; }
    ResumeScenePass();
}

void VulkanRenderDevice::ResumeScenePass()
{
    auto drawcommands = Commands->GetDrawCommands();

    VkAccessFlags srcColorAccess = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_COLOR_ATTACHMENT_READ_BIT;
	VkAccessFlags dstColorAccess = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_COLOR_ATTACHMENT_READ_BIT;
	VkAccessFlags srcDepthAccess = VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_READ_BIT | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
	VkAccessFlags dstDepthAccess = VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_READ_BIT | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
	VkPipelineStageFlags srcStages = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT | VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT;
	VkPipelineStageFlags dstStages = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT | VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT;

	PipelineBarrier()
		.AddImage(Textures->Scene->ColorBuffer.get(), VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, srcColorAccess, dstColorAccess)
		.AddImage(Textures->Scene->HitBuffer.get(), VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, srcColorAccess, dstColorAccess)
		.AddImage(Textures->Scene->DepthBuffer.get(), VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL, VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL, srcDepthAccess, dstDepthAccess, VK_IMAGE_ASPECT_DEPTH_BIT)
		.Execute(drawcommands, srcStages, dstStages);

	BeginSceneSegment(true);
}

void VulkanRenderDevice::Unlock(bool Blit)
{
	struct UnlockGuard
	{
		VulkanRenderDevice* self;
		~UnlockGuard()
		{
			self->HitQueryStack.clear();
			self->HitQueries.clear();
			self->HitBuffer.clear();
			self->HitData = nullptr;
			self->HitSize = nullptr;
			self->Batch.Pipeline = nullptr;
			self->Batch.TextureSet = nullptr;
			self->ScenePassActive = false;
			self->ScenePassDeferred = false;
			self->IsLocked = false;
		}
	} unlockGuard{ this };
    if (ScenePassDeferred) StartScenePass();
	DrawBatch(Commands->GetDrawCommands());
	EndSceneSegment(true);
	if (AmbientOcclusionMode() != 0)
	{
		PipelineBarrier().AddImage(Textures->Scene->DepthBuffer.get(),
			VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,
			VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT, VK_ACCESS_SHADER_READ_BIT, VK_IMAGE_ASPECT_DEPTH_BIT)
			.Execute(Commands->GetDrawCommands(), VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT, VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT);
	}

	Commands->SetProfilePass(CommandBufferManager::GpuPass::Resolve);
	BlitSceneToPostprocess();
	if (Bloom || VisualEnhanced)
	{
		Commands->SetProfilePass(CommandBufferManager::GpuPass::Bloom);
		RunBloomPass();
	}
	Commands->SetProfilePass(CommandBufferManager::GpuPass::Other);

	int windowWidth = Viewport->GetNativePixelWidth();
	int windowHeight = Viewport->GetNativePixelHeight();

	SubmitFrame(Blit ? true : false, windowWidth, windowHeight, Viewport->IsFullscreen());
	RenderPasses->SavePipelineCacheWhenIdle();
    if (Blit) {
        auto dimension=[](int value) { return uint64_t(clamp(value,0,32767)); };
        VisualComparison::ScalingSnapshot.store(dimension(Textures->Scene->Width) |
            (dimension(Textures->Scene->Height)<<15) | (dimension(windowWidth)<<30) |
            (dimension(windowHeight)<<45) | (uint64_t(UpscaleSGSR && ResolutionScale<1.0f)<<60));
    }

	Batch.Pipeline = nullptr;
	Batch.TextureSet = nullptr;

	if (Samplers->LODBias != LODBias || Samplers->RequestedAnisotropy != TextureAnisotropy)
	{
		Commands->WaitForPending();
		Batch.TextureSet = nullptr;
		DescriptorSets->ClearCache();
		Textures->ClearAllBindlessIndexes();
		Samplers->CreateSceneSamplers();
	}

	if (HitData)
	{
		// Look for the last hit
		int width = HitWidth;
		int height = HitHeight;
		int hit = 0;
		const int32_t* data = (const int32_t*)Textures->Scene->StagingHitBuffer->Map(0, width * height * sizeof(int32_t));
		if (data)
		{
			for (int y = 0; y < height; y++)
			{
				const int* line = data + y * width;
				for (int x = 0; x < width; x++)
				{
					hit = std::max(hit, line[x]);
				}
			}
			Textures->Scene->StagingHitBuffer->Unmap();
		}
		hit--;

		hit = std::max(hit, ForceHitIndex);

		if (hit >= 0 && hit < (int)HitQueries.size())
		{
			const HitQuery& query = HitQueries[hit];
			memcpy(HitData, HitBuffer.data() + query.Start, query.Count);
			*HitSize = query.Count;
		}
		else
		{
			*HitSize = 0;
		}
	}

	HitQueryStack.clear();
	HitQueries.clear();
	HitBuffer.clear();
	HitData = nullptr;
	HitSize = nullptr;

	IsLocked = false;
}

bool VulkanRenderDevice::SupportsTextureFormat(TextureFormat Format)
{
	return Uploads->SupportsTextureFormat(Format);
}

void VulkanRenderDevice::UpdateTextureRect(TextureInfo& Info, int U, int V, int UL, int VL)
{
	Textures->UpdateTextureRect(&Info, U, V, UL, VL);
}

void VulkanRenderDevice::DrawBatch(VulkanCommandBuffer* cmdbuffer)
{
	size_t icount = SceneIndexPos - Batch.SceneIndexStart;
	if (icount > 0)
	{
        if (ScenePassDeferred && !DrawingShadow && !WaterReflectionActive) StartScenePass();
		if (RecordedScene) cmdbuffer = RecordedScene.get();
		if (viewportdesc.minDepth != Batch.Pipeline->MinDepth || viewportdesc.maxDepth != Batch.Pipeline->MaxDepth)
		{
			viewportdesc.minDepth = Batch.Pipeline->MinDepth;
			viewportdesc.maxDepth = Batch.Pipeline->MaxDepth;
			cmdbuffer->setViewport(0, 1, &viewportdesc);
		}

		auto layout = RenderPasses->Scene.BindlessPipelineLayout.get();
		cmdbuffer->bindPipeline(VK_PIPELINE_BIND_POINT_GRAPHICS, Batch.Pipeline->Pipeline.get());
		cmdbuffer->bindDescriptorSet(VK_PIPELINE_BIND_POINT_GRAPHICS, layout, 0,
			SupportsBindless ? DescriptorSets->GetBindlessSet() : (Batch.TextureSet ? Batch.TextureSet : DescriptorSets->GetBindlessSet()));
		cmdbuffer->bindDescriptorSet(VK_PIPELINE_BIND_POINT_GRAPHICS, layout, 1, WaterReflectionActive?Buffers->ReflectionLightSet.get():Buffers->MeshLightSet.get());
		const vec3 waveCamera=Buffers->ShadowLighting->CameraPosition.xyz();
        pushconstants.padding1=std::bit_cast<uint32_t>(waveCamera.x);
        pushconstants.padding2=std::bit_cast<uint32_t>(waveCamera.y);
        pushconstants.padding3=std::bit_cast<uint32_t>(UsesCrestWater()?1.f:0.f);
        cmdbuffer->pushConstants(layout, VK_SHADER_STAGE_VERTEX_BIT, 0, sizeof(ScenePushConstants), &pushconstants);
		cmdbuffer->setBlendConstants(Batch.BlendConstants);
		cmdbuffer->drawIndexed((uint32_t)icount, 1, (uint32_t)Batch.SceneIndexStart, 0, 0);
		Batch.SceneIndexStart = SceneIndexPos;
		Stats.DrawCalls++;
	}
}

bool VulkanRenderDevice::DrawStaticBspShadowNodes(UModel* model, const uint32_t* nodeIndices, size_t count)
{
	if (!DrawingShadow || !model || !nodeIndices || count == 0 || model->Nodes.empty()) return false;
	static const bool enableStaticBsp = commandline->GetArgInt("", "--render-static-bsp", 1) != 0;
	if (!enableStaticBsp) return false;

	if (StaticBspShadow.model != model || StaticBspShadow.nodeCount != model->Nodes.size())
	{
		if (StaticBspShadow.vertexBuffer)
			Commands->WaitForPending();
		StaticBspShadow.vertexBuffer.reset();
		StaticBspShadow.ranges.clear();
		StaticBspShadow.model = model;
		StaticBspShadow.nodeCount = model->Nodes.size();
		StaticBspShadow.ranges.resize(model->Nodes.size());

		std::vector<SceneVertex> verts;
		verts.reserve(model->Nodes.size() * 4);
		for (size_t ni = 0; ni < model->Nodes.size(); ++ni)
		{
			const BspNode& node = model->Nodes[ni];
			if (node.NumVertices < 3 || node.Surf < 0 || size_t(node.Surf) >= model->Surfaces.size()) continue;
			const BspSurface& surf = model->Surfaces[node.Surf];
			if (surf.PolyFlags & (PF_Invisible | PF_FakeBackdrop | PF_Portal | PF_Translucent | PF_Modulated | PF_Masked)) continue;
			const uint32_t baseVert = uint32_t(verts.size());
			const BspVert* v = &model->Vertices[node.VertPool];
			for (int j = 0; j < node.NumVertices; ++j)
			{
				SceneVertex sv{};
				sv.Position = model->Points[v[j].Vertex];
				sv.Flags = 0;
				sv.TextureBinds = ivec4(0);
				verts.push_back(sv);
			}
			StaticBspShadow.ranges[ni] = { baseVert, uint32_t(node.NumVertices) };
		}
		if (!verts.empty())
		{
			const size_t vbBytes = verts.size() * sizeof(SceneVertex);
			StaticBspShadow.vertexBuffer = BufferBuilder()
				.Usage(VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, VMA_MEMORY_USAGE_CPU_TO_GPU)
				.Size(vbBytes).DebugName("StaticBspShadowVB").Create(Device.get());
			void* vp = StaticBspShadow.vertexBuffer->Map(0, vbBytes);
			std::memcpy(vp, verts.data(), vbBytes);
			StaticBspShadow.vertexBuffer->Unmap();
		}
	}

	if (!StaticBspShadow.vertexBuffer) return false;

	// Count total indices for all visible static BSP shadow nodes, stream only
	// 4-byte indices into the dynamic index buffer, and emit 1 single draw call
	// against the persistent GPU vertex buffer (0 vertex bytes written per frame).
	uint32_t totalIndices = 0;
	for (size_t i = 0; i < count; ++i)
	{
		uint32_t ni = nodeIndices[i];
		if (ni < StaticBspShadow.ranges.size() && StaticBspShadow.ranges[ni].vertexCount >= 3)
			totalIndices += (StaticBspShadow.ranges[ni].vertexCount - 2) * 3;
	}
	if (totalIndices == 0) return true;

	auto* cmd = Commands->GetDrawCommands();
	DrawBatch(cmd);

	auto alloc = ReserveVertices(0, totalIndices);
	if (!alloc.iptr) return false;
	const uint32_t startIndex = uint32_t(SceneIndexPos);
	uint32_t* iptr = alloc.iptr;
	for (size_t i = 0; i < count; ++i)
	{
		uint32_t ni = nodeIndices[i];
		if (ni >= StaticBspShadow.ranges.size()) continue;
		const auto& r = StaticBspShadow.ranges[ni];
		if (r.vertexCount < 3) continue;
		const uint32_t base = r.baseVertex;
		for (uint32_t j = 2; j < r.vertexCount; ++j)
		{
			*(iptr++) = base;
			*(iptr++) = base + j - 1;
			*(iptr++) = base + j;
		}
	}
	SceneIndexPos += totalIndices;
	Batch.SceneIndexStart = SceneIndexPos;

	if (viewportdesc.minDepth != ShadowPipeline.MinDepth || viewportdesc.maxDepth != ShadowPipeline.MaxDepth)
	{
		viewportdesc.minDepth = ShadowPipeline.MinDepth;
		viewportdesc.maxDepth = ShadowPipeline.MaxDepth;
		cmd->setViewport(0, 1, &viewportdesc);
	}
	auto layout = RenderPasses->Scene.BindlessPipelineLayout.get();
	cmd->bindPipeline(VK_PIPELINE_BIND_POINT_GRAPHICS, ShadowPipeline.Pipeline.get());
	cmd->bindDescriptorSet(VK_PIPELINE_BIND_POINT_GRAPHICS, layout, 0, DescriptorSets->GetBindlessSet());
	cmd->bindDescriptorSet(VK_PIPELINE_BIND_POINT_GRAPHICS, layout, 1, Buffers->MeshLightSet.get());
	cmd->pushConstants(layout, VK_SHADER_STAGE_VERTEX_BIT, 0, sizeof(ScenePushConstants), &pushconstants);
	VkBuffer staticVb[] = { StaticBspShadow.vertexBuffer->buffer };
	VkDeviceSize staticOff[] = { 0 };
	cmd->bindVertexBuffers(0, 1, staticVb, staticOff);
	cmd->drawIndexed(totalIndices, 1, startIndex, 0, 0);
	Stats.DrawCalls++;

	VkBuffer dynVb[] = { Buffers->SceneVertexBuffer->buffer };
	cmd->bindVertexBuffers(0, 1, dynVb, staticOff);
	return true;
}

void VulkanRenderDevice::DrawComplexSurface(SceneNode* Frame, SurfaceInfo& Surface, SurfaceFacet& Facet)
{
	if (Facet.VertexCount < 3)
		return;

	uint32_t PolyFlags = ApplyPrecedenceRules(Surface.PolyFlags);
    if (DrawingShadow)
    {
        if (!Surface.Texture || (PolyFlags & (PF_Invisible | PF_FakeBackdrop | PF_Portal | PF_Translucent | PF_Modulated))) return;
        GouraudVertex stackVerts[64];
        std::vector<GouraudVertex> heapVerts;
        GouraudVertex* vertices = stackVerts;
        if (Facet.VertexCount > 64) { heapVerts.resize(Facet.VertexCount); vertices = heapVerts.data(); }
        const bool masked = (PolyFlags & PF_Masked) != 0;
        for (int i=0; i<Facet.VertexCount; ++i)
        {
            vertices[i].Point = Facet.Vertices[i];
            vertices[i].Opacity = 1.0f;
            vertices[i].CameraFade = false;
            if (masked)
            {
                vec3 delta = Facet.Vertices[i] - Facet.MapCoords.Origin;
                vertices[i].UV = vec2(dot(Facet.MapCoords.XAxis,delta)-Surface.Texture->Pan.x, dot(Facet.MapCoords.YAxis,delta)-Surface.Texture->Pan.y);
            }
        }
        DrawShadowPolygon(*Surface.Texture, vertices, Facet.VertexCount, PolyFlags);
        return;
    }

	if (WaterReflectionActive && Facet.Water) return;
    bool water=Facet.Water && (WorldFeatures&2048) && Buffers->ShadowLighting->WaterParameters.z>0.5f &&
        Facet.VertexCount>0 && (UsesModernWater() || std::abs(Facet.Vertices[0].z-Buffers->ShadowLighting->WaterParameters.y)<1.0f);
    bool opaqueWater=water && !(Surface.PolyFlags&(PF_Translucent|PF_Modulated));
    if(water && UsesCrestWater())PolyFlags=(PolyFlags&~(PF_Translucent|PF_Modulated|PF_Masked|PF_Highlighted))|PF_Occlude;
    else if(water && !opaqueWater) PolyFlags=(PolyFlags & ~(PF_Translucent|PF_Modulated|PF_Masked|PF_Occlude))|PF_Highlighted;
    CachedTexture* tex = Textures->GetTexture(Surface.Texture, !!(PolyFlags & PF_Masked));
	CachedTexture* lightmap = Textures->GetTexture(Surface.LightMap, false);
	CachedTexture* macrotex = Textures->GetTexture(Surface.MacroTexture, false);
	CachedTexture* detailtex = Textures->GetTexture(Surface.DetailTexture, false);
	CachedTexture* fogmap = (Surface.FogMap && Surface.FogMap->NumMips > 0 && !Surface.FogMap->Mips[0].Data.empty()) ? Textures->GetTexture(Surface.FogMap, false) : nullptr;

	if (Surface.DetailTexture && Surface.FogMap) detailtex = nullptr;

	float UDot = dot(Facet.MapCoords.XAxis, Facet.MapCoords.Origin);
	float VDot = dot(Facet.MapCoords.YAxis, Facet.MapCoords.Origin);

	float UPan = tex ? UDot + Surface.Texture->Pan.x : 0.0f;
	float VPan = tex ? VDot + Surface.Texture->Pan.y : 0.0f;
	float UMult = tex ? GetUMult(*Surface.Texture) : 0.0f;
	float VMult = tex ? GetVMult(*Surface.Texture) : 0.0f;
	float LMUPan = lightmap ? UDot + Surface.LightMap->Pan.x - 0.5f * Surface.LightMap->UScale : 0.0f;
	float LMVPan = lightmap ? VDot + Surface.LightMap->Pan.y - 0.5f * Surface.LightMap->VScale : 0.0f;
	float LMUMult = lightmap ? GetUMult(*Surface.LightMap) : 0.0f;
	float LMVMult = lightmap ? GetVMult(*Surface.LightMap) : 0.0f;
	float MacroUPan = macrotex ? UDot + Surface.MacroTexture->Pan.x : 0.0f;
	float MacroVPan = macrotex ? VDot + Surface.MacroTexture->Pan.y : 0.0f;
	float MacroUMult = macrotex ? GetUMult(*Surface.MacroTexture) : 0.0f;
	float MacroVMult = macrotex ? GetVMult(*Surface.MacroTexture) : 0.0f;
	float DetailUPan = UPan;
	float DetailVPan = VPan;
	float DetailUMult = detailtex ? GetUMult(*Surface.DetailTexture) : 0.0f;
	float DetailVMult = detailtex ? GetVMult(*Surface.DetailTexture) : 0.0f;

	if (Facet.SkyboxSurface)
	{
		detailtex = nullptr;
		macrotex = nullptr;
	}
	uint32_t flags = water?(524288u|(opaqueWater?131072u:0u)):0u;
	if (lightmap) flags |= 1;
	if (macrotex) flags |= 2;
	if (detailtex && !fogmap) flags |= 4;
	if (fogmap) flags |= 8;

	if (LightMode == 1) flags |= 64;
	if (Facet.SkyboxSurface) flags |= 2097152u;
    CachedTexture* relief = nullptr;
    if (!Facet.SkyboxSurface && (WorldFeatures & 6) && !macrotex && (PolyFlags & (PF_Unlit | PF_Translucent | PF_Modulated | PF_Masked | PF_FakeBackdrop | PF_AutoUPan | PF_AutoVPan | PF_SmallWavy | PF_BigWavy)) == 0)
        relief = Textures->GetRelief(Surface.Texture);
    if (relief) {
        flags |= 512;
        if(WorldFeatures & 2) flags |= 1024;
        if(WorldFeatures & 4) flags |= 2048;
        // Legacy enabled flags retain the old Medium strength.
        int detail=(WorldFeatures>>4)&3, depth=(WorldFeatures>>6)&3;
        flags |= (detail ? detail : 2)<<12;
        flags |= (depth ? depth : 2)<<14;
    }

	if (fogmap) // if Surface.FogMap exists, use instead of detail texture
	{
		detailtex = fogmap;
		DetailUPan = UDot + Surface.FogMap->Pan.x - 0.5f * Surface.FogMap->UScale;
		DetailVPan = VDot + Surface.FogMap->Pan.y - 0.5f * Surface.FogMap->VScale;
		DetailUMult = GetUMult(*Surface.FogMap);
		DetailVMult = GetVMult(*Surface.FogMap);
	}

	SetPipeline(RenderPasses->GetPipeline(PolyFlags, water));

    SurfaceLight* surfaceLight = (!Facet.SkyboxSurface && lightmap && (WorldFeatures & 256)) ? Surface.LightMap->PixelLighting : nullptr;
    if (surfaceLight && !surfaceLight->Count && !(WorldFeatures&512)) surfaceLight = nullptr;
    if (surfaceLight && Buffers->MeshLightCount == BufferManager::MaxMeshLights) FlushDrawBatchAndWait();
	int skyClampMode = 0;
	float skyShiftS = 0.0f, skyShiftT = 0.0f;
	float skyMinS = 0.0f, skyMaxS = 1.0f, skyMinT = 0.0f, skyMaxT = 1.0f;
	if (Facet.SkyboxSurface && !(PolyFlags & PF_AutoVPan) && Surface.Texture && Facet.VertexCount >= 3)
	{
		float loS = 1e30f, hiS = -1e30f, loT = 1e30f, hiT = -1e30f;
		for (uint32_t i = 0; i < Facet.VertexCount; ++i)
		{
			float s = (dot(Facet.MapCoords.XAxis, Facet.Vertices[i]) - UPan) * UMult;
			float t = (dot(Facet.MapCoords.YAxis, Facet.Vertices[i]) - VPan) * VMult;
			loS = std::min(loS, s); hiS = std::max(hiS, s);
			loT = std::min(loT, t); hiT = std::max(hiT, t);
		}
		if ((hiT - loT) <= 1.12f)
		{
			skyShiftT = std::floor(loT + 0.08f);
			float nLoT = loT - skyShiftT, nHiT = hiT - skyShiftT;
			if (nLoT >= -0.08f && nHiT <= 1.08f)
			{
				float epsV = 2.0f / float(std::max(1, Surface.Texture->VSize));
				skyMinT = std::max(0.0f, nLoT) + epsV;
				skyMaxT = std::min(1.0f, nHiT) - epsV;
				if (skyMinT >= skyMaxT) { skyMinT = std::clamp(nLoT, 0.0f, 1.0f); skyMaxT = std::clamp(nHiT, 0.0f, 1.0f); }
				skyClampMode = 2;
				if (!(PolyFlags & PF_AutoUPan) && (hiS - loS) <= 1.12f)
				{
					skyShiftS = std::floor(loS + 0.08f);
					float nLoS = loS - skyShiftS, nHiS = hiS - skyShiftS;
					if (nLoS >= -0.08f && nHiS <= 1.08f)
					{
						float epsU = 2.0f / float(std::max(1, Surface.Texture->USize));
						skyMinS = std::max(0.0f, nLoS) + epsU;
						skyMaxS = std::min(1.0f, nHiS) - epsU;
						if (skyMinS >= skyMaxS) { skyMinS = std::clamp(nLoS, 0.0f, 1.0f); skyMaxS = std::clamp(nHiS, 0.0f, 1.0f); }
						skyClampMode = 1;
					}
				}
			}
		}
	}
	float lmMinS = 0.0f, lmMaxS = 1.0f, lmMinT = 0.0f, lmMaxT = 1.0f;
	bool insetSkyLM = false;
	if (Facet.SkyboxSurface && lightmap && Surface.LightMap && Facet.VertexCount >= 3)
	{
		float loS = 1e30f, hiS = -1e30f, loT = 1e30f, hiT = -1e30f;
		for (uint32_t i = 0; i < Facet.VertexCount; ++i)
		{
			float s = (dot(Facet.MapCoords.XAxis, Facet.Vertices[i]) - LMUPan) * LMUMult;
			float t = (dot(Facet.MapCoords.YAxis, Facet.Vertices[i]) - LMVPan) * LMVMult;
			loS = std::min(loS, s); hiS = std::max(hiS, s);
			loT = std::min(loT, t); hiT = std::max(hiT, t);
		}
		float epsS = 1.5f / float(std::max(1, Surface.LightMap->USize));
		float epsT = 1.5f / float(std::max(1, Surface.LightMap->VSize));
		if (hiS - loS > epsS * 2.5f && hiT - loT > epsT * 2.5f)
		{
			insetSkyLM = true;
			lmMinS = loS + epsS; lmMaxS = hiS - epsS;
			lmMinT = loT + epsT; lmMaxT = hiT - epsT;
		}
	}
	CachedTexture* shadowTex[2] = { nullptr, nullptr };
    int shadowIndexes[2] = {0, 0};
    if (surfaceLight)
    {
        for (int i = 0; i < (surfaceLight->Count + 3) / 4; i++)
        {
            TextureInfo shadow = *Surface.LightMap;
            shadow.CacheID = (shadow.CacheID & ~uint64_t(255)) | (6 + i);
            shadow.PixelLighting = nullptr;
            shadow.Mips = &surfaceLight->Shadows[i];
            shadow.bRealtimeChanged = surfaceLight->ShadowChanged[i];
            shadowTex[i] = Textures->GetTexture(&shadow, false);
            if (SupportsBindless)
                shadowIndexes[i] = DescriptorSets->GetTextureArrayIndex(0, shadowTex[i], true);
            surfaceLight->ShadowChanged[i] = false;
        }
    }
	ivec4 textureBinds = GetTextureIndexes(PolyFlags, tex, lightmap, relief ? relief : macrotex, detailtex, skyClampMode, shadowTex[0], shadowTex[1], fogmap != nullptr);
	if (SupportsBindless && fogmap) textureBinds.z = DescriptorSets->GetTextureArrayIndex(0, detailtex, true);
    int materialMap=0;
    if(SupportsBindless && surfaceLight && surfaceLight->Count && (WorldFeatures&1024)) materialMap=DescriptorSets->GetTextureArrayIndex(0,Textures->GetMaterialMap(Surface.Texture));
    int responseMap=materialMap?DescriptorSets->GetTextureArrayIndex(0,Textures->GetMaterialResponseMap(Surface.Texture)):0;
	vec4 color(1.0f);
    if (relief)
    {
        vec3 light=Facet.ReliefLightDirection;
        float len=length(light);
        light = len > 0.001f ? light / len : vec3(0.0f);
        vec3 normal = normalize(cross(Facet.MapCoords.XAxis, Facet.MapCoords.YAxis));
        vec3 tangent = normalize(cross(Facet.MapCoords.YAxis, normal));
        vec3 bitangent = normalize(cross(normal, Facet.MapCoords.XAxis));
        mat4 toView = Frame->WorldToView * Frame->ObjectToWorld;
        vec4 viewNormal = toView * vec4(normal, 0.0f);
        vec4 viewPoint = toView * vec4(Facet.Vertices[0], 1.0f);
        if (dot(vec3(viewNormal.x,viewNormal.y,viewNormal.z), vec3(viewPoint.x,viewPoint.y,viewPoint.z)) > 0.0f) normal = -normal;
        color=vec4(dot(light,tangent),dot(light,bitangent),dot(light,normal),1.0f);
    }

    if(water && Crest && Crest->Frames==120 && commandline->HasArg("","--trace-rune-water")) {
        std::string line="RUNE_CREST_SURFACE texture="+(Surface.Texture && Surface.Texture->Texture?Surface.Texture->Texture->Name.ToString():std::string("none"));
        for(int i=0;i<Facet.VertexCount;++i)line+=" p="+std::to_string(Facet.Vertices[i].x)+","+std::to_string(Facet.Vertices[i].y)+","+std::to_string(Facet.Vertices[i].z)+","+std::to_string(Facet.WaterDepth?Facet.WaterDepth[i]:-1.f);
        LogMessage(line);
    }
        const bool crestSurface=water && UsesCrestWater();
        const vec3 crestViewCamera=CurrentLightingCamera;
        float crestMainView=0;
        if(crestSurface) {
            // The shadow UBO is GPU-mapped memory: read it once per surface,
            // never inside the streamed vertex loop.
            vec3 delta=crestViewCamera-Buffers->ShadowLighting->CameraPosition.xyz();
            crestMainView=dot(delta,delta)<.01f?1.f:0.f;
        }
    const bool displaceCrest = crestSurface && crestMainView > .5f && !StableCrestSurface &&
        crestViewCamera.z > Facet.Vertices[0].z - 24.f;
    if(crestSurface && Crest->Frames==120 && commandline->HasArg("","--trace-rune-water"))
        LogMessage("RUNE_CREST_CARRIER main="+std::to_string(crestMainView)+" plane="+std::to_string(Facet.Vertices[0].z)+" camera_z="+std::to_string(crestViewCamera.z)+" displacement="+std::to_string(displaceCrest));
    // Rotate the miniature skybox ray into the main world's frame. Shading
    // projects that ray onto the real water height; horizon geometry stays flat.
    const mat3 skyWaterToMain=crestSurface && crestMainView<.5f ? WaterViewToWorld*mat3(Frame->WorldToView) : mat3(mat4::identity());
    const vec3 mainWaterCamera=crestSurface?Buffers->ShadowLighting->CameraPosition.xyz():vec3(0);
    const CrestWater::Mesh* crestMesh = displaceCrest ? &Crest->Tessellate(Facet, CurrentLightingCamera) : nullptr;
    auto pts=crestMesh?crestMesh->Points.data():Facet.Vertices;
    uint32_t vcount=crestMesh?uint32_t(crestMesh->Points.size()):Facet.VertexCount;
    if(vcount<3)return;
    uint32_t icount=crestMesh?vcount:(vcount-2)*3;
	auto alloc = ReserveVertices(vcount, icount);
	if (alloc.vptr)
	{
        const bool canCacheStaticSurf = surfaceLight && Surface.LightMap && !Surface.LightMap->bRealtimeChanged && !water && !crestSurface && !Facet.SkyboxSurface &&
            !(PolyFlags & (PF_AutoUPan | PF_AutoVPan | PF_SmallWavy | PF_BigWavy)) && Facet.VertexCount >= 3 && Facet.VertexCount <= 64;
        StaticBspSurfaceEntry* cachedSurf = nullptr;
        bool cacheHit = false;
        if (canCacheStaticSurf)
        {
            uint64_t ghash = 14695981039346656037ull;
            auto mix32 = [&](uint32_t v) { ghash ^= v; ghash *= 1099511628211ull; };
            for (uint32_t i = 0; i < Facet.VertexCount; ++i)
            {
                mix32(std::bit_cast<uint32_t>(Facet.Vertices[i].x));
                mix32(std::bit_cast<uint32_t>(Facet.Vertices[i].y));
                mix32(std::bit_cast<uint32_t>(Facet.Vertices[i].z));
            }
            mix32(std::bit_cast<uint32_t>(UPan));
            mix32(std::bit_cast<uint32_t>(VPan));
            mix32(std::bit_cast<uint32_t>(LMUPan));
            mix32(std::bit_cast<uint32_t>(LMVPan));
            mix32(std::bit_cast<uint32_t>(MacroUPan));
            mix32(std::bit_cast<uint32_t>(DetailUPan));
            uint64_t key = Surface.LightMap->CacheID ^ (uint64_t(Facet.VertexCount) << 48) ^ (ghash << 13);
            auto it = StaticBspSurfaceCache.find(key);
            if (it != StaticBspSurfaceCache.end() && it->second.vertexCount == Facet.VertexCount && it->second.geomHash == ghash)
            {
                cachedSurf = &it->second;
                cacheHit = true;
            }
            else if (StaticBspSurfaceCache.size() < 32768)
            {
                auto& entry = StaticBspSurfaceCache[key];
                entry.vertexCount = Facet.VertexCount;
                entry.geomHash = ghash;
                cachedSurf = &entry;
            }
        }
        if (surfaceLight)
        {
            MeshLightPacket packet{};
            packet.Material = GetMaterialResponse(Surface.Texture);
            packet.Material.w=(WorldFeatures&65536)?1.0f:0.0f;
        if(packet.Material.w>0)packet.Material.y=std::sqrt(std::sqrt(2.0f/(packet.Material.y+2.0f)));
            packet.MaterialMaps=ivec4(materialMap,materialMap?1:0,responseMap,responseMap?1:0);
            packet.ViewCamera=vec4(CurrentLightingCamera,1);
            packet.AmbientScale = vec4(0, 0, 0, surfaceLight->Time);
            packet.Meta = ivec4(surfaceLight->Count, shadowIndexes[0], shadowIndexes[1], 0);
            packet.SurfaceOrigin = vec4(surfaceLight->Origin, surfaceLight->Normal.x);
            packet.SurfaceU = vec4(surfaceLight->U, surfaceLight->Normal.y);
            packet.SurfaceV = vec4(surfaceLight->V, surfaceLight->Normal.z);
            // BSP geometry has a constant texture basis. Deriving it once also
            // keeps normal-map orientation independent of parallax UV offsets.
            vec3 normal=surfaceLight->Normal;
            if (cacheHit)
            {
                if (cachedSurf->hasTangent)
                {
                    packet.SurfaceTangent = vec4(cachedSurf->tangent, 0);
                    packet.SurfaceBitangent = vec4(cachedSurf->bitangent, 1);
                }
            }
            else
            {
                bool hasT = false;
                vec3 tVec(0.0f), bVec(0.0f);
                if(std::abs(UMult)>1e-12f && std::abs(VMult)>1e-12f) {
                    vec3 tangent=surfaceLight->U*(LMUMult/UMult);
                    vec3 rawB=surfaceLight->V*(LMVMult/VMult);
                    tangent-=normal*dot(normal,tangent);
                    float len2=dot(tangent,tangent);
                    if(std::isfinite(len2) && len2>1e-12f) {
                        tangent/=std::sqrt(len2);
                        vec3 bitangent=cross(normal,tangent);
                        if(dot(bitangent,rawB)<0)bitangent=-bitangent;
                        tVec=tangent; bVec=bitangent; hasT=true;
                        packet.SurfaceTangent=vec4(tangent,0);
                        packet.SurfaceBitangent=vec4(bitangent,1);
                    }
                }
                if (cachedSurf) { cachedSurf->tangent = tVec; cachedSurf->bitangent = bVec; cachedSurf->hasTangent = hasT; }
            }
            int contactMask=0;
            // Bound the shader's reconstructed receiver positions once in a stack buffer.
            vec3 stackWorldPts[64];
            std::vector<vec3> heapWorldPts;
            vec3* worldPts = nullptr;
            vec3 boundsMin(1e30f), boundsMax(-1e30f);
            if (cacheHit)
            {
                worldPts = cachedSurf->worldPts.data();
                boundsMin = cachedSurf->boundsMin;
                boundsMax = cachedSurf->boundsMax;
            }
            else
            {
                worldPts = Facet.VertexCount <= 64 ? stackWorldPts : (heapWorldPts.resize(Facet.VertexCount), heapWorldPts.data());
                for(int v=0;v<Facet.VertexCount;++v) {
                    float u=(dot(Facet.MapCoords.XAxis,Facet.Vertices[v])-LMUPan)*LMUMult;
                    float vv=(dot(Facet.MapCoords.YAxis,Facet.Vertices[v])-LMVPan)*LMVMult;
                    vec3 point=surfaceLight->Origin+surfaceLight->U*u+surfaceLight->V*vv;
                    worldPts[v]=point;
                    boundsMin.x=std::min(boundsMin.x,point.x); boundsMax.x=std::max(boundsMax.x,point.x);
                    boundsMin.y=std::min(boundsMin.y,point.y); boundsMax.y=std::max(boundsMax.y,point.y);
                    boundsMin.z=std::min(boundsMin.z,point.z); boundsMax.z=std::max(boundsMax.z,point.z);
                }
                if (cachedSurf)
                {
                    cachedSurf->boundsMin = boundsMin;
                    cachedSurf->boundsMax = boundsMax;
                    cachedSurf->worldPts.assign(worldPts, worldPts + Facet.VertexCount);
                    cachedSurf->texCoord.resize(Facet.VertexCount);
                    cachedSurf->texCoord2.resize(Facet.VertexCount);
                    cachedSurf->texCoord3.resize(Facet.VertexCount);
                    cachedSurf->texCoord4.resize(Facet.VertexCount);
                    for (uint32_t i = 0; i < Facet.VertexCount; ++i)
                    {
                        float u = dot(Facet.MapCoords.XAxis, Facet.Vertices[i]);
                        float v = dot(Facet.MapCoords.YAxis, Facet.Vertices[i]);
                        cachedSurf->texCoord[i] = vec2((u - UPan) * UMult, (v - VPan) * VMult);
                        cachedSurf->texCoord2[i] = vec2((u - LMUPan) * LMUMult, (v - LMVPan) * LMVMult);
                        cachedSurf->texCoord3[i] = vec2((u - MacroUPan) * MacroUMult, (v - MacroVPan) * MacroVMult);
                        cachedSurf->texCoord4[i] = vec2((u - DetailUPan) * DetailUMult, (v - DetailVPan) * DetailVMult);
                    }
                }
            }
            for(int c=0;c<8;++c) {
                const auto& plane=CpuShadowLighting.ContactPlanes[c];
                const auto& center=CpuShadowLighting.ContactCenters[c];
                if(plane.w<=0 || std::abs(dot(normal,plane.xyz()))<0.849f)continue;
                vec3 centerPosition=center.xyz();
                vec3 separation(0);
                for(int axis=0;axis<3;++axis)
                    separation[axis]=std::max(std::max(boundsMin[axis]-centerPosition[axis],centerPosition[axis]-boundsMax[axis]),0.0f);
                if(center.w>0 && dot(separation,separation)>1.0f/center.w+4.1f)continue;
                float low=1e30f,high=-1e30f;
                for(int v=0;v<Facet.VertexCount;++v) {
                    float height=dot(worldPts[v]-centerPosition,plane.xyz());
                    low=std::min(low,height);high=std::max(high,height);
                }
                if(low>=2.01f || high<=-2.01f)continue;
                contactMask|=1<<c;
            }
            packet.SurfaceTangent.w=float(contactMask);
            if((WorldFeatures&(512|131072))==(512|131072) && engine && engine->Level) {
                const uint64_t envKey = Surface.LightMap ? Surface.LightMap->CacheID : 0;
                if (envKey && !Surface.LightMap->bRealtimeChanged) {
                    auto it = StaticSurfaceEnvCache.find(envKey);
                    if (it != StaticSurfaceEnvCache.end()) {
                        std::copy(it->second.begin(), it->second.end(), packet.Environment);
                    } else {
                        vec3 center=(boundsMin+boundsMax)*.5f+normal*4.0f;
                        auto environment=engine->Level->Light.SampleEnvironment(center);
                        std::copy(environment.Lobes.begin(),environment.Lobes.end(),packet.Environment);
                        if (StaticSurfaceEnvCache.size() < 16384)
                            StaticSurfaceEnvCache.emplace(envKey, environment.Lobes);
                    }
                } else {
                    vec3 center=(boundsMin+boundsMax)*.5f+normal*4.0f;
                    auto environment=engine->Level->Light.SampleEnvironment(center);
                    std::copy(environment.Lobes.begin(),environment.Lobes.end(),packet.Environment);
                }
            }
            uint32_t matchedShadowSlots = 0;
            for (int i = 0; i < surfaceLight->Count; i++)
            {
                const auto& light = surfaceLight->Lights[i];
                packet.Lights[i].PositionRadius = vec4(light.Position, light.InvRadiusSquared);
                packet.Lights[i].Color = vec4(light.Color, light.WaveSpeed);
                for(int slot=0;slot<RuneShadows::Capacity;++slot) {
                    const auto& shadow=CpuShadowLighting.Shadows[slot];
                    vec3 delta=light.Position-shadow.LightPosition.xyz();
                    if(shadow.LightPosition.w>0 && dot(delta,delta)<0.25f &&
                        (!CullShadowReceivers || ShadowReceiverMayIntersect(shadow.WorldToShadow,boundsMin,boundsMax)))
                        { packet.Meta.w|=std::bit_cast<int32_t>(RuneShadows::Slots::Encode(i,slot)); matchedShadowSlots|=(1u<<slot); break; }
                }
            }
            if (!surfaceLight->OverflowLights.empty())
            {
                int overflowMask = 0;
                int overflowCount = 0;
                for (int slot = 0; slot < RuneShadows::Capacity && overflowCount < 2; ++slot)
                {
                    if (matchedShadowSlots & (1u << slot)) continue;
                    const auto& shadow = CpuShadowLighting.Shadows[slot];
                    if (shadow.LightPosition.w <= 0) continue;
                    if (CullShadowReceivers && !ShadowReceiverMayIntersect(shadow.WorldToShadow, boundsMin, boundsMax)) continue;
                    const vec3 spos = shadow.LightPosition.xyz();
                    for (const vec3& opos : surfaceLight->OverflowLights)
                    {
                        vec3 delta = opos - spos;
                        if (dot(delta, delta) < 0.25f)
                        {
                            overflowMask |= (1 << slot);
                            ++overflowCount;
                            break;
                        }
                    }
                }
                packet.AmbientScale.x = float(overflowMask);
            }
            for (int f = 0; f < ActiveFlashLightCount && packet.Meta.x < 8; ++f)
            {
                const auto& fl = ActiveFlashLights[f];
                vec3 sep(0.0f);
                for (int axis = 0; axis < 3; ++axis)
                    sep[axis] = std::max(std::max(boundsMin[axis] - fl.pos[axis], fl.pos[axis] - boundsMax[axis]), 0.0f);
                if (dot(sep, sep) * fl.invRadiusSq < 1.0f)
                {
                    int li = packet.Meta.x++;
                    packet.Lights[li].PositionRadius = vec4(fl.pos, fl.invRadiusSq);
                    packet.Lights[li].Color = vec4(fl.color, 0.0f);
                }
            }
            int index = Buffers->MeshLightCount++;
            Buffers->MeshLights[index] = packet;
            // Four texture lanes are already used by world materials. Upper
            // flag bits carry the bounded 12-bit packet index instead.
            flags |= 262144u | (uint32_t(index) << 20);
        }
		SceneVertex* vptr = alloc.vptr;
		uint32_t* iptr = alloc.iptr;
		uint32_t vpos = alloc.vpos;


		if (cacheHit)
		{
			for (uint32_t i = 0; i < vcount; i++)
			{
				vptr->Flags = flags;
				vptr->Position = pts[i];
				vptr->TexCoord = cachedSurf->texCoord[i];
				vptr->TexCoord2 = cachedSurf->texCoord2[i];
				vptr->TexCoord3 = cachedSurf->texCoord3[i];
				vptr->TexCoord4 = cachedSurf->texCoord4[i];
				vptr->Color = color;
				vptr->TextureBinds = textureBinds;
				vptr->Normal = vec3(0.0f);
				vptr++;
			}
		}
		else for (uint32_t i = 0; i < vcount; i++)
		{
			vec3 point = pts[i];
			float u = dot(Facet.MapCoords.XAxis, point);
			float v = dot(Facet.MapCoords.YAxis, point);

			vptr->Flags = flags;
			vptr->Position.x = point.x;
			vptr->Position.y = point.y;
			vptr->Position.z = point.z;
			float ts = (u - UPan) * UMult;
			float tt = (v - VPan) * VMult;
			if (skyClampMode == 1)
			{
				ts = std::clamp(ts - skyShiftS, skyMinS, skyMaxS);
				tt = std::clamp(tt - skyShiftT, skyMinT, skyMaxT);
			}
			else if (skyClampMode == 2)
			{
				tt = std::clamp(tt - skyShiftT, skyMinT, skyMaxT);
			}
			vptr->TexCoord.s = ts;
			vptr->TexCoord.t = tt;
			float lms = (u - LMUPan) * LMUMult;
			float lmt = (v - LMVPan) * LMVMult;
			if (insetSkyLM)
			{
				lms = std::clamp(lms, lmMinS, lmMaxS);
				lmt = std::clamp(lmt, lmMinT, lmMaxT);
			}
			vptr->TexCoord2.s = lms;
			vptr->TexCoord2.t = lmt;
			vptr->TexCoord3.s = (u - MacroUPan) * MacroUMult;
			vptr->TexCoord3.t = (v - MacroVPan) * MacroVMult;
			vptr->TexCoord4.s = (u - DetailUPan) * DetailUMult;
			vptr->TexCoord4.t = (v - DetailVPan) * DetailVMult;
            if(crestSurface) {
                vptr->Normal=crestMainView>.5f?crestViewCamera:skyWaterToMain*(point-crestViewCamera);
                vptr->TexCoord3.x=crestMainView;
                vptr->TexCoord3.y = crestMainView > .5f ? float(displaceCrest) : mainWaterCamera.z;
            }
			vptr->Color = color;
            if(water && UsesModernWater()) vptr->Color.w=crestMesh ? crestMesh->Depth[i] : Facet.WaterDepth ? Facet.WaterDepth[i] : 512.0f;
			vptr->TextureBinds = textureBinds;
			vptr++;
		}

        if(crestMesh) { for(uint32_t i=0;i<vcount;++i)*(iptr++)=vpos+i; }
        else for (uint32_t i = vpos + 2; i < vpos + vcount; i++)
		{
			*(iptr++) = vpos;
			*(iptr++) = i - 1;
			*(iptr++) = i;
		}

		UseVertices(vcount, icount);
	}

	Stats.ComplexSurfaces++;
}

void VulkanRenderDevice::DrawGouraudTriangles(SceneNode* Frame, TextureInfo& Info, const GouraudVertex* Pts, int NumVerts, uint32_t PolyFlags)
{
	if (NumVerts < 3) return;
	if (DrawingShadow)
	{
		if (PolyFlags & (PF_Invisible | PF_Translucent | PF_Modulated | PF_FakeBackdrop)) return;
		if (Pts[0].Opacity < 1.0f && !Pts[0].CameraFade) return;
		SetPipeline(&ShadowPipeline);
		const bool masked = (PolyFlags & PF_Masked) != 0;
		ivec4 binds(0);
		float um = 0.0f, vm = 0.0f;
		if (masked)
		{
			auto* texture = Textures->GetTexture(&Info, true);
			binds = GetTextureIndexes(PolyFlags, texture);
			um = GetUMult(Info);
			vm = GetVMult(Info);
		}
		auto alloc = ReserveVertices(NumVerts, NumVerts);
		if (!alloc.vptr) return;
		SceneVertex* vptr = alloc.vptr;
		uint32_t* iptr = alloc.iptr;
		uint32_t vpos = alloc.vpos;
		const int vflags = masked ? 1 : 0;
		for (int i = 0; i < NumVerts; ++i)
		{
			auto& v = vptr[i];
			v = {};
			v.Position = Pts[i].Point;
			if (masked) v.TexCoord = vec2(Pts[i].UV.x * um, Pts[i].UV.y * vm);
			v.Flags = vflags;
			v.TextureBinds = binds;
			iptr[i] = vpos + i;
		}
		UseVertices(NumVerts, NumVerts);
		return;
	}

	PolyFlags = ApplyPrecedenceRules(PolyFlags);
	bool alphaFade = Pts[0].Opacity < 1.0f;
	bool cameraFade = alphaFade && Pts[0].CameraFade;
	if (cameraFade)
		PolyFlags = (PolyFlags & ~(PF_Highlighted | PF_Translucent | PF_Modulated)) | PF_Occlude;
	else if (alphaFade)
		PolyFlags = (PolyFlags & ~(PF_Occlude | PF_Translucent | PF_Modulated)) | PF_Highlighted;

	SetPipeline(RenderPasses->GetPipeline(PolyFlags, false, cameraFade));
	CachedTexture* tex = Textures->GetTexture(&Info, !!(PolyFlags & PF_Masked));
	ivec4 textureBinds = GetTextureIndexes(PolyFlags, tex);

	float UMult = GetUMult(Info);
	float VMult = GetVMult(Info);
	int flags = (PolyFlags & (PF_RenderFog | PF_Translucent | PF_Modulated)) == PF_RenderFog ? 16 : 0;
	if (cameraFade) flags |= 256;
	else if (alphaFade) flags |= 128;
	if ((PolyFlags & (PF_Translucent | PF_Modulated)) == 0 && LightMode == 2) flags |= 32;

	bool pixelLight = (WorldFeatures & 256) && Pts[0].Lighting && !(PolyFlags & (PF_Unlit | PF_Modulated));
	static const bool allowSoftParticles = commandline->GetArgInt("", "--render-soft-particles", 1) != 0;
	if (allowSoftParticles && Crest && !DrawingShadow && !IsOrtho && !pixelLight && (PolyFlags & PF_Translucent) != 0 && (WorldFeatures & 512) != 0)
		flags |= 1048576;
	if (pixelLight && Buffers->MeshLightCount == BufferManager::MaxMeshLights) FlushDrawBatchAndWait();
	int materialMap = 0;
	if (pixelLight && (WorldFeatures & 1024)) materialMap = DescriptorSets->GetTextureArrayIndex(0, Textures->GetMaterialMap(&Info));
	int responseMap = materialMap ? DescriptorSets->GetTextureArrayIndex(0, Textures->GetMaterialResponseMap(&Info)) : 0;

	auto alloc = ReserveVertices(NumVerts, NumVerts);
	if (!alloc.vptr) return;

	if (pixelLight)
	{
		const auto& src = *Pts[0].Lighting;
		MeshLightPacket packet{};
		packet.Material = GetMaterialResponse(&Info);
		packet.Material.w = (WorldFeatures & 65536) ? 1.0f : 0.0f;
		if (packet.Material.w > 0) packet.Material.y = std::sqrt(std::sqrt(2.0f / (packet.Material.y + 2.0f)));
		if ((WorldFeatures & (512 | 131072)) == (512 | 131072))
			std::copy(src.Environment.Lobes.begin(), src.Environment.Lobes.end(), packet.Environment);
		packet.MaterialMaps = ivec4(materialMap, materialMap ? 1 : 0, responseMap, responseMap ? 1 : 0);
		packet.ViewCamera = vec4(CurrentLightingCamera, 1);
		packet.AmbientScale = vec4(src.AmbientColor, src.ScaleGlow);
		packet.Meta = ivec4(std::clamp(src.NumLights, 0, 8), 0, 0, 0);
		for (int i = 0; i < packet.Meta.x; i++)
		{
			packet.Lights[i].PositionRadius = vec4(src.Lights[i].Location, src.Lights[i].InvRadiusSquared);
			packet.Lights[i].Color = vec4(src.Lights[i].Color, 0.0f);
			for (int slot = 0; slot < RuneShadows::Capacity; ++slot)
			{
				const auto& shadow = CpuShadowLighting.Shadows[slot];
				vec3 delta = src.Lights[i].Location - shadow.LightPosition.xyz();
				if (shadow.LightPosition.w > 0 && dot(delta, delta) < 0.25f) { packet.Meta.w |= std::bit_cast<int32_t>(RuneShadows::Slots::Encode(i, slot)); break; }
			}
		}
		for (int f = 0; f < ActiveFlashLightCount && packet.Meta.x < 8; ++f)
		{
			int li = packet.Meta.x++;
			packet.Lights[li].PositionRadius = vec4(ActiveFlashLights[f].pos, ActiveFlashLights[f].invRadiusSq);
			packet.Lights[li].Color = vec4(ActiveFlashLights[f].color, 0.0f);
		}
		int index = Buffers->MeshLightCount - 1;
		if (index < 0 || index != LastMeshLightIndex || std::memcmp(&packet, &LastMeshLightPacket, sizeof(packet)) != 0)
		{
			index = Buffers->MeshLightCount++;
			Buffers->MeshLights[index] = packet;
			LastMeshLightPacket = packet;
			LastMeshLightIndex = index;
		}
		textureBinds.y = index;
		flags |= 65536;
		if (PolyFlags & PF_TwoSided) flags |= 131072;
	}

	SceneVertex* vptr = alloc.vptr;
	uint32_t* iptr = alloc.iptr;
	uint32_t vpos = alloc.vpos;
	if (PolyFlags & PF_Modulated)
	{
		for (int i = 0; i < NumVerts; i++)
		{
			const GouraudVertex* P = &Pts[i];
			SceneVertex* vertex = &vptr[i];
			vertex->Flags = flags;
			vertex->Position = P->Point;
			vertex->TexCoord = vec2(P->UV.x * UMult, P->UV.y * VMult);
			vertex->TexCoord2 = vec2(P->Fog.x, P->Fog.y);
			vertex->TexCoord3 = vec2(P->Fog.z, P->Fog.w);
			vertex->TexCoord4 = vec2(P->Opacity, 0.0f);
			vertex->Color = vec4(1.0f, 1.0f, 1.0f, 1.0f);
			vertex->TextureBinds = textureBinds;
			vertex->Normal = P->Normal;
			iptr[i] = vpos + i;
		}
	}
	else
	{
		for (int i = 0; i < NumVerts; i++)
		{
			const GouraudVertex* P = &Pts[i];
			SceneVertex* vertex = &vptr[i];
			vertex->Flags = flags;
			vertex->Position = P->Point;
			vertex->TexCoord = vec2(P->UV.x * UMult, P->UV.y * VMult);
			vertex->TexCoord2 = vec2(P->Fog.x, P->Fog.y);
			vertex->TexCoord3 = vec2(P->Fog.z, P->Fog.w);
			vertex->TexCoord4 = vec2(P->Opacity, 0.0f);
			vertex->Color = vec4(P->Light.x, P->Light.y, P->Light.z, 1.0f);
			vertex->TextureBinds = textureBinds;
			vertex->Normal = P->Normal;
			iptr[i] = vpos + i;
		}
	}
	UseVertices(NumVerts, NumVerts);
}

void VulkanRenderDevice::DrawGouraudPolygon(SceneNode* Frame, TextureInfo& Info, const GouraudVertex* Pts, int NumPts, uint32_t PolyFlags)
{
	if (NumPts < 3) return; // This can apparently happen!!
    if (DrawingShadow) { DrawShadowPolygon(Info, Pts, NumPts, PolyFlags); return; }

	PolyFlags = ApplyPrecedenceRules(PolyFlags);
	bool alphaFade = Pts[0].Opacity < 1.0f;
	bool cameraFade = alphaFade && Pts[0].CameraFade;
	if (cameraFade)
		PolyFlags = (PolyFlags & ~(PF_Highlighted | PF_Translucent | PF_Modulated)) | PF_Occlude;
	else if (alphaFade)
		PolyFlags = (PolyFlags & ~(PF_Occlude | PF_Translucent | PF_Modulated)) | PF_Highlighted;

	bool pixelLight = (WorldFeatures & 256) && Pts[0].Lighting && !(PolyFlags & (PF_Unlit | PF_Modulated));
	struct GouraudStateCache {
		VulkanRenderDevice* dev = nullptr;
		uint64_t cacheId = 0;
		const void* texturePtr = nullptr;
		const void* lightingPtr = nullptr;
		uint32_t polyFlags = 0;
		int worldFeatures = 0;
		int lightMode = -1;
		bool alphaFade = false, cameraFade = false, pixelLight = false, wetGore = false;
		int meshLightCount = 0;
		PipelineState* pipeline = nullptr;
		ivec4 textureBinds = ivec4(0);
		float uMult = 0.0f, vMult = 0.0f;
		int flags = 0;
	};
	static thread_local GouraudStateCache gc;
	bool cacheHit = !Info.bRealtimeChanged && gc.dev == this && gc.cacheId == Info.CacheID &&
		gc.texturePtr == Info.Texture && gc.lightingPtr == Pts[0].Lighting &&
		gc.polyFlags == PolyFlags && gc.worldFeatures == WorldFeatures && gc.lightMode == LightMode &&
		gc.alphaFade == alphaFade && gc.cameraFade == cameraFade && gc.pixelLight == pixelLight &&
		gc.wetGore == Info.WetGore && gc.meshLightCount == Buffers->MeshLightCount &&
		gc.pipeline == Batch.Pipeline && Batch.SceneIndexStart < SceneIndexPos &&
		(!pixelLight || Buffers->MeshLightCount > 0);

	ivec4 textureBinds;
	float UMult, VMult;
	int flags;
	decltype(ReserveVertices(0, 0)) alloc{};
	if (cacheHit)
	{
		textureBinds = gc.textureBinds;
		UMult = gc.uMult;
		VMult = gc.vMult;
		flags = gc.flags;
		alloc = ReserveVertices(NumPts, (NumPts - 2) * 3);
	}
	else
	{
		SetPipeline(RenderPasses->GetPipeline(PolyFlags, false, cameraFade));

		CachedTexture* tex = Textures->GetTexture(&Info, !!(PolyFlags & PF_Masked));
		textureBinds = GetTextureIndexes(PolyFlags, tex);

		UMult = GetUMult(Info);
		VMult = GetVMult(Info);
		flags = (PolyFlags & (PF_RenderFog | PF_Translucent | PF_Modulated)) == PF_RenderFog ? 16 : 0;
		if (cameraFade) flags |= 256;
		else if (alphaFade) flags |= 128;

		if ((PolyFlags & (PF_Translucent | PF_Modulated)) == 0 && LightMode == 2) flags |= 32;
		static const bool allowSoftParticles = commandline->GetArgInt("", "--render-soft-particles", 1) != 0;
		if (allowSoftParticles && Crest && !DrawingShadow && !IsOrtho && !pixelLight && (PolyFlags & PF_Translucent) != 0 && (WorldFeatures & 512) != 0)
			flags |= 1048576;

		if (pixelLight && Buffers->MeshLightCount == BufferManager::MaxMeshLights) FlushDrawBatchAndWait();
		int materialMap=0;
		if(pixelLight && (WorldFeatures&1024)) materialMap=DescriptorSets->GetTextureArrayIndex(0,Textures->GetMaterialMap(&Info));
		int responseMap=materialMap?DescriptorSets->GetTextureArrayIndex(0,Textures->GetMaterialResponseMap(&Info)):0;
		alloc = ReserveVertices(NumPts, (NumPts - 2) * 3);
		if (pixelLight && alloc.vptr)
		{
			const auto& src = *Pts[0].Lighting;
			MeshLightPacket packet{};
			packet.Material = GetMaterialResponse(&Info);
			packet.Material.w=(WorldFeatures&65536)?1.0f:0.0f;
			if(packet.Material.w>0)packet.Material.y=std::sqrt(std::sqrt(2.0f/(packet.Material.y+2.0f)));
			if((WorldFeatures&(512|131072))==(512|131072))
				std::copy(src.Environment.Lobes.begin(),src.Environment.Lobes.end(),packet.Environment);
			packet.MaterialMaps=ivec4(materialMap,materialMap?1:0,responseMap,responseMap?1:0);
			packet.ViewCamera=vec4(CurrentLightingCamera,1);
			packet.AmbientScale = vec4(src.AmbientColor, src.ScaleGlow);
			packet.Meta = ivec4(std::clamp(src.NumLights, 0, 8), 0, 0, 0);
			for (int i = 0; i < packet.Meta.x; i++)
			{
				packet.Lights[i].PositionRadius = vec4(src.Lights[i].Location, src.Lights[i].InvRadiusSquared);
				packet.Lights[i].Color = vec4(src.Lights[i].Color, 0.0f);
				for(int slot=0;slot<RuneShadows::Capacity;++slot) {
					const auto& shadow=CpuShadowLighting.Shadows[slot];
					vec3 delta=src.Lights[i].Location-shadow.LightPosition.xyz();
					if(shadow.LightPosition.w>0 && dot(delta,delta)<0.25f) { packet.Meta.w|=std::bit_cast<int32_t>(RuneShadows::Slots::Encode(i,slot)); break; }
				}
			}
			for (int f = 0; f < ActiveFlashLightCount && packet.Meta.x < 8; ++f)
			{
				int li = packet.Meta.x++;
				packet.Lights[li].PositionRadius = vec4(ActiveFlashLights[f].pos, ActiveFlashLights[f].invRadiusSq);
				packet.Lights[li].Color = vec4(ActiveFlashLights[f].color, 0.0f);
			}
			int index = Buffers->MeshLightCount - 1;
			if (index < 0 || index != LastMeshLightIndex || std::memcmp(&packet, &LastMeshLightPacket, sizeof(packet)) != 0)
			{
				index = Buffers->MeshLightCount++;
				Buffers->MeshLights[index] = packet;
				LastMeshLightPacket = packet;
				LastMeshLightIndex = index;
			}
			textureBinds.y = index;
			flags |= 65536;
			if (PolyFlags & PF_TwoSided) flags |= 131072;
		}
		if (alloc.vptr && !Info.bRealtimeChanged)
		{
			gc = {this, Info.CacheID, Info.Texture, Pts[0].Lighting, PolyFlags, WorldFeatures, LightMode,
				alphaFade, cameraFade, pixelLight, Info.WetGore, Buffers->MeshLightCount, Batch.Pipeline,
				textureBinds, UMult, VMult, flags};
		}
	}

	if (alloc.vptr)
	{
		SceneVertex* vptr = alloc.vptr;
		uint32_t* iptr = alloc.iptr;
		uint32_t vpos = alloc.vpos;

		if (PolyFlags & PF_Modulated)
		{
			SceneVertex* vertex = vptr;
			for (int i = 0; i < NumPts; i++)
			{
				const GouraudVertex* P = &Pts[i];
				vertex->Flags = flags;
				vertex->Position.x = P->Point.x;
				vertex->Position.y = P->Point.y;
				vertex->Position.z = P->Point.z;
				vertex->TexCoord.s = P->UV.x * UMult;
				vertex->TexCoord.t = P->UV.y * VMult;
				vertex->TexCoord2.s = P->Fog.x;
				vertex->TexCoord2.t = P->Fog.y;
				vertex->TexCoord3.s = P->Fog.z;
				vertex->TexCoord3.t = P->Fog.w;
				vertex->TexCoord4.s = P->Opacity;
				vertex->TexCoord4.t = 0.0f;
				vertex->Color.r = 1.0f;
				vertex->Color.g = 1.0f;
				vertex->Color.b = 1.0f;
				vertex->Color.a = 1.0f;
				vertex->TextureBinds = textureBinds;
				vertex->Normal = P->Normal;
				vertex++;
			}
		}
		else
		{
			SceneVertex* vertex = vptr;
			for (int i = 0; i < NumPts; i++)
			{
				const GouraudVertex* P = &Pts[i];
				vertex->Flags = flags;
				vertex->Position.x = P->Point.x;
				vertex->Position.y = P->Point.y;
				vertex->Position.z = P->Point.z;
				vertex->TexCoord.s = P->UV.x * UMult;
				vertex->TexCoord.t = P->UV.y * VMult;
				vertex->TexCoord2.s = P->Fog.x;
				vertex->TexCoord2.t = P->Fog.y;
				vertex->TexCoord3.s = P->Fog.z;
				vertex->TexCoord3.t = P->Fog.w;
				vertex->TexCoord4.s = P->Opacity;
				vertex->TexCoord4.t = 0.0f;
				vertex->Color.r = P->Light.x;
				vertex->Color.g = P->Light.y;
				vertex->Color.b = P->Light.z;
				vertex->Color.a = 1.0f;
				vertex->TextureBinds = textureBinds;
				vertex->Normal = P->Normal;
				vertex++;
			}
		}

		uint32_t vstart = vpos;
		uint32_t vcount = NumPts;
		for (uint32_t i = vstart + 2; i < vstart + vcount; i++)
		{
			*(iptr++) = vstart;
			*(iptr++) = i - 1;
			*(iptr++) = i;
		}

		UseVertices(NumPts, (NumPts - 2) * 3);
	}

	Stats.GouraudPolygons++;
}

void VulkanRenderDevice::DrawTile(SceneNode* Frame, TextureInfo& Info, float X, float Y, float XL, float YL, float U, float V, float UL, float VL, float Z, vec4 Color, vec4 Fog, uint32_t PolyFlags)
{
    // Rune canvas style 5 supplies uniform opacity. Keep legacy tile callers
    // (whose DrawColor alpha is often zero) on their original opaque behavior.
    const bool canvasAlpha = PolyFlags != PF_SubpixelFont && (PolyFlags & PF_CanvasAlpha) != 0;
    if (canvasAlpha)
    {
        PolyFlags = (PolyFlags & ~PF_CanvasAlpha) | PF_Highlighted;
        float opacity = std::isfinite(Color.w) ? clamp(Color.w, 0.0f, 1.0f) : 1.0f;
        if (opacity <= 0.0f) return;
        Color = vec4(Color.xyz() * opacity, opacity); // Premultiplied blend pipeline.
    }
	PolyFlags = ApplyPrecedenceRules(PolyFlags);

	if (PolyFlags == PF_SubpixelFont)
	{
		DrawBatch(Commands->GetDrawCommands());
		Batch.BlendConstants[0] = Color.x;
		Batch.BlendConstants[1] = Color.y;
		Batch.BlendConstants[2] = Color.z;
		Batch.BlendConstants[3] = Color.w;
		Color = vec4(1.0f);
	}

	CachedTexture* tex = Textures->GetTexture(&Info, !!(PolyFlags & PF_Masked));
	float UMult = tex ? GetUMult(Info) : 0.0f;
	float VMult = tex ? GetVMult(Info) : 0.0f;
	float u0 = U * UMult;
	float v0 = V * VMult;
	float u1 = (U + UL) * UMult;
	float v1 = (V + VL) * VMult;
	bool clamp = (u0 >= 0.0f && u1 <= 1.00001f && v0 >= 0.0f && v1 <= 1.00001f);

	SetPipeline(RenderPasses->GetPipeline(PolyFlags));
	ivec4 textureBinds = GetTextureIndexes(PolyFlags, tex, clamp);

	float r, g, b, a;
	if (PolyFlags & PF_Modulated)
	{
		r = 1.0f;
		g = 1.0f;
		b = 1.0f;
	}
	else
	{
		r = Color.x;
		g = Color.y;
		b = Color.z;
	}
	a = canvasAlpha ? Color.w : 1.0f;

	if (Textures->Scene->Multisample > 1)
	{
		XL = std::floor(X + XL + 0.5f);
		YL = std::floor(Y + YL + 0.5f);
		X = std::floor(X + 0.5f);
		Y = std::floor(Y + 0.5f);
		XL = XL - X;
		YL = YL - Y;
	}

	auto alloc = ReserveVertices(4, 6);
	if (alloc.vptr)
	{
		SceneVertex* vptr = alloc.vptr;
		uint32_t* iptr = alloc.iptr;
		uint32_t vpos = alloc.vpos;
		static const bool allowSoftParticles = commandline->GetArgInt("", "--render-soft-particles", 1) != 0;
		const uint32_t tileFlags = (allowSoftParticles && Crest && !DrawingShadow && !IsOrtho && !canvasAlpha && Z > 2.0f && (PolyFlags & PF_Translucent) != 0 && (WorldFeatures & 512) != 0) ? 1048576u : 0u;

		vptr[0] = { tileFlags, vec3(RFX2 * Z * (X - Frame->FX2),      RFY2 * Z * (Y - Frame->FY2),      Z), vec2(u0, v0), vec2(0.0f, 0.0f), vec2(0.0f, 0.0f), vec2(0.0f, 0.0f), vec4(r, g, b, a), textureBinds };
		vptr[1] = { tileFlags, vec3(RFX2 * Z * (X + XL - Frame->FX2), RFY2 * Z * (Y - Frame->FY2),      Z), vec2(u1, v0), vec2(0.0f, 0.0f), vec2(0.0f, 0.0f), vec2(0.0f, 0.0f), vec4(r, g, b, a), textureBinds };
		vptr[2] = { tileFlags, vec3(RFX2 * Z * (X + XL - Frame->FX2), RFY2 * Z * (Y + YL - Frame->FY2), Z), vec2(u1, v1), vec2(0.0f, 0.0f), vec2(0.0f, 0.0f), vec2(0.0f, 0.0f), vec4(r, g, b, a), textureBinds };
		vptr[3] = { tileFlags, vec3(RFX2 * Z * (X - Frame->FX2),      RFY2 * Z * (Y + YL - Frame->FY2), Z), vec2(u0, v1), vec2(0.0f, 0.0f), vec2(0.0f, 0.0f), vec2(0.0f, 0.0f), vec4(r, g, b, a), textureBinds };

		iptr[0] = vpos;
		iptr[1] = vpos + 1;
		iptr[2] = vpos + 2;
		iptr[3] = vpos;
		iptr[4] = vpos + 2;
		iptr[5] = vpos + 3;

		UseVertices(4, 6);
	}

	Stats.Tiles++;
}

vec4 VulkanRenderDevice::ApplyInverseGamma(vec4 color)
{
	if (IsOrtho)
		return color;
	float brightness = clamp(Brightness * 2.0f, 0.05f, 2.99f);
	float gammaRed = std::max(brightness + GammaOffset + GammaOffsetRed, 0.001f);
	float gammaGreen = std::max(brightness + GammaOffset + GammaOffsetGreen, 0.001f);
	float gammaBlue = std::max(brightness + GammaOffset + GammaOffsetBlue, 0.001f);
	return vec4(pow(color.r, gammaRed), pow(color.g, gammaGreen), pow(color.b, gammaBlue), color.a);
}

void VulkanRenderDevice::Draw3DLine(SceneNode* Frame, vec4 Color, uint32_t LineFlags, vec3 P1, vec3 P2)
{
	if (IsOrtho)
	{
		P1.x = (P1.x) / Frame->Zoom + Frame->FX2;
		P1.y = (P1.y) / Frame->Zoom + Frame->FY2;
		P1.z = 1;
		P2.x = (P2.x) / Frame->Zoom + Frame->FX2;
		P2.y = (P2.y) / Frame->Zoom + Frame->FY2;
		P2.z = 1;

		if (std::abs(P2.x - P1.x) + std::abs(P2.y - P1.y) >= 0.2f)
		{
			Draw2DLine(Frame, Color, LineFlags, P1, P2);
		}
		else if (IsOrthoLowDetail)
		{
			Draw2DPoint(Frame, Color, LINE_None, P1.x - 1, P1.y - 1, P1.x + 1, P1.y + 1, P1.z);
		}
	}
	else
	{
		bool occlude = !!(LineFlags & LINE_DepthCued);
		SetPipeline(RenderPasses->GetLinePipeline(occlude));
		ivec4 textureBinds = GetTextureIndexes(PF_Highlighted, nullptr);
		vec4 color = ApplyInverseGamma(vec4(Color.x, Color.y, Color.z, 1.0f));

		auto alloc = ReserveVertices(2, 2);
		if (alloc.vptr)
		{
			SceneVertex* vptr = alloc.vptr;
			uint32_t* iptr = alloc.iptr;
			uint32_t vpos = alloc.vpos;

			vptr[0] = { 0, vec3(P1.x, P1.y, P1.z), vec2(0.0f), vec2(0.0f), vec2(0.0f), vec2(0.0f), color, textureBinds };
			vptr[1] = { 0, vec3(P2.x, P2.y, P2.z), vec2(0.0f), vec2(0.0f), vec2(0.0f), vec2(0.0f), color, textureBinds };

			iptr[0] = vpos;
			iptr[1] = vpos + 1;

			UseVertices(2, 2);
		}
	}
}

void VulkanRenderDevice::Draw2DLine(SceneNode* Frame, vec4 Color, uint32_t LineFlags, vec3 P1, vec3 P2)
{
	bool occlude = !!(LineFlags & LINE_DepthCued);
	SetPipeline(RenderPasses->GetLinePipeline(occlude));
	ivec4 textureBinds = GetTextureIndexes(PF_Highlighted, nullptr);
	vec4 color = ApplyInverseGamma(vec4(Color.x, Color.y, Color.z, 1.0f));

	auto alloc = ReserveVertices(2, 2);
	if (alloc.vptr)
	{
		SceneVertex* vptr = alloc.vptr;
		uint32_t* iptr = alloc.iptr;
		uint32_t vpos = alloc.vpos;

		vptr[0] = { 0, vec3(RFX2 * P1.z * (P1.x - Frame->FX2), RFY2 * P1.z * (P1.y - Frame->FY2), P1.z), vec2(0.0f), vec2(0.0f), vec2(0.0f), vec2(0.0f), color, textureBinds };
		vptr[1] = { 0, vec3(RFX2 * P2.z * (P2.x - Frame->FX2), RFY2 * P2.z * (P2.y - Frame->FY2), P2.z), vec2(0.0f), vec2(0.0f), vec2(0.0f), vec2(0.0f), color, textureBinds };

		iptr[0] = vpos;
		iptr[1] = vpos + 1;

		UseVertices(2, 2);
	}
}

void VulkanRenderDevice::Draw2DPoint(SceneNode* Frame, vec4 Color, uint32_t LineFlags, float X1, float Y1, float X2, float Y2, float Z)
{
	bool occlude = !!(LineFlags & LINE_DepthCued);
	SetPipeline(RenderPasses->GetPointPipeline(occlude));
	ivec4 textureBinds = GetTextureIndexes(PF_Highlighted, nullptr);
	vec4 color = ApplyInverseGamma(vec4(Color.x, Color.y, Color.z, 1.0f));

	auto alloc = ReserveVertices(4, 6);
	if (alloc.vptr)
	{
		SceneVertex* vptr = alloc.vptr;
		uint32_t* iptr = alloc.iptr;
		uint32_t vpos = alloc.vpos;

		vptr[0] = { 0, vec3(RFX2 * Z * (X1 - Frame->FX2 - 0.5f), RFY2 * Z * (Y1 - Frame->FY2 - 0.5f), Z), vec2(0.0f), vec2(0.0f), vec2(0.0f), vec2(0.0f), color, textureBinds };
		vptr[1] = { 0, vec3(RFX2 * Z * (X2 - Frame->FX2 + 0.5f), RFY2 * Z * (Y1 - Frame->FY2 - 0.5f), Z), vec2(0.0f), vec2(0.0f), vec2(0.0f), vec2(0.0f), color, textureBinds };
		vptr[2] = { 0, vec3(RFX2 * Z * (X2 - Frame->FX2 + 0.5f), RFY2 * Z * (Y2 - Frame->FY2 + 0.5f), Z), vec2(0.0f), vec2(0.0f), vec2(0.0f), vec2(0.0f), color, textureBinds };
		vptr[3] = { 0, vec3(RFX2 * Z * (X1 - Frame->FX2 - 0.5f), RFY2 * Z * (Y2 - Frame->FY2 + 0.5f), Z), vec2(0.0f), vec2(0.0f), vec2(0.0f), vec2(0.0f), color, textureBinds };

		iptr[0] = vpos;
		iptr[1] = vpos + 1;
		iptr[2] = vpos + 2;
		iptr[3] = vpos;
		iptr[4] = vpos + 2;
		iptr[5] = vpos + 3;

		UseVertices(4, 6);
	}
}

void VulkanRenderDevice::ClearZ()
{
    if (ScenePassDeferred && !WaterReflectionActive) StartScenePass();
	DrawBatch(Commands->GetDrawCommands());

	VkClearAttachment attachment = {};
	VkClearRect rect = {};
	attachment.aspectMask = VK_IMAGE_ASPECT_DEPTH_BIT;
	attachment.clearValue.depthStencil.depth = 1.0f;
	rect.layerCount = 1;
	rect.rect.extent.width = WaterReflectionActive?WaterSize:Textures->Scene->Width;
	rect.rect.extent.height = WaterReflectionActive?WaterSize:Textures->Scene->Height;
	(RecordedScene ? RecordedScene.get() : Commands->GetDrawCommands())->clearAttachments(1, &attachment, 1, &rect);
}

void VulkanRenderDevice::PushHit(const uint8_t* Data, int Count)
{
	if (Count <= 0) return;
	HitQueryStack.insert(HitQueryStack.end(), Data, Data + Count);

	SetHitLocation();
}

void VulkanRenderDevice::PopHit(int Count, bool bForce)
{
	if (bForce) // Force hit what we are popping
		ForceHitIndex = (int)HitQueries.size() - 1;

	HitQueryStack.resize(HitQueryStack.size() - Count);

	SetHitLocation();
}

void VulkanRenderDevice::SetHitLocation()
{
	DrawBatch(Commands->GetDrawCommands());

	if (!HitQueryStack.empty())
	{
		int index = (int)HitQueries.size();

		HitQuery query;
		query.Start = (int)HitBuffer.size();
		query.Count = (int)HitQueryStack.size();
		HitQueries.push_back(query);

		HitBuffer.insert(HitBuffer.end(), HitQueryStack.begin(), HitQueryStack.end());

		pushconstants.hitIndex = index + 1;
	}
	else
	{
		pushconstants.hitIndex = 0;
	}
}

void VulkanRenderDevice::ReadPixels(TextureColor* Pixels)
{
	auto cmdbuffer = Commands->GetDrawCommands();

	DrawBatch(cmdbuffer);

	if (GammaCorrectScreenshots)
	{
		PresentPushConstants pushconstants = GetPresentPushConstants();
		RenderHalfResSsao(pushconstants);

		bool ActiveHdr = false; // (Commands->SwapChain->Format().colorSpace == VK_COLOR_SPACE_EXTENDED_SRGB_LINEAR_EXT) ? 1 : 0;

		// Select present shader based on what the user is actually using
		int presentShader = 0;
		if (ActiveHdr) presentShader |= 1;
		if (GammaMode == 1) presentShader |= 2;
		if (pushconstants.Brightness != 0.0f || pushconstants.Contrast != 1.0f || pushconstants.Saturation != 1.0f) presentShader |= (clamp(GrayFormula, 0, 2) + 1) << 2;

		VkViewport viewport = {};
		viewport.width = (float)Textures->Scene->Width;
		viewport.height = (float)Textures->Scene->Height;
		viewport.maxDepth = 1.0f;

		VkRect2D scissor = {};
		scissor.extent.width = Textures->Scene->Width;
		scissor.extent.height = Textures->Scene->Height;

		auto cmdbuffer = Commands->GetDrawCommands();

		VkAccessFlags srcColorAccess = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_COLOR_ATTACHMENT_READ_BIT;
		VkAccessFlags dstColorAccess = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_COLOR_ATTACHMENT_READ_BIT;
		VkPipelineStageFlags srcStages = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
		VkPipelineStageFlags dstStages = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;

		PipelineBarrier()
			.AddImage(Textures->Scene->PPImage[1].get(), VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, srcColorAccess, dstColorAccess)
			.Execute(cmdbuffer, srcStages, dstStages);

		RenderPassBegin()
			.RenderPass(RenderPasses->Postprocess.RenderPass.get())
			.Framebuffer(Framebuffers->PPImageFB[1].get())
			.RenderArea(0, 0, Textures->Scene->Width, Textures->Scene->Height)
			.AddClearColor(0.0f, 0.0f, 0.0f, 1.0f)
			.Execute(cmdbuffer);

		cmdbuffer->setViewport(0, 1, &viewport);
		cmdbuffer->setScissor(0, 1, &scissor);
		cmdbuffer->bindPipeline(VK_PIPELINE_BIND_POINT_GRAPHICS, RenderPasses->Present.ScreenshotPipeline[presentShader + (pushconstants.AmbientOcclusion > 0.0f ? (Textures->Scene->SceneSamples > VK_SAMPLE_COUNT_1_BIT ? 32 : 16) : 0)].get());
		cmdbuffer->bindDescriptorSet(VK_PIPELINE_BIND_POINT_GRAPHICS, RenderPasses->Present.PipelineLayout.get(), 0, DescriptorSets->GetPresentSet());
		cmdbuffer->pushConstants(RenderPasses->Present.PipelineLayout.get(), VK_SHADER_STAGE_FRAGMENT_BIT, 0, sizeof(PresentPushConstants), &pushconstants);
		cmdbuffer->draw(6, 1, 0, 0);

		cmdbuffer->endRenderPass();
		TaaHistoryValid = false;

		PipelineBarrier()
			.AddImage(Textures->Scene->PPImage[1].get(), VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL, VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_COLOR_ATTACHMENT_READ_BIT, VK_ACCESS_SHADER_READ_BIT)
			.Execute(cmdbuffer, VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT, VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT);
	}

	// TextureColor uses RGBA. ReadPixels callers allocate the render dimensions,
	// which can be smaller than the native window when upscaling is active.
	auto srcimage = Textures->Scene->PPImage[GammaCorrectScreenshots ? 1 : 0].get();

	int w = GetRenderWidth();
	int h = GetRenderHeight();
	void* data = Pixels;

	auto dstimage = ImageBuilder()
		.Format(VK_FORMAT_R8G8B8A8_UNORM)
		.Usage(VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT)
		.Size(w, h)
		.DebugName("ReadPixelsDstImage")
		.Create(Device.get());

	PipelineBarrier()
		.AddImage(srcimage, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, VK_ACCESS_SHADER_READ_BIT, VK_ACCESS_TRANSFER_READ_BIT)
		.AddImage(dstimage.get(), VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 0, VK_ACCESS_TRANSFER_WRITE_BIT)
		.Execute(cmdbuffer, VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT, VK_PIPELINE_STAGE_TRANSFER_BIT);

	VkImageBlit blit = {};
	blit.srcOffsets[0] = { 0, 0, 0 };
	blit.srcOffsets[1] = { srcimage->width, srcimage->height, 1 };
	blit.srcSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
	blit.srcSubresource.mipLevel = 0;
	blit.srcSubresource.baseArrayLayer = 0;
	blit.srcSubresource.layerCount = 1;
	blit.dstOffsets[0] = { 0, 0, 0 };
	blit.dstOffsets[1] = { dstimage->width, dstimage->height, 1 };
	blit.dstSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
	blit.dstSubresource.mipLevel = 0;
	blit.dstSubresource.baseArrayLayer = 0;
	blit.dstSubresource.layerCount = 1;
	cmdbuffer->blitImage(
		srcimage->image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
		dstimage->image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
		1, &blit, VK_FILTER_NEAREST);

	PipelineBarrier()
		.AddImage(srcimage, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL, VK_ACCESS_TRANSFER_READ_BIT, VK_ACCESS_SHADER_READ_BIT)
		.AddImage(dstimage.get(), VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, VK_ACCESS_TRANSFER_WRITE_BIT, VK_ACCESS_TRANSFER_READ_BIT)
		.Execute(cmdbuffer, VK_PIPELINE_STAGE_TRANSFER_BIT, VK_PIPELINE_STAGE_TRANSFER_BIT | VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT);

	// Staging buffer for download
	auto staging = BufferBuilder()
		.Size(w * h * 4)
		.Usage(VK_BUFFER_USAGE_TRANSFER_DST_BIT, VMA_MEMORY_USAGE_GPU_TO_CPU)
		.DebugName("ReadPixelsStaging")
		.Create(Device.get());

	// Copy from image to buffer
	VkBufferImageCopy region = {};
	region.imageExtent.width = w;
	region.imageExtent.height = h;
	region.imageExtent.depth = 1;
	region.imageSubresource.layerCount = 1;
	region.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
	cmdbuffer->copyImageToBuffer(dstimage->image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, staging->buffer, 1, &region);

	// Submit command buffers and wait for device to finish the work
	SubmitFrame(false, 0, 0, false);

	uint8_t* pixels = (uint8_t*)staging->Map(0, w * h * 4);
	memcpy(data, pixels, w * h * 4);
	staging->Unmap();
    if(Crest && commandline->HasArg("","--crest-dump")) {
        if(!commandline->HasArg("","--save-directory") || !commandline->HasArg("","--maxframes"))throw std::runtime_error("Crest readback requires an isolated bounded run");
        const size_t bytes=CrestWater::Size*CrestWater::Size*CrestWater::Cascades*4*sizeof(float);
        const size_t foamBytes=bytes/4;
        auto readback=BufferBuilder().Size(bytes*2+foamBytes).Usage(VK_BUFFER_USAGE_TRANSFER_DST_BIT,VMA_MEMORY_USAGE_GPU_TO_CPU).Create(Device.get());
        auto cmd=Commands->GetDrawCommands();
        PipelineBarrier barrier;
        for(int i:{0,7})barrier.AddImage(Crest->Images[i].get(),VK_IMAGE_LAYOUT_GENERAL,VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,VK_ACCESS_SHADER_WRITE_BIT|VK_ACCESS_SHADER_READ_BIT,VK_ACCESS_TRANSFER_READ_BIT,VK_IMAGE_ASPECT_COLOR_BIT,0,1,0,CrestWater::Cascades);
        barrier.AddImage(Crest->FoamImages[0].get(),VK_IMAGE_LAYOUT_GENERAL,VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,VK_ACCESS_SHADER_WRITE_BIT|VK_ACCESS_SHADER_READ_BIT,VK_ACCESS_TRANSFER_READ_BIT,VK_IMAGE_ASPECT_COLOR_BIT,0,1,0,CrestWater::Cascades);
        barrier.Execute(cmd,VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT|VK_PIPELINE_STAGE_VERTEX_SHADER_BIT|VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT,VK_PIPELINE_STAGE_TRANSFER_BIT);
        VkBufferImageCopy copy{};copy.imageExtent={CrestWater::Size,CrestWater::Size,1};copy.imageSubresource={VK_IMAGE_ASPECT_COLOR_BIT,0,0,CrestWater::Cascades};
        cmd->copyImageToBuffer(Crest->Images[0]->image,VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,readback->buffer,1,&copy);
        copy.bufferOffset=bytes;cmd->copyImageToBuffer(Crest->Images[7]->image,VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,readback->buffer,1,&copy);
        copy.bufferOffset=bytes*2;cmd->copyImageToBuffer(Crest->FoamImages[0]->image,VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,readback->buffer,1,&copy);
        PipelineBarrier restore;
        restore.AddImage(Crest->FoamImages[0].get(),VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,VK_IMAGE_LAYOUT_GENERAL,VK_ACCESS_TRANSFER_READ_BIT,VK_ACCESS_SHADER_READ_BIT|VK_ACCESS_SHADER_WRITE_BIT,VK_IMAGE_ASPECT_COLOR_BIT,0,1,0,CrestWater::Cascades);
        for(int i:{0,7})restore.AddImage(Crest->Images[i].get(),VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,VK_IMAGE_LAYOUT_GENERAL,VK_ACCESS_TRANSFER_READ_BIT,VK_ACCESS_SHADER_READ_BIT|VK_ACCESS_SHADER_WRITE_BIT,VK_IMAGE_ASPECT_COLOR_BIT,0,1,0,CrestWater::Cascades);
        restore.Execute(cmd,VK_PIPELINE_STAGE_TRANSFER_BIT,VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT|VK_PIPELINE_STAGE_VERTEX_SHADER_BIT|VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT);
        SubmitFrame(false,0,0,false);
        auto values=static_cast<const char*>(readback->Map(0,bytes*2+foamBytes));
        std::ofstream file(commandline->GetArg("","--crest-dump"),std::ios::binary);file.write(values,bytes*2);if(!file)throw std::runtime_error("Crest readback write failed");
        std::ofstream foamFile(commandline->GetArg("","--crest-dump")+".foam",std::ios::binary);foamFile.write(values+bytes*2,foamBytes);if(!foamFile)throw std::runtime_error("Crest foam readback write failed");readback->Unmap();
        LogMessage("RUNE_CREST_READBACK bytes="+std::to_string(bytes*2)+" time="+std::to_string(Crest->LastTime)+" surfaces="+std::to_string(Crest->Meshes.size()));
    }
}

void VulkanRenderDevice::EndFlash()
{
	if (FlashScale != vec4(0.5f, 0.5f, 0.5f, 0.0f) || FlashFog != vec4(0.0f, 0.0f, 0.0f, 0.0f))
	{
		vec4 color(FlashFog.x, FlashFog.y, FlashFog.z, 1.0f - std::min(FlashScale.x * 2.0f, 1.0f));
		vec2 zero2(0.0f);
		ivec4 zero4(0);

		DrawBatch(Commands->GetDrawCommands());
		pushconstants.objectToProjection = mat4::identity();
		pushconstants.objectToView = mat4::identity();
		pushconstants.nearClip = vec4(0.0f, 0.0f, 0.0f, 0.0f);

		SetPipeline(RenderPasses->GetEndFlashPipeline());

		auto alloc = ReserveVertices(4, 6);
		if (alloc.vptr)
		{
			SceneVertex* vptr = alloc.vptr;
			uint32_t* iptr = alloc.iptr;
			uint32_t vpos = alloc.vpos;

			vptr[0] = { 0, vec3(-1.0f, -1.0f, 0.0f), zero2, zero2, zero2, zero2, color, zero4 };
			vptr[1] = { 0, vec3(1.0f, -1.0f, 0.0f), zero2, zero2, zero2, zero2, color, zero4 };
			vptr[2] = { 0, vec3(1.0f,  1.0f, 0.0f), zero2, zero2, zero2, zero2, color, zero4 };
			vptr[3] = { 0, vec3(-1.0f,  1.0f, 0.0f), zero2, zero2, zero2, zero2, color, zero4 };

			iptr[0] = vpos;
			iptr[1] = vpos + 1;
			iptr[2] = vpos + 2;
			iptr[3] = vpos;
			iptr[4] = vpos + 2;
			iptr[5] = vpos + 3;

			UseVertices(4, 6);
		}

		DrawBatch(Commands->GetDrawCommands());
		if (CurrentFrame)
			SetSceneNode(CurrentFrame);
	}
}

void VulkanRenderDevice::SetSceneNode(SceneNode* Frame)
{
	auto commands = Commands->GetDrawCommands();
	DrawBatch(commands);

	CurrentFrame = Frame;
    CurrentLightingCamera = (mat4::transpose(Frame->WorldToView) * vec4(-Frame->WorldToView[12],-Frame->WorldToView[13],-Frame->WorldToView[14],0)).xyz();
	Aspect = Frame->FY / Frame->FX;
	RProjZ = (float)std::tan(radians(Frame->FovAngle) * 0.5);
	RFX2 = 2.0f * RProjZ / Frame->FX;
	RFY2 = 2.0f * RProjZ * Aspect / Frame->FY;

	viewportdesc = {};
	viewportdesc.x = DrawingShadow ? float((ShadowSlot%RuneShadows::Columns)*ShadowSize) : (float)Frame->XB;
	viewportdesc.y = DrawingShadow ? float((ShadowSlot/RuneShadows::Columns)*ShadowSize) : (float)Frame->YB;
	viewportdesc.width = (float)Frame->X;
	viewportdesc.height = (float)Frame->Y;
	if(WaterReflectionActive) { viewportdesc.x=viewportdesc.y=0;viewportdesc.width=viewportdesc.height=WaterSize; }
	viewportdesc.minDepth = DrawingShadow ? 0.0f : 0.1f;
	viewportdesc.maxDepth = 1.0f;
	(RecordedScene ? RecordedScene.get() : commands)->setViewport(0, 1, &viewportdesc);

	pushconstants.objectToProjection = mat4::frustum(-RProjZ, RProjZ, -Aspect * RProjZ, Aspect * RProjZ, 1.0f, 32768.0f, handedness::left, clipzrange::zero_positive_w);

	// TBD; do this or do like UE1 does and do the transform on the CPU?
	// maybe optionally do one or the other? transform on CPU can be super slow --Xaleros
	pushconstants.objectToProjection = (DrawingShadow ? Frame->Projection : pushconstants.objectToProjection) * Frame->WorldToView * Frame->ObjectToWorld;

	pushconstants.objectToView = Frame->WorldToView * Frame->ObjectToWorld;
	pushconstants.nearClip = Frame->NearClip;
}

void VulkanRenderDevice::PrecacheTexture(TextureInfo& Info, uint32_t PolyFlags)
{
	PolyFlags = ApplyPrecedenceRules(PolyFlags);
	Textures->GetTexture(&Info, !!(PolyFlags & PF_Masked));
}

void VulkanRenderDevice::ClearTextureCache()
{
    MaterialCache.clear();
    StaticSurfaceEnvCache.clear();
    LastMeshLightIndex = -1;
	Commands->WaitForPending();
	Batch.TextureSet = nullptr;
	DescriptorSets->ClearCache();
	Textures->ClearCache();
	Uploads->ClearCache();
}

void VulkanRenderDevice::PrepareResolveTarget(VulkanCommandBuffer* commands, bool continuation)
{
	if (!UsesInPassResolve()) return;
	// The final scene pass writes PPImage[0] directly. Continuations resolve the
	// complete preserved MSAA color again; never discard the color/depth source.
	const VkAccessFlags srcAccess = continuation ? VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT :
		VK_ACCESS_SHADER_READ_BIT | VK_ACCESS_TRANSFER_READ_BIT | VK_ACCESS_TRANSFER_WRITE_BIT | VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;
	const VkPipelineStageFlags srcStages = continuation ? VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT :
		VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT | VK_PIPELINE_STAGE_TRANSFER_BIT | VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
	PipelineBarrier().AddImage(Textures->Scene->PPImage[0].get(),
		continuation ? VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL : VK_IMAGE_LAYOUT_UNDEFINED,
		VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, srcAccess, VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT)
		.Execute(commands, srcStages, VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT);
}

void VulkanRenderDevice::BlitSceneToPostprocess()
{
	auto buffers = Textures->Scene.get();
	auto cmdbuffer = Commands->GetDrawCommands();

	const bool inpass = UsesInPassResolve();
	PipelineBarrier barrer0;
	VkPipelineStageFlags srcStageMask = VK_PIPELINE_STAGE_TRANSFER_BIT | VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT | VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
	if (!inpass) barrer0.AddImage(
		buffers->ColorBuffer.get(),
		VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
		VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
		VK_ACCESS_COLOR_ATTACHMENT_READ_BIT | VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT,
		VK_ACCESS_TRANSFER_READ_BIT);
	if (HitData)
	{
		barrer0.AddImage(
			buffers->HitBuffer.get(),
			VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
			VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
			VK_ACCESS_COLOR_ATTACHMENT_READ_BIT | VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT,
			VK_ACCESS_TRANSFER_READ_BIT);
		barrer0.AddImage(
			buffers->PPHitBuffer.get(),
			VK_IMAGE_LAYOUT_UNDEFINED,
			VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
			VK_ACCESS_TRANSFER_READ_BIT,
			VK_ACCESS_TRANSFER_WRITE_BIT);
		srcStageMask |= VK_PIPELINE_STAGE_TRANSFER_BIT;
	}
	if (!inpass) barrer0.AddImage(
		buffers->PPImage[0].get(),
		VK_IMAGE_LAYOUT_UNDEFINED,
		VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
		VK_ACCESS_TRANSFER_READ_BIT | VK_ACCESS_SHADER_READ_BIT | VK_ACCESS_COLOR_ATTACHMENT_READ_BIT | VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT,
		VK_ACCESS_TRANSFER_WRITE_BIT);
	if (!inpass || HitData) barrer0.Execute(
		Commands->GetDrawCommands(),
		srcStageMask,
		VK_PIPELINE_STAGE_TRANSFER_BIT);

	if (buffers->SceneSamples != VK_SAMPLE_COUNT_1_BIT)
	{
		VkImageResolve resolve = {};
		resolve.srcSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
		resolve.srcSubresource.layerCount = 1;
		resolve.dstSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
		resolve.dstSubresource.layerCount = 1;
		resolve.extent = { (uint32_t)buffers->ColorBuffer->width, (uint32_t)buffers->ColorBuffer->height, 1 };
		if (!inpass) cmdbuffer->resolveImage(
			buffers->ColorBuffer->image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
			buffers->PPImage[0]->image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
			1, &resolve);
		if (HitData)
		{
			cmdbuffer->resolveImage(
				buffers->HitBuffer->image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
				buffers->PPHitBuffer->image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
				1, &resolve);
		}
	}
	else
	{
		auto colorBuffer = buffers->ColorBuffer.get();
		VkImageCopy colorCopy = {};
		colorCopy.srcSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
		colorCopy.srcSubresource.layerCount = 1;
		colorCopy.dstSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
		colorCopy.dstSubresource.layerCount = 1;
		colorCopy.extent = { (uint32_t)colorBuffer->width, (uint32_t)colorBuffer->height, 1 };
		cmdbuffer->copyImage(
			colorBuffer->image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
			buffers->PPImage[0]->image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
			1, &colorCopy);
		if (HitData)
		{
			VkImageCopy copy = {};
			copy.srcSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
			copy.srcSubresource.layerCount = 1;
			copy.dstSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
			copy.dstSubresource.layerCount = 1;
			copy.extent = { (uint32_t)colorBuffer->width, (uint32_t)colorBuffer->height, (uint32_t)1 };
			cmdbuffer->copyImage(
				buffers->HitBuffer->image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
				buffers->PPHitBuffer->image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
				1, &copy);
		}
	}

	PipelineBarrier barrier1;
	barrier1.AddImage(
		buffers->PPImage[0].get(),
		inpass ? VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL : VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
		VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,
		inpass ? VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT : VK_ACCESS_TRANSFER_WRITE_BIT,
		VK_ACCESS_SHADER_READ_BIT);
	if (HitData)
	{
		barrier1.AddImage(
			buffers->PPHitBuffer.get(),
			VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
			VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
			VK_ACCESS_TRANSFER_WRITE_BIT,
			VK_ACCESS_TRANSFER_READ_BIT);
	}
	barrier1.Execute(
		Commands->GetDrawCommands(),
		(inpass ? VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT : VK_PIPELINE_STAGE_TRANSFER_BIT) | (HitData ? VK_PIPELINE_STAGE_TRANSFER_BIT : 0),
		HitData ? VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT | VK_PIPELINE_STAGE_TRANSFER_BIT : VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT);

	if (HitData)
	{
		VkBufferImageCopy copy = {};
		copy.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
		copy.imageSubresource.layerCount = 1;
		copy.imageOffset = { (int32_t)HitX, (int32_t)HitY, (int32_t)0 };
		copy.imageExtent = { (uint32_t)HitWidth, (uint32_t)HitHeight, (uint32_t)1 };
		cmdbuffer->copyImageToBuffer(buffers->PPHitBuffer->image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, buffers->StagingHitBuffer->buffer, 1, &copy);

		PipelineBarrier()
			.AddBuffer(buffers->StagingHitBuffer.get(), VK_ACCESS_TRANSFER_WRITE_BIT, VK_ACCESS_HOST_READ_BIT)
			.Execute(cmdbuffer, VK_PIPELINE_STAGE_TRANSFER_BIT, VK_PIPELINE_STAGE_HOST_BIT);
	}
}

void VulkanRenderDevice::RunBloomPass()
{
	float blurAmount = 0.6f + BloomAmount * (1.9f / 255.0f);
	BloomPushConstants pushconstants;
	// Extract only bright highlights, with a restrained contribution. The
	// original bloom path keeps its existing threshold/intensity defaults.
	if (VisualEnhanced)
	{
		blurAmount = 1.15f;
		pushconstants.Threshold = 0.72f;
		pushconstants.Intensity = 0.30f;
	}
	ComputeBlurSamples(7, blurAmount, pushconstants.SampleWeights);

	// The subtle preset only needs quarter-resolution glow; preserve the
	// original half-resolution bloom path when the preset is disabled.
	int firstLevel = VisualEnhanced ? 1 : 0;
	auto cmdbuffer = Commands->GetDrawCommands();

	PipelineBarrier()
		.AddImage(Textures->Scene->BloomBlurLevels[firstLevel].VTexture.get(), VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, VK_ACCESS_SHADER_READ_BIT, VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_COLOR_ATTACHMENT_READ_BIT)
		.Execute(cmdbuffer, VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT, VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT);

	// Extract overbright pixels that we want to bloom:
	BloomStep(cmdbuffer,
		RenderPasses->Bloom.Extract.get(),
		DescriptorSets->GetBloomPPImageSet(),
		Framebuffers->BloomBlurLevels[firstLevel].VTextureFB.get(),
		Textures->Scene->BloomBlurLevels[firstLevel].Width,
		Textures->Scene->BloomBlurLevels[firstLevel].Height,
		pushconstants);

	// Blur and downscale:
	for (int i = firstLevel; i < NumBloomLevels - 1; i++)
	{
		PipelineBarrier()
			.AddImage(Textures->Scene->BloomBlurLevels[i].HTexture.get(), VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, VK_ACCESS_SHADER_READ_BIT, VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_COLOR_ATTACHMENT_READ_BIT)
			.AddImage(Textures->Scene->BloomBlurLevels[i].VTexture.get(), VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL, VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_COLOR_ATTACHMENT_READ_BIT, VK_ACCESS_SHADER_READ_BIT)
			.Execute(cmdbuffer, VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT | VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT, VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT | VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT);

		// Gaussian blur
		BloomStep(cmdbuffer,
			RenderPasses->Bloom.BlurVertical.get(),
			DescriptorSets->GetBloomVTextureSet(i),
			Framebuffers->BloomBlurLevels[i].HTextureFB.get(),
			Textures->Scene->BloomBlurLevels[i].Width,
			Textures->Scene->BloomBlurLevels[i].Height,
			pushconstants);

		PipelineBarrier()
			.AddImage(Textures->Scene->BloomBlurLevels[i].VTexture.get(), VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, VK_ACCESS_SHADER_READ_BIT, VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_COLOR_ATTACHMENT_READ_BIT)
			.AddImage(Textures->Scene->BloomBlurLevels[i].HTexture.get(), VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL, VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_COLOR_ATTACHMENT_READ_BIT, VK_ACCESS_SHADER_READ_BIT)
			.Execute(cmdbuffer, VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT | VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT, VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT | VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT);

		BloomStep(cmdbuffer,
			RenderPasses->Bloom.BlurHorizontal.get(),
			DescriptorSets->GetBloomHTextureSet(i),
			Framebuffers->BloomBlurLevels[i].VTextureFB.get(),
			Textures->Scene->BloomBlurLevels[i].Width,
			Textures->Scene->BloomBlurLevels[i].Height,
			pushconstants);

		PipelineBarrier()
			.AddImage(Textures->Scene->BloomBlurLevels[i + 1].VTexture.get(), VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, VK_ACCESS_SHADER_READ_BIT, VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_COLOR_ATTACHMENT_READ_BIT)
			.AddImage(Textures->Scene->BloomBlurLevels[i].VTexture.get(), VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL, VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_COLOR_ATTACHMENT_READ_BIT, VK_ACCESS_SHADER_READ_BIT)
			.Execute(cmdbuffer, VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT | VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT, VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT | VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT);

		// Linear downscale
		BloomStep(cmdbuffer,
			RenderPasses->Bloom.Scale.get(),
			DescriptorSets->GetBloomVTextureSet(i),
			Framebuffers->BloomBlurLevels[i + 1].VTextureFB.get(),
			Textures->Scene->BloomBlurLevels[i + 1].Width,
			Textures->Scene->BloomBlurLevels[i + 1].Height,
			pushconstants);
	}

	// Blur and upscale:
	for (int i = NumBloomLevels - 1; i >= firstLevel; i--)
	{
		PipelineBarrier()
			.AddImage(Textures->Scene->BloomBlurLevels[i].HTexture.get(), VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, VK_ACCESS_SHADER_READ_BIT, VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_COLOR_ATTACHMENT_READ_BIT)
			.AddImage(Textures->Scene->BloomBlurLevels[i].VTexture.get(), VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL, VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_COLOR_ATTACHMENT_READ_BIT, VK_ACCESS_SHADER_READ_BIT)
			.Execute(cmdbuffer, VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT | VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT, VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT | VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT);

		// Gaussian blur
		BloomStep(cmdbuffer,
			RenderPasses->Bloom.BlurVertical.get(),
			DescriptorSets->GetBloomVTextureSet(i),
			Framebuffers->BloomBlurLevels[i].HTextureFB.get(),
			Textures->Scene->BloomBlurLevels[i].Width,
			Textures->Scene->BloomBlurLevels[i].Height,
			pushconstants);

		PipelineBarrier()
			.AddImage(Textures->Scene->BloomBlurLevels[i].VTexture.get(), VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, VK_ACCESS_SHADER_READ_BIT, VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_COLOR_ATTACHMENT_READ_BIT)
			.AddImage(Textures->Scene->BloomBlurLevels[i].HTexture.get(), VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL, VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_COLOR_ATTACHMENT_READ_BIT, VK_ACCESS_SHADER_READ_BIT)
			.Execute(cmdbuffer, VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT | VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT, VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT | VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT);

		BloomStep(cmdbuffer,
			RenderPasses->Bloom.BlurHorizontal.get(),
			DescriptorSets->GetBloomHTextureSet(i),
			Framebuffers->BloomBlurLevels[i].VTextureFB.get(),
			Textures->Scene->BloomBlurLevels[i].Width,
			Textures->Scene->BloomBlurLevels[i].Height,
			pushconstants);

		// Linear upscale
		if (i > firstLevel)
		{
			PipelineBarrier()
				.AddImage(Textures->Scene->BloomBlurLevels[i - 1].VTexture.get(), VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, VK_ACCESS_SHADER_READ_BIT, VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_COLOR_ATTACHMENT_READ_BIT)
				.AddImage(Textures->Scene->BloomBlurLevels[i].VTexture.get(), VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL, VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_COLOR_ATTACHMENT_READ_BIT, VK_ACCESS_SHADER_READ_BIT)
				.Execute(cmdbuffer, VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT | VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT, VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT | VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT);

			BloomStep(cmdbuffer,
				RenderPasses->Bloom.Scale.get(),
				DescriptorSets->GetBloomVTextureSet(i),
				Framebuffers->BloomBlurLevels[i - 1].VTextureFB.get(),
				Textures->Scene->BloomBlurLevels[i - 1].Width,
				Textures->Scene->BloomBlurLevels[i - 1].Height,
				pushconstants);
		}
	}

	PipelineBarrier()
		.AddImage(Textures->Scene->PPImage[0].get(), VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, VK_ACCESS_SHADER_READ_BIT, VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_COLOR_ATTACHMENT_READ_BIT)
		.AddImage(Textures->Scene->BloomBlurLevels[firstLevel].VTexture.get(), VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL, VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_COLOR_ATTACHMENT_READ_BIT, VK_ACCESS_SHADER_READ_BIT)
		.Execute(cmdbuffer, VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT | VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT, VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT | VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT);

	// Add bloom back to frame post process texture:
	BloomStep(cmdbuffer,
		RenderPasses->Bloom.Combine.get(),
		DescriptorSets->GetBloomVTextureSet(firstLevel),
		Framebuffers->PPImageFB[0].get(),
		Textures->Scene->Width,
		Textures->Scene->Height,
		pushconstants);

	PipelineBarrier()
		.AddImage(Textures->Scene->PPImage[0].get(), VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL, VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_COLOR_ATTACHMENT_READ_BIT, VK_ACCESS_SHADER_READ_BIT)
		.Execute(cmdbuffer, VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT, VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT);
}

void VulkanRenderDevice::BloomStep(VulkanCommandBuffer* cmdbuffer, VulkanPipeline* pipeline, VulkanDescriptorSet* input, VulkanFramebuffer* output, int width, int height, const BloomPushConstants& pushconstants)
{
	RenderPassBegin()
		.RenderPass(pipeline != RenderPasses->Bloom.Combine.get() ? RenderPasses->Postprocess.RenderPass.get() : RenderPasses->Postprocess.RenderPassCombine.get())
		.Framebuffer(output)
		.RenderArea(0, 0, width, height)
		.AddClearColor(0.0f, 0.0f, 0.0f, 1.0f)
		.Execute(cmdbuffer);

	VkViewport viewport = {};
	viewport.width = (float)width;
	viewport.height = (float)height;
	viewport.maxDepth = 1.0f;

	VkRect2D scissor = {};
	scissor.extent.width = width;
	scissor.extent.height = height;

	cmdbuffer->setViewport(0, 1, &viewport);
	cmdbuffer->setScissor(0, 1, &scissor);
	cmdbuffer->bindPipeline(VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline);
	cmdbuffer->bindDescriptorSet(VK_PIPELINE_BIND_POINT_GRAPHICS, RenderPasses->Bloom.PipelineLayout.get(), 0, input);
	cmdbuffer->pushConstants(RenderPasses->Bloom.PipelineLayout.get(), VK_SHADER_STAGE_FRAGMENT_BIT, 0, sizeof(BloomPushConstants), &pushconstants);
	cmdbuffer->draw(6, 1, 0, 0);

	cmdbuffer->endRenderPass();
}

float VulkanRenderDevice::ComputeBlurGaussian(float n, float theta) // theta = Blur Amount
{
	return (float)((1.0f / sqrt(2 * 3.14159265359f * theta)) * expf(-(n * n) / (2.0f * theta * theta)));
}

void VulkanRenderDevice::ComputeBlurSamples(int sampleCount, float blurAmount, float* sampleWeights)
{
	sampleWeights[0] = ComputeBlurGaussian(0, blurAmount);

	float totalWeights = sampleWeights[0];

	for (int i = 0; i < sampleCount / 2; i++)
	{
		float weight = ComputeBlurGaussian(i + 1.0f, blurAmount);

		sampleWeights[i * 2 + 1] = weight;
		sampleWeights[i * 2 + 2] = weight;

		totalWeights += weight * 2;
	}

	for (int i = 0; i < sampleCount; i++)
	{
		sampleWeights[i] /= totalWeights;
	}
}

void VulkanRenderDevice::SetTaaViewProj(const mat4& currVP, const vec2& jitterUV)
{
	TaaJitterUV = jitterUV;
	auto invertMat4 = [](const mat4& m) -> mat4 {
		float inv[16];
		inv[0] = m[5]*m[10]*m[15] - m[5]*m[11]*m[14] - m[9]*m[6]*m[15] + m[9]*m[7]*m[14] + m[13]*m[6]*m[11] - m[13]*m[7]*m[10];
		inv[4] = -m[4]*m[10]*m[15] + m[4]*m[11]*m[14] + m[8]*m[6]*m[15] - m[8]*m[7]*m[14] - m[12]*m[6]*m[11] + m[12]*m[7]*m[10];
		inv[8] = m[4]*m[9]*m[15] - m[4]*m[11]*m[13] - m[8]*m[5]*m[15] + m[8]*m[7]*m[13] + m[12]*m[5]*m[11] - m[12]*m[7]*m[9];
		inv[12] = -m[4]*m[9]*m[14] + m[4]*m[10]*m[13] + m[8]*m[5]*m[14] - m[8]*m[6]*m[13] - m[12]*m[5]*m[10] + m[12]*m[6]*m[9];
		inv[1] = -m[1]*m[10]*m[15] + m[1]*m[11]*m[14] + m[9]*m[2]*m[15] - m[9]*m[3]*m[14] - m[13]*m[2]*m[11] + m[13]*m[3]*m[10];
		inv[5] = m[0]*m[10]*m[15] - m[0]*m[11]*m[14] - m[8]*m[2]*m[15] + m[8]*m[3]*m[14] + m[12]*m[2]*m[11] - m[12]*m[3]*m[10];
		inv[9] = -m[0]*m[9]*m[15] + m[0]*m[11]*m[13] + m[8]*m[1]*m[15] - m[8]*m[3]*m[13] - m[12]*m[1]*m[11] + m[12]*m[3]*m[9];
		inv[13] = m[0]*m[9]*m[14] - m[0]*m[10]*m[13] - m[8]*m[1]*m[14] + m[8]*m[2]*m[13] + m[12]*m[1]*m[10] - m[12]*m[2]*m[9];
		inv[2] = m[1]*m[6]*m[15] - m[1]*m[7]*m[14] - m[5]*m[2]*m[15] + m[5]*m[3]*m[14] + m[13]*m[2]*m[7] - m[13]*m[3]*m[6];
		inv[6] = -m[0]*m[6]*m[15] + m[0]*m[7]*m[14] + m[4]*m[2]*m[15] - m[4]*m[3]*m[14] - m[12]*m[2]*m[7] + m[12]*m[3]*m[6];
		inv[10] = m[0]*m[5]*m[15] - m[0]*m[7]*m[13] - m[4]*m[1]*m[15] + m[4]*m[3]*m[13] + m[12]*m[1]*m[7] - m[12]*m[3]*m[5];
		inv[14] = -m[0]*m[5]*m[14] + m[0]*m[6]*m[13] + m[4]*m[1]*m[14] - m[4]*m[2]*m[13] - m[12]*m[1]*m[6] + m[12]*m[2]*m[5];
		inv[3] = -m[1]*m[6]*m[11] + m[1]*m[7]*m[10] + m[5]*m[2]*m[11] - m[5]*m[3]*m[10] - m[9]*m[2]*m[7] + m[9]*m[3]*m[6];
		inv[7] = m[0]*m[6]*m[11] - m[0]*m[7]*m[10] - m[4]*m[2]*m[11] + m[4]*m[3]*m[10] + m[8]*m[2]*m[7] - m[8]*m[3]*m[6];
		inv[11] = -m[0]*m[5]*m[11] + m[0]*m[7]*m[9] + m[4]*m[1]*m[11] - m[4]*m[3]*m[9] - m[8]*m[1]*m[7] + m[8]*m[3]*m[5];
		inv[15] = m[0]*m[5]*m[10] - m[0]*m[6]*m[9] - m[4]*m[1]*m[10] + m[4]*m[2]*m[9] + m[8]*m[1]*m[6] - m[8]*m[2]*m[5];
		float det = m[0]*inv[0] + m[1]*inv[4] + m[2]*inv[8] + m[3]*inv[12];
		if (std::abs(det) < 1e-12f) return mat4::identity();
		float invDet = 1.0f / det;
		mat4 out;
		for (int i = 0; i < 16; ++i) out[i] = inv[i] * invDet;
		return out;
	};
	TaaCurrViewProj = currVP;
	TaaInvViewProj = invertMat4(currVP);
	TaaReproject = TaaHistoryValid ? (TaaPrevViewProj * TaaInvViewProj) : mat4::identity();
	TaaPrevViewProj = currVP;
}

PresentPushConstants VulkanRenderDevice::GetPresentPushConstants()
{
	PresentPushConstants pushconstants;
	pushconstants.SourceSize = vec4(1.0f / Textures->Scene->Width, 1.0f / Textures->Scene->Height, (float)Textures->Scene->Width, (float)Textures->Scene->Height);
	pushconstants.Upscale = UpscaleSGSR && ResolutionScale < 1.0f ? 1 : 0;
	pushconstants.AdaptiveSharpness = IsOrtho || pushconstants.Upscale ? 0.0f : clamp(AdaptiveSharpness, 0.0f, 1.0f);
	pushconstants.ShadowLift = IsOrtho ? 0.0f : clamp(ShadowLift, 0.0f, 0.65f);
	const int aoMode = AmbientOcclusionMode();
	pushconstants.AmbientOcclusion = aoMode * 0.20f;
	pushconstants.AmbientSamples = aoMode <= 1 ? 4 : (aoMode == 2 ? 8 : 16);
    bool underwater=UsesModernWater() && WaterSubmerged && !RuneMenu::Open.load() && commandline->GetArgInt("","--water-underwater",1)!=0;
    static const bool allowAces = commandline->GetArgInt("", "--render-aces", 1) != 0;
    static const bool allowGodRays = commandline->GetArgInt("", "--render-godrays", 1) != 0;
    static const bool allowTaa = commandline->GetArgInt("", "--render-taa", 1) != 0;
    static const int smaaMode = commandline->GetArgInt("", "--render-smaa", 1);
    static const bool allowHalfResAo = commandline->GetArgInt("", "--render-halfres-ssao", 1) != 0;
    const bool enhancedGame = !IsOrtho && !RuneMenu::Open.load() && (WorldFeatures & 512) != 0 && RuneVisualEffects::CinematicPost.load();
    pushconstants.TaaBlend = (allowTaa && RuneVisualEffects::TaaEnabled.load() && enhancedGame && TaaHistoryValid) ? (ResolutionScale < 1.0f ? 0.62f : 0.42f) : 0.0f;
    if (DescriptorSets && DescriptorSets->PresentEffectsData)
    {
        auto& fx = *DescriptorSets->PresentEffectsData;
        fx.ReprojectMatrix = TaaReproject;
        fx.InvViewProj = TaaInvViewProj;
        fx.ViewProj = TaaCurrViewProj;
        fx.CameraPosAndTime = vec4(CurrentLightingCamera, WaterViewTime);
        const bool wantVolumetric = enhancedGame && (WorldFeatures & 262144) != 0 && commandline->GetArgInt("", "--render-volumetric", 1) != 0;
        const bool wantSsgi = enhancedGame && (WorldFeatures & 524288) != 0 && commandline->GetArgInt("", "--render-ssgi", 1) != 0;
        const bool wantSsr = enhancedGame && (WorldFeatures & 1048576) != 0 && commandline->GetArgInt("", "--render-ssr", 1) != 0;
        fx.EffectStrengths = vec4(wantVolumetric ? 1.0f : 0.0f, wantSsgi ? 1.0f : 0.0f, wantSsr ? 1.0f : 0.0f, RayQuerySupported ? 1.0f : 0.0f);
        int lightCount = 0;
        if (wantVolumetric && engine && engine->Level)
        {
            struct VolCand { float score; vec3 pos; float invR2; vec3 col; };
            std::vector<VolCand> cands;
            cands.reserve(24);
            for (UActor* a : engine->Level->Actors)
            {
                if (!a || a->bDeleteMe() || a->LightType() == 0 || a->LightBrightness() <= 0) continue;
                float r = a->WorldLightRadius();
                if (r < 32.0f) continue;
                vec3 d = a->Location() - CurrentLightingCamera;
                float d2 = dot(d, d);
                if (d2 > 1800.0f * 1800.0f) continue;
                float s = (a->LightBrightness() / 255.0f) * (r / (200.0f + std::sqrt(d2)));
                vec3 col = hsbtorgb(a->LightHue(), a->LightSaturation(), a->LightBrightness());
                cands.push_back({ s, a->Location(), 1.0f / (r * r), col });
            }
            if (cands.size() > 8)
                std::partial_sort(cands.begin(), cands.begin() + 8, cands.end(), [](const VolCand& a, const VolCand& b) { return a.score > b.score; });
            lightCount = std::min<int>((int)cands.size(), 8);
            for (int i = 0; i < lightCount; ++i)
            {
                fx.LightPosRadius[i] = vec4(cands[i].pos, cands[i].invR2);
                fx.LightColorStr[i] = vec4(cands[i].col, std::min(cands[i].score * 1.15f, 1.5f));
            }
        }
        for (int i = lightCount; i < 8; ++i)
        {
            fx.LightPosRadius[i] = vec4(0.0f);
            fx.LightColorStr[i] = vec4(0.0f);
        }
        // Populate per-actor screen-space motion vectors for moving meshes (Tier 2 SGSR v2).
        int actorCount = 0;
        if (allowTaa && RuneVisualEffects::TaaEnabled.load() && !IsOrtho && !RuneMenu::Open.load() && engine && engine->Level)
        {
            std::unordered_map<UActor*, vec3> nextActorPos;
            struct MovingCand { float dist2; vec4 box; vec4 velDepth; };
            std::vector<MovingCand> moving;
            moving.reserve(24);
            for (UActor* a : engine->Level->Actors)
            {
                if (!a || a->bDeleteMe() || a->bHidden() || !a->Mesh()) continue;
                vec3 currPos = a->Location();
                nextActorPos[a] = currPos;
                auto it = PrevActorPos.find(a);
                if (it == PrevActorPos.end() || !TaaHistoryValid) continue;
                vec3 prevPos = it->second;
                vec3 d = currPos - prevPos;
                if (dot(d, d) < 0.04f) continue; // static actor
                vec4 currClip = TaaCurrViewProj * vec4(currPos, 1.0f);
                vec4 prevClip = TaaPrevViewProj * vec4(prevPos, 1.0f);
                if (currClip.w <= 8.0f || prevClip.w <= 8.0f) continue;
                vec2 currUV = vec2(currClip.x / currClip.w, currClip.y / currClip.w) * 0.5f + vec2(0.5f);
                vec2 prevUV = vec2(prevClip.x / prevClip.w, prevClip.y / prevClip.w) * 0.5f + vec2(0.5f);
                float rad = std::max(a->CollisionRadius(), 24.0f) * 1.35f;
                float ht = std::max(a->CollisionHeight(), 36.0f) * 1.25f;
                float halfU = std::clamp((rad * 1.35f) / std::max(currClip.w, 16.0f), 0.02f, 0.45f);
                float halfV = std::clamp((ht * 1.35f) / std::max(currClip.w, 16.0f), 0.03f, 0.55f);
                vec4 box(currUV.x - halfU, currUV.y - halfV, currUV.x + halfU, currUV.y + halfV);
                if (box.z < 0.0f || box.x > 1.0f || box.w < 0.0f || box.y > 1.0f) continue;
                float dMin = std::max(1.0f, currClip.w - rad * 1.8f);
                float dMax = currClip.w + rad * 1.8f;
                vec3 camD = currPos - CurrentLightingCamera;
                moving.push_back({ dot(camD, camD), box, vec4(prevUV.x - currUV.x, prevUV.y - currUV.y, dMin, dMax) });
            }
            PrevActorPos.swap(nextActorPos);
            if (moving.size() > 16)
                std::partial_sort(moving.begin(), moving.begin() + 16, moving.end(), [](const MovingCand& a, const MovingCand& b) { return a.dist2 < b.dist2; });
            actorCount = std::min<int>((int)moving.size(), 16);
            for (int i = 0; i < actorCount; ++i)
            {
                fx.ActorBox[i] = moving[i].box;
                fx.ActorVelDepth[i] = moving[i].velDepth;
            }
        }
        else if (!TaaHistoryValid)
        {
            PrevActorPos.clear();
        }
        fx.JitterAndMeta = vec4(TaaJitterUV.x, TaaJitterUV.y, (float)actorCount, TaaHistoryValid ? 1.0f : 0.0f);
        for (int i = actorCount; i < 16; ++i)
        {
            fx.ActorBox[i] = vec4(0.0f);
            fx.ActorVelDepth[i] = vec4(0.0f);
        }
        fx.SunDirColor = (wantVolumetric && OutdoorSkyVisible) ? vec4(normalize(vec3(0.35f, -0.45f, 0.82f)), 0.85f) : vec4(0.0f);
    }
    const bool wantSmaa = !IsOrtho && !RuneMenu::Open.load() && pushconstants.TaaBlend <= 0.001f &&
        (smaaMode >= 2 || (smaaMode == 1 && Textures->Scene && Textures->Scene->SceneSamples == VK_SAMPLE_COUNT_1_BIT));
    pushconstants.SmaaStrength = wantSmaa ? 1.0f : 0.0f;
    pushconstants.HalfResAo = (allowHalfResAo && pushconstants.AmbientOcclusion > 0.0f) ? 1 : 0;
    const float acesStrength = (allowAces && enhancedGame) ? 0.72f : 0.0f;
    float sunU = 0.5f, sunV = 0.18f;
    float sunVisibility = 1.0f;
    if (allowGodRays && enhancedGame && CurrentFrame && RProjZ > 0.001f && Aspect > 0.001f)
    {
        // Project outdoor sun/sky direction into screen UV so god rays track camera orientation.
        vec3 sunWorldDir = normalize(vec3(0.35f, -0.45f, 0.82f));
        vec3 sunView = (CurrentFrame->WorldToView * vec4(sunWorldDir, 0.0f)).xyz();
        if (sunView.z > 0.05f)
        {
            sunU = clamp(0.5f + (sunView.x / sunView.z) / (2.0f * RProjZ), -0.35f, 1.35f);
            sunV = clamp(0.5f - (sunView.y / sunView.z) / (2.0f * Aspect * RProjZ), -0.35f, 1.35f);
            sunVisibility = clamp((sunView.z - 0.05f) / 0.40f, 0.35f, 1.0f);
        }
        else
        {
            sunVisibility = 0.35f;
        }
    }
    pushconstants.TextureRow0.w = sunU;
    pushconstants.TextureRow1.w = sunV;
    const float godRaysStrength = (allowGodRays && enhancedGame) ? (0.35f * sunVisibility) : 0.0f;
    pushconstants.Underwater=vec4(WaterViewTime,underwater?1.0f:0.0f,acesStrength,godRaysStrength);
	pushconstants.HdrScale = 0.8f + HdrScale * (3.0f / 255.0f);
	if (IsOrtho)
	{
		pushconstants.GammaCorrection = { 1.0f };
		pushconstants.Contrast = 1.0f;
		pushconstants.Saturation = 1.0f;
		pushconstants.Brightness = 0.0f;
	}
	else
	{
		float brightness = clamp(Brightness * 2.0f, 0.05f, 2.99f);

		if (GammaMode == 0)
		{
			float invGammaRed = 1.0f / std::max(brightness + GammaOffset + GammaOffsetRed, 0.001f);
			float invGammaGreen = 1.0f / std::max(brightness + GammaOffset + GammaOffsetGreen, 0.001f);
			float invGammaBlue = 1.0f / std::max(brightness + GammaOffset + GammaOffsetBlue, 0.001f);
			pushconstants.GammaCorrection = vec4(invGammaRed, invGammaGreen, invGammaBlue, 0.0f);
		}
		else
		{
			float invGammaRed = (GammaOffset + GammaOffsetRed + 2.0f) > 0.0f ? 1.0f / (GammaOffset + GammaOffsetRed + 1.0f) : 1.0f;
			float invGammaGreen = (GammaOffset + GammaOffsetGreen + 2.0f) > 0.0f ? 1.0f / (GammaOffset + GammaOffsetGreen + 1.0f) : 1.0f;
			float invGammaBlue = (GammaOffset + GammaOffsetBlue + 2.0f) > 0.0f ? 1.0f / (GammaOffset + GammaOffsetBlue + 1.0f) : 1.0f;
			pushconstants.GammaCorrection = vec4(invGammaRed, invGammaGreen, invGammaBlue, brightness);
		}

		// pushconstants.Contrast = clamp(Contrast, 0.1f, 3.f);
		if (Contrast >= 128)
		{
			pushconstants.Contrast = 1.0f + (Contrast - 128) / 127.0f * 3.0f;
		}
		else
		{
			pushconstants.Contrast = std::max(Contrast / 128.0f, 0.1f);
		}

		// pushconstants.Saturation = clamp(Saturation, -1.0f, 1.0f);
		pushconstants.Saturation = 1.0f - 2.0f * (255 - Saturation) / 255.0f;

		if (VisualEnhanced)
		{
			pushconstants.Contrast *= 1.035f;
			pushconstants.Saturation *= 0.97f;
		}

		// pushconstants.Brightness = clamp(LinearBrightness, -1.8f, 1.8f);
		if (LinearBrightness >= 128)
		{
			pushconstants.Brightness = (LinearBrightness - 128) / 127.0f * 1.8f;
		}
		else
		{
			pushconstants.Brightness = (128 - LinearBrightness) / 128.0f * -1.8f;
		}
	}
	return pushconstants;
}

void VulkanRenderDevice::RenderHalfResSsao(const PresentPushConstants& pushconstants)
{
	if (pushconstants.AmbientOcclusion <= 0.0f || pushconstants.HalfResAo == 0 || !Textures->Scene || !Textures->Scene->AoImage || !Framebuffers->AoFB)
		return;

	auto cmdbuffer = Commands->GetDrawCommands();
	const int aoW = Textures->Scene->AoWidth;
	const int aoH = Textures->Scene->AoHeight;

	PipelineBarrier()
		.AddImage(Textures->Scene->AoImage.get(), VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, VK_ACCESS_SHADER_READ_BIT, VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_COLOR_ATTACHMENT_READ_BIT)
		.Execute(cmdbuffer, VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT, VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT);

	RenderPassBegin()
		.RenderPass(RenderPasses->Postprocess.RenderPass.get())
		.Framebuffer(Framebuffers->AoFB.get())
		.RenderArea(0, 0, aoW, aoH)
		.AddClearColor(1.0f, 65000.0f, 0.0f, 1.0f)
		.Execute(cmdbuffer);

	VkViewport vp = {};
	vp.width = (float)aoW;
	vp.height = (float)aoH;
	vp.maxDepth = 1.0f;
	VkRect2D sc = {};
	sc.extent.width = aoW;
	sc.extent.height = aoH;

	const int msIdx = Textures->Scene->SceneSamples > VK_SAMPLE_COUNT_1_BIT ? 1 : 0;
	cmdbuffer->setViewport(0, 1, &vp);
	cmdbuffer->setScissor(0, 1, &sc);
	cmdbuffer->bindPipeline(VK_PIPELINE_BIND_POINT_GRAPHICS, RenderPasses->Ssao.Pipeline[msIdx].get());
	cmdbuffer->bindDescriptorSet(VK_PIPELINE_BIND_POINT_GRAPHICS, RenderPasses->Ssao.PipelineLayout.get(), 0, DescriptorSets->GetSsaoSet());
	cmdbuffer->pushConstants(RenderPasses->Ssao.PipelineLayout.get(), VK_SHADER_STAGE_FRAGMENT_BIT, 0, sizeof(PresentPushConstants), &pushconstants);
	cmdbuffer->draw(6, 1, 0, 0);
	cmdbuffer->endRenderPass();

	PipelineBarrier()
		.AddImage(Textures->Scene->AoImage.get(), VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL, VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_COLOR_ATTACHMENT_READ_BIT, VK_ACCESS_SHADER_READ_BIT)
		.Execute(cmdbuffer, VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT, VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT);
}

void VulkanRenderDevice::DrawPresentTexture(int width, int height)
{
    Commands->SetProfilePass(CommandBufferManager::GpuPass::Present);
	int vpWidth = Viewport->GetNativePixelWidth();
	int vpHeight = Viewport->GetNativePixelHeight();

	PresentPushConstants pushconstants = GetPresentPushConstants();
	RenderHalfResSsao(pushconstants);
	int sourceWidth = vpWidth;
	int sourceHeight = vpHeight;
#ifdef __ANDROID__
	// The scene and HUD stay upright; only the final full-screen sample is
	// rotated into the natural-orientation swapchain image.
	auto transform = Commands->SwapChain->Transform();
	const float savedSunU = pushconstants.TextureRow0.w;
	const float savedSunV = pushconstants.TextureRow1.w;
	if (transform == VK_SURFACE_TRANSFORM_ROTATE_90_BIT_KHR)
	{
		pushconstants.TextureRow0 = vec4(0, 1, 0, savedSunU);
		pushconstants.TextureRow1 = vec4(-1, 0, 1, savedSunV);
		std::swap(sourceWidth, sourceHeight);
	}
	else if (transform == VK_SURFACE_TRANSFORM_ROTATE_180_BIT_KHR)
	{
		pushconstants.TextureRow0 = vec4(-1, 0, 1, savedSunU);
		pushconstants.TextureRow1 = vec4(0, -1, 1, savedSunV);
	}
	else if (transform == VK_SURFACE_TRANSFORM_ROTATE_270_BIT_KHR)
	{
		pushconstants.TextureRow0 = vec4(0, -1, 1, savedSunU);
		pushconstants.TextureRow1 = vec4(1, 0, 0, savedSunV);
		std::swap(sourceWidth, sourceHeight);
	}
#endif

	bool ActiveHdr = (Commands->SwapChain->Format().colorSpace == VK_COLOR_SPACE_EXTENDED_SRGB_LINEAR_EXT) ? 1 : 0;

	// Select present shader based on what the user is actually using
	int presentShader = 0;
	if (ActiveHdr) presentShader |= 1;
	if (GammaMode == 1) presentShader |= 2;
	if (pushconstants.Brightness != 0.0f || pushconstants.Contrast != 1.0f || pushconstants.Saturation != 1.0f) presentShader |= (clamp(GrayFormula, 0, 2) + 1) << 2;

	float scale = std::min(width / (float)sourceWidth, height / (float)sourceHeight);
	int letterboxWidth = (int)std::round(sourceWidth * scale);
	int letterboxHeight = (int)std::round(sourceHeight * scale);
	int letterboxX = (width - letterboxWidth) / 2;
	int letterboxY = (height - letterboxHeight) / 2;

	VkViewport viewport = {};
	viewport.x = (float)letterboxX;
	viewport.y = (float)letterboxY;
	viewport.width = (float)letterboxWidth;
	viewport.height = (float)letterboxHeight;
	viewport.minDepth = 0.0f;
	viewport.maxDepth = 1.0f;

	VkRect2D scissor = {};
	scissor.offset.x = letterboxX;
	scissor.offset.y = letterboxY;
	scissor.extent.width = letterboxWidth;
	scissor.extent.height = letterboxHeight;

	auto cmdbuffer = Commands->GetDrawCommands();

	static const bool allowTaa = commandline->GetArgInt("", "--render-taa", 1) != 0;
	bool useHexagonNpu = false;
	if (HexagonNpu && !IsOrtho && !RuneMenu::Open.load() && Textures->Scene &&
		HexagonNpu->EnsureReady(Textures->Scene->Width, Textures->Scene->Height, Commands->SwapChain->Width(), Commands->SwapChain->Height()))
	{
		const int writeSlot = NpuFrameIndex % 3;
		const int readSlot = (NpuFrameIndex + 1) % 3; // (N - 2) % 3
		HexagonNpu->RecordPrepass(cmdbuffer, Textures->Scene->PPImage[0].get(), Textures->Scene->PPImageView[0].get(), writeSlot);
		if (HexagonNpu->HasCompletedOutput())
		{
			HexagonNpu->RecordPostpass(cmdbuffer, readSlot);
			HexagonNpu->SetPendingFrameSlots(writeSlot, readSlot);
			pushconstants.TaaBlend = -0.30f; // Full-res post-NPU RCAS sharpening (0.30)
			pushconstants.Upscale = 0;
			useHexagonNpu = true;
		}
		else
		{
			HexagonNpu->SetPendingFrameSlots(writeSlot, -1);
		}
		NpuFrameIndex++;
	}
	else if (HexagonNpu)
	{
		HexagonNpu->SetPendingFrameSlots(-1, -1);
	}

	const bool useSgsr2 = !useHexagonNpu && allowTaa && RuneVisualEffects::TaaEnabled.load() && !IsOrtho && !RuneMenu::Open.load()
		&& Textures->Scene && Textures->Scene->SgsrHistory[0] && Textures->Scene->SgsrHistory[1]
		&& Framebuffers->SgsrHistoryFB[0] && RenderPasses->Sgsr2.Pipeline[0];

	int activeSgsrSlot = SgsrPingPong & 1;
	if (useSgsr2)
	{
		auto* dstHistory = Textures->Scene->SgsrHistory[activeSgsrSlot].get();
		PipelineBarrier()
			.AddImage(dstHistory, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, VK_ACCESS_SHADER_READ_BIT, VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT)
			.Execute(cmdbuffer, VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT, VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT);

		VkViewport sgsrVp = {};
		sgsrVp.x = 0.0f;
		sgsrVp.y = 0.0f;
		sgsrVp.width = (float)Textures->Scene->SgsrWidth;
		sgsrVp.height = (float)Textures->Scene->SgsrHeight;
		sgsrVp.minDepth = 0.0f;
		sgsrVp.maxDepth = 1.0f;
		VkRect2D sgsrScissor = {};
		sgsrScissor.extent.width = Textures->Scene->SgsrWidth;
		sgsrScissor.extent.height = Textures->Scene->SgsrHeight;

		PresentPushConstants sgsrPC = pushconstants;
		sgsrPC.TaaBlend = ResolutionScale < 1.0f ? 0.80f : 0.62f;

		RenderPassBegin()
			.RenderPass(RenderPasses->Postprocess.RenderPass.get())
			.Framebuffer(Framebuffers->SgsrHistoryFB[activeSgsrSlot].get())
			.RenderArea(0, 0, Textures->Scene->SgsrWidth, Textures->Scene->SgsrHeight)
			.AddClearColor(0.0f, 0.0f, 0.0f, 0.0f)
			.Execute(cmdbuffer);
		cmdbuffer->setViewport(0, 1, &sgsrVp);
		cmdbuffer->setScissor(0, 1, &sgsrScissor);
		cmdbuffer->bindPipeline(VK_PIPELINE_BIND_POINT_GRAPHICS, RenderPasses->Sgsr2.Pipeline[Textures->Scene->SceneSamples > VK_SAMPLE_COUNT_1_BIT ? 1 : 0].get());
		cmdbuffer->bindDescriptorSet(VK_PIPELINE_BIND_POINT_GRAPHICS, RenderPasses->Present.PipelineLayout.get(), 0, DescriptorSets->GetSgsr2ResolveSet(activeSgsrSlot));
		cmdbuffer->pushConstants(RenderPasses->Present.PipelineLayout.get(), VK_SHADER_STAGE_FRAGMENT_BIT, 0, sizeof(PresentPushConstants), &sgsrPC);
		cmdbuffer->draw(6, 1, 0, 0);
		cmdbuffer->endRenderPass();

		PipelineBarrier()
			.AddImage(dstHistory, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL, VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT, VK_ACCESS_SHADER_READ_BIT)
			.Execute(cmdbuffer, VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT, VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT);

		// Signal Present.frag to apply full-res post-temporal RCAS sharpening (0.32) on SgsrHistory.
		pushconstants.TaaBlend = -0.32f;
		pushconstants.Upscale = 0;
	}

	PipelineBarrier()
		.AddImage(Commands->SwapChain->GetImage(Commands->PresentImageIndex), VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, 0, VK_ACCESS_COLOR_ATTACHMENT_READ_BIT | VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT)
		.Execute(cmdbuffer, VK_PIPELINE_STAGE_ALL_COMMANDS_BIT, VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT);

	RenderPassBegin()
		.RenderPass(RenderPasses->Present.RenderPass.get())
		.Framebuffer(Framebuffers->GetSwapChainFramebuffer())
		.RenderArea(0, 0, Commands->SwapChain->Width(), Commands->SwapChain->Height())
		.AddClearColor(0.0f, 0.0f, 0.0f, 1.0f)
		.Execute(cmdbuffer);
	cmdbuffer->setViewport(0, 1, &viewport);
	cmdbuffer->setScissor(0, 1, &scissor);
	cmdbuffer->bindPipeline(VK_PIPELINE_BIND_POINT_GRAPHICS, RenderPasses->Present.Pipeline[presentShader + (pushconstants.AmbientOcclusion > 0.0f ? (Textures->Scene->SceneSamples > VK_SAMPLE_COUNT_1_BIT ? 32 : 16) : 0)].get());
	VulkanDescriptorSet* presentDesc = useHexagonNpu ? HexagonNpu->GetPresentDescriptorSet()
		: (useSgsr2 ? DescriptorSets->GetSgsr2PresentSet(activeSgsrSlot) : DescriptorSets->GetPresentSet());
	cmdbuffer->bindDescriptorSet(VK_PIPELINE_BIND_POINT_GRAPHICS, RenderPasses->Present.PipelineLayout.get(), 0, presentDesc);
	cmdbuffer->pushConstants(RenderPasses->Present.PipelineLayout.get(), VK_SHADER_STAGE_FRAGMENT_BIT, 0, sizeof(PresentPushConstants), &pushconstants);
	cmdbuffer->draw(6, 1, 0, 0);
	cmdbuffer->endRenderPass();

	PipelineBarrier()
		.AddImage(Commands->SwapChain->GetImage(Commands->PresentImageIndex), VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, VK_IMAGE_LAYOUT_PRESENT_SRC_KHR, VK_ACCESS_COLOR_ATTACHMENT_READ_BIT | VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT, 0)
		.Execute(cmdbuffer, VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT, VK_PIPELINE_STAGE_ALL_COMMANDS_BIT);

	if (useSgsr2)
	{
		TaaHistoryValid = true;
		SgsrPingPong ^= 1;
	}
	else
	{
		TaaHistoryValid = false;
	}
}

#include "VulkanValidationProbe.h"
#include "ShadowBudgetProbe.h"

#include "LightShadowPass.h"
#include "WaterReflectionPass.h"
