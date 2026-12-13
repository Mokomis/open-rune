
#include "Precomp.h"
#include "SceneTextures.h"
#include "VulkanRenderDevice.h"
#include "Utils/CommandLine.h"
#include <surrealgpu/vulkanbuilders.h>
#include <surrealgpu/vulkanswapchain.h>

SceneTextures::SceneTextures(VulkanRenderDevice* renderer, int width, int height, int multisample) : Width(width), Height(height), Multisample(multisample)
{
	SceneSamples = GetBestSampleCount(renderer->Device.get(), multisample);

	// ColorBuffer must remain backed by device memory because multi-segment passes
	// (Crest water capture, portals, shadows) end and resume the scene pass with
	// LOAD_OP_LOAD. Final-pass store discard (SceneStoreMode=1) still avoids the
	// final writeback on tile GPUs without losing mid-frame contents.
	ColorBuffer = ImageBuilder()
		.Size(width, height)
		.Samples(SceneSamples)
		.Format(renderer->SceneColorFormat)
		.Usage(VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT)
		.DebugName("colorBuffer")
		.Create(renderer->Device.get());

	ColorBufferView = ImageViewBuilder()
		.Image(ColorBuffer.get(), renderer->SceneColorFormat, VK_IMAGE_ASPECT_COLOR_BIT)
		.DebugName("colorBufferView")
		.Create(renderer->Device.get());

#ifdef __ANDROID__
	if (renderer->OmitUnusedHitEnabled())
	{
		HitBuffer = ImageBuilder()
			.Size(width, height)
			.Samples(SceneSamples)
			.Format(VK_FORMAT_R32_UINT)
			.Usage(VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_TRANSIENT_ATTACHMENT_BIT, VMA_MEMORY_USAGE_GPU_LAZILY_ALLOCATED)
			.DebugName("hitBuffer")
			.TryCreate(renderer->Device.get());
	}
#endif
	if (!HitBuffer)
	{
		HitBuffer = ImageBuilder()
			.Size(width, height)
			.Samples(SceneSamples)
			.Format(VK_FORMAT_R32_UINT)
			.Usage(VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT)
			.DebugName("hitBuffer")
			.Create(renderer->Device.get());
	}

	HitBufferView = ImageViewBuilder()
		.Image(HitBuffer.get(), VK_FORMAT_R32_UINT, VK_IMAGE_ASPECT_COLOR_BIT)
		.DebugName("hitBufferView")
		.Create(renderer->Device.get());

	DepthBuffer = ImageBuilder()
		.Size(width, height)
		.Samples(SceneSamples)
		.Format(VK_FORMAT_D32_SFLOAT)
		.Usage(VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT)
		.DebugName("depthBuffer")
		.Create(renderer->Device.get());

	DepthBufferView = ImageViewBuilder()
		.Image(DepthBuffer.get(), VK_FORMAT_D32_SFLOAT, VK_IMAGE_ASPECT_DEPTH_BIT)
		.DebugName("depthBufferView")
		.Create(renderer->Device.get());

	for (int i = 0; i < 2; i++)
	{
		PPImage[i] = ImageBuilder()
			.Size(width, height)
			.Samples(VK_SAMPLE_COUNT_1_BIT)
			.Format(renderer->SceneColorFormat)
			.Usage(VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT)
			.DebugName("ppImage")
			.Create(renderer->Device.get());

		PPImageView[i] = ImageViewBuilder()
			.Image(PPImage[i].get(), renderer->SceneColorFormat, VK_IMAGE_ASPECT_COLOR_BIT)
			.DebugName("ppImageView")
			.Create(renderer->Device.get());
	}

	PPHitBuffer = ImageBuilder()
		.Size(width, height)
		.Samples(VK_SAMPLE_COUNT_1_BIT)
		.Format(VK_FORMAT_R32_UINT)
		.Usage(VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT)
		.DebugName("ppHitBuffer")
		.Create(renderer->Device.get());

	StagingHitBuffer = BufferBuilder()
		.Usage(VK_BUFFER_USAGE_TRANSFER_DST_BIT, VMA_MEMORY_USAGE_GPU_TO_CPU)
		.Size(width * height * sizeof(uint32_t))
		.DebugName("stagingHitBuffer")
		.Create(renderer->Device.get());

	AoWidth = std::max(1, (width + 1) / 2);
	AoHeight = std::max(1, (height + 1) / 2);
	AoImage = ImageBuilder()
		.Size(AoWidth, AoHeight)
		.Samples(VK_SAMPLE_COUNT_1_BIT)
		.Format(renderer->SceneColorFormat)
		.Usage(VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT)
		.DebugName("aoImage")
		.Create(renderer->Device.get());

	AoImageView = ImageViewBuilder()
		.Image(AoImage.get(), renderer->SceneColorFormat, VK_IMAGE_ASPECT_COLOR_BIT)
		.DebugName("aoImageView")
		.Create(renderer->Device.get());

	int bloomWidth = width;
	int bloomHeight = height;
	for (int level = 0; level < NumBloomLevels; level++)
	{
		bloomWidth = (bloomWidth + 1) / 2;
		bloomHeight = (bloomHeight + 1) / 2;

		BloomBlurLevels[level].Width = bloomWidth;
		BloomBlurLevels[level].Height = bloomHeight;

		BloomBlurLevels[level].VTexture = ImageBuilder()
			.Size(bloomWidth, bloomHeight)
			.Samples(VK_SAMPLE_COUNT_1_BIT)
			.Format(renderer->SceneColorFormat)
			.Usage(VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT)
			.DebugName("BloomVTexture")
			.Create(renderer->Device.get());

		BloomBlurLevels[level].HTexture = ImageBuilder()
			.Size(bloomWidth, bloomHeight)
			.Samples(VK_SAMPLE_COUNT_1_BIT)
			.Format(renderer->SceneColorFormat)
			.Usage(VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT)
			.DebugName("BloomHTexture")
			.Create(renderer->Device.get());

		BloomBlurLevels[level].VTextureView = ImageViewBuilder()
			.Image(BloomBlurLevels[level].VTexture.get(), renderer->SceneColorFormat, VK_IMAGE_ASPECT_COLOR_BIT)
			.DebugName("BloomVTextureView")
			.Create(renderer->Device.get());

		BloomBlurLevels[level].HTextureView = ImageViewBuilder()
			.Image(BloomBlurLevels[level].HTexture.get(), renderer->SceneColorFormat, VK_IMAGE_ASPECT_COLOR_BIT)
			.DebugName("BloomHTextureView")
			.Create(renderer->Device.get());
	}

	// Full-resolution SGSR v2 temporal history ping-pong (RGB = HDR color, A = linear depth)
	float invScale = (renderer->ResolutionScale > 0.05f && renderer->ResolutionScale < 1.0f) ? (1.0f / renderer->ResolutionScale) : 1.0f;
	int swapW = (renderer->Commands && renderer->Commands->SwapChain && renderer->Commands->SwapChain->Width() > 0)
		? renderer->Commands->SwapChain->Width() : (int)std::lround(width * invScale);
	int swapH = (renderer->Commands && renderer->Commands->SwapChain && renderer->Commands->SwapChain->Height() > 0)
		? renderer->Commands->SwapChain->Height() : (int)std::lround(height * invScale);
	SgsrWidth = std::max(width, swapW);
	SgsrHeight = std::max(height, swapH);
	for (int i = 0; i < 2; i++)
	{
		SgsrHistory[i] = ImageBuilder()
			.Size(SgsrWidth, SgsrHeight)
			.Samples(VK_SAMPLE_COUNT_1_BIT)
			.Format(renderer->SceneColorFormat)
			.Usage(VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT)
			.DebugName(i == 0 ? "SgsrHistory0" : "SgsrHistory1")
			.Create(renderer->Device.get());

		SgsrHistoryView[i] = ImageViewBuilder()
			.Image(SgsrHistory[i].get(), renderer->SceneColorFormat, VK_IMAGE_ASPECT_COLOR_BIT)
			.DebugName(i == 0 ? "SgsrHistoryView0" : "SgsrHistoryView1")
			.Create(renderer->Device.get());
	}

	PipelineBarrier barrier;

	barrier.AddImage(
		ColorBuffer.get(),
		VK_IMAGE_LAYOUT_UNDEFINED,
		VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
		0,
		VK_ACCESS_COLOR_ATTACHMENT_READ_BIT | VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT,
		VK_IMAGE_ASPECT_COLOR_BIT);

	barrier.AddImage(
		HitBuffer.get(),
		VK_IMAGE_LAYOUT_UNDEFINED,
		VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
		0,
		VK_ACCESS_COLOR_ATTACHMENT_READ_BIT | VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT,
		VK_IMAGE_ASPECT_COLOR_BIT);

	barrier.AddImage(
		DepthBuffer.get(),
		VK_IMAGE_LAYOUT_UNDEFINED,
		VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL,
		0,
		VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_READ_BIT | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT,
		VK_IMAGE_ASPECT_DEPTH_BIT);

	for (int level = 0; level < NumBloomLevels; level++)
	{
		barrier.AddImage(
			BloomBlurLevels[level].VTexture.get(),
			VK_IMAGE_LAYOUT_UNDEFINED,
			VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
			0,
			VK_ACCESS_COLOR_ATTACHMENT_READ_BIT | VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT,
			VK_IMAGE_ASPECT_COLOR_BIT);
		barrier.AddImage(
			BloomBlurLevels[level].HTexture.get(),
			VK_IMAGE_LAYOUT_UNDEFINED,
			VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
			0,
			VK_ACCESS_COLOR_ATTACHMENT_READ_BIT | VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT,
			VK_IMAGE_ASPECT_COLOR_BIT);
	}

	barrier.AddImage(
		PPImage[1].get(),
		VK_IMAGE_LAYOUT_UNDEFINED,
		VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,
		0,
		VK_ACCESS_SHADER_READ_BIT,
		VK_IMAGE_ASPECT_COLOR_BIT);

	barrier.AddImage(
		AoImage.get(),
		VK_IMAGE_LAYOUT_UNDEFINED,
		VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,
		0,
		VK_ACCESS_SHADER_READ_BIT,
		VK_IMAGE_ASPECT_COLOR_BIT);

	for (int i = 0; i < 2; i++)
	{
		barrier.AddImage(
			SgsrHistory[i].get(),
			VK_IMAGE_LAYOUT_UNDEFINED,
			VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,
			0,
			VK_ACCESS_SHADER_READ_BIT,
			VK_IMAGE_ASPECT_COLOR_BIT);
	}

	barrier.Execute(
		renderer->Commands->GetDrawCommands(),
		VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT,
		VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT | VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT);
	renderer->TaaHistoryValid = false;
}

SceneTextures::~SceneTextures()
{
}

VkSampleCountFlagBits SceneTextures::GetBestSampleCount(VulkanDevice* device, int multisample)
{
	const auto& limits = device->PhysicalDevice.Properties.Properties.limits;
	int requestedSamples = clamp(multisample, 1, 64);
	VkSampleCountFlags deviceSampleCounts = limits.sampledImageColorSampleCounts & limits.sampledImageDepthSampleCounts & limits.sampledImageStencilSampleCounts & limits.sampledImageIntegerSampleCounts;

	// The device-wide integer limit can be optimistic: Metal on the tvOS/iOS simulator GPU has
	// no multisampled R32Uint, which the scene pass uses for its hit buffer. Ask for that format.
	VkImageFormatProperties hitFormat = {};
	if (vkGetPhysicalDeviceImageFormatProperties(device->PhysicalDevice.Device, VK_FORMAT_R32_UINT, VK_IMAGE_TYPE_2D, VK_IMAGE_TILING_OPTIMAL,
		VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT, 0, &hitFormat) == VK_SUCCESS)
	{
		deviceSampleCounts &= hitFormat.sampleCounts;
	}

	int samples = 1;
	VkSampleCountFlags bit = VK_SAMPLE_COUNT_1_BIT;
	VkSampleCountFlags best = bit;
	while (samples <= requestedSamples)
	{
		if (deviceSampleCounts & bit)
		{
			best = bit;
		}
		samples <<= 1;
		bit <<= 1;
	}

	return (VkSampleCountFlagBits)best;
}
