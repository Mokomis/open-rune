#pragma once

// Opt-in GPU regression. Uses the production draw, continuation, hit-readback
// and screenshot paths at the current native resolution and sample count.
bool VulkanRenderDevice::Exec(std::string Cmd, OutputDevice& Ar)
{
	if (Cmd != "RuneVulkanProbe") return false;
	RunValidationProbe();
	return true;
}

void VulkanRenderDevice::RunValidationProbe()
{
	if (IsLocked || GetSettingsMultisample() != 4 || ResolutionScale != 1.0f)
		throw std::runtime_error("Vulkan probe requires an unlocked native 4x renderer");
	const bool savedEnhanced = VisualEnhanced, savedBloom = Bloom;
	const bool savedGamma = GammaCorrectScreenshots;
	const bool savedResolve = InPassResolve;
	const float savedSharpness = AdaptiveSharpness, savedShadowLift = ShadowLift, savedAnisotropy = TextureAnisotropy;
	AdaptiveSharpness = ShadowLift = 0.0f;
	const int savedHitX = HitX, savedHitY = HitY, savedHitWidth = HitWidth, savedHitHeight = HitHeight;
	const int w = GetRenderWidth(), h = GetRenderHeight();
	SceneNode frame = {};
	frame.X = w; frame.Y = h; frame.FX = (float)w; frame.FY = (float)h;
	frame.FX2 = w * 0.5f; frame.FY2 = h * 0.5f; frame.FovAngle = 90.0f;
	frame.ObjectToWorld = frame.WorldToView = mat4::identity();
	Bloom = false;
	GammaCorrectScreenshots = false;
	std::vector<TextureColor> baseline((size_t)w * h), pixels(baseline.size());
	auto require = [](bool ok, const char* message)
	{
		if (!ok) throw std::runtime_error(std::string("Vulkan probe: ") + message);
	};
	auto rect = [&](float x0, float x1, float z, vec4 color, bool alpha, float coverage = -1.0f)
	{
		SetPipeline(RenderPasses->GetPipeline(alpha ? PF_Highlighted : PF_Occlude));
		auto binds = GetTextureIndexes(0, nullptr);
		auto alloc = ReserveVertices(4, 6);
		require(alloc.vptr != nullptr, "vertex allocation");
		const vec3 positions[] = {{x0,-0.8f,z},{x1,-0.8f,z},{x1,0.8f,z},{x0,0.8f,z}};
		for (int i = 0; i < 4; i++)
			alloc.vptr[i] = {coverage >= 0 ? 256u : 0u, positions[i], vec2(0.0f), vec2(0.0f), vec2(0.0f), vec2(coverage, 0.0f), color, binds};
		const uint32_t indices[] = {0,1,2,0,2,3};
		for (int i = 0; i < 6; i++) alloc.iptr[i] = alloc.vpos + indices[i];
		UseVertices(4, 6);
	};
	for (int enhanced = 0; enhanced < 2; enhanced++)
	{
		VisualEnhanced = enhanced != 0;
		for (int resolveCase = 0; resolveCase < (savedResolve ? 2 : 1); resolveCase++)
		{
			InPassResolve = resolveCase != 0;
			// Recreate the same native 4x targets to test compatibility/lifetime
			// and compare in-pass resolve directly with external resolve pixels.
			Commands->WaitForPending();
			Framebuffers->DestroySceneFramebuffer();
			Textures->Scene.reset();
			for (int split = 0; split < 3; split++)
			{
				// Test normal frames, then hits before/after continuation and a miss.
				for (int hitCase = 0; hitCase < 4; hitCase++)
				{
					uint8_t hitResult = 0; int hitSize = 0;
					HitX = hitCase == 1 ? w / 4 : hitCase == 2 ? w * 3 / 4 : 2;
					HitY = hitCase == 3 ? 2 : h / 2; HitWidth = HitHeight = 4;
					Lock(vec4(0.5f), vec4(0.0f), vec4(0.0f), hitCase ? &hitResult : nullptr, hitCase ? &hitSize : nullptr);
					require(Textures->Scene->SceneSamples == VK_SAMPLE_COUNT_4_BIT, "actual sample count");
					SetSceneNode(&frame);
					pushconstants.objectToProjection = mat4::identity();
					pushconstants.objectToView = mat4::identity();
					pushconstants.nearClip = vec4(0,0,0,1);
					uint8_t token = 7;
					PushHit(&token, 1);
					rect(-0.8f, 0.0f, 0.2f, vec4(1,0,0,1), false);
					PopHit(1, false);
					if (split == 1) FlushDrawBatchAndWait();
					if (split == 2) Flush(false);
					token = 9; PushHit(&token, 1);
					rect(-0.8f, 0.0f, 0.7f, vec4(0,0,1,1), false); // Must remain occluded.
					PopHit(1, false);
					token = 11; PushHit(&token, 1);
					rect(0.0f, 0.8f, 0.4f, vec4(0,1,0,1), false);
					PopHit(1, false);
					rect(-0.2f, 0.2f, 0.1f, vec4(0,0,0.5f,0.5f), true);
					Unlock(false);
					if (hitCase)
						require(hitCase == 3 ? hitSize == 0 : hitSize == 1 && hitResult == (hitCase == 1 ? 7 : 11), "hit rectangle/result");
					ReadPixels(pixels.data());
					if (!enhanced)
					{
						const auto red = pixels[(size_t)(h / 2) * w + w / 4];
						const auto green = pixels[(size_t)(h / 2) * w + w * 3 / 4];
						const auto blend = pixels[(size_t)(h / 2) * w + w * 9 / 20];
						require(red.R > 250 && red.G < 2 && red.B < 2, "preserved color/depth before continuation");
						require(green.G > 250 && green.R < 2 && green.B < 2, "draw after continuation");
						require(blend.R > 120 && blend.R < 135 && blend.B > 120 && blend.B < 135, "translucent overlap");
					}
					if (!resolveCase && !split && !hitCase) baseline = pixels;
					else
					{
						for (size_t i = 0; i < pixels.size(); i++)
							require(std::abs(int(pixels[i].R) - baseline[i].R) <= 1 && std::abs(int(pixels[i].G) - baseline[i].G) <= 1 && std::abs(int(pixels[i].B) - baseline[i].B) <= 1, "continuation/capture pixel mismatch");
					}
				}
			}
		}
	}
	VisualEnhanced = false;
	for (int order = 0; order < 2; order++)
		for (int step = 0; step <= 4; step++)
		{
			float coverage = step * 0.25f;
			Lock(vec4(0.5f), vec4(0.0f), vec4(0.0f), nullptr, nullptr);
			SetSceneNode(&frame);
			pushconstants.objectToProjection = mat4::identity();
			pushconstants.objectToView = mat4::identity();
			pushconstants.nearClip = vec4(0,0,0,1);
			rect(-0.8f, 0.8f, 0.8f, vec4(0,1,0,1), false);
			for (int surface = 0; surface < 2; surface++)
			{
				bool near = (surface == order);
				rect(-0.8f, 0.8f, near ? 0.2f : 0.5f, near ? vec4(1,0,0,1) : vec4(0,0,1,1), false, coverage);
			}
			Unlock(false);
			ReadPixels(pixels.data());
			int covered = 0, total = 0;
			for (int y = h/3; y < h*2/3; y++)
				for (int x = w/3; x < w*2/3; x++)
				{
					auto c = pixels[(size_t)y*w+x];
					require(c.B < 2, "camera fade shows hidden rear surface");
					require((c.R > 250 && c.G < 2) || (c.G > 250 && c.R < 2), "camera fade must retain nearest surface or background");
					covered += c.R > 250; total++;
				}
			require(std::abs(float(covered)/total - coverage) < 0.01f, "camera fade coverage fraction");
		}
	LogMessage("RUNE_CAMERA_COVERAGE_OK native=1 samples=4 fractions=5 draw_orders=2 hidden_surface=0 background_visible=1");
	// Exercise the actual final shader, including screenshot readback. Flat
	// gray patches must survive sharpening; boundaries must change. Shadow
	// adjustment must lift dark/mid gray while preserving black and white.
	VisualEnhanced = false;
	GammaCorrectScreenshots = true;
	std::vector<TextureColor> clarityBaseline(baseline.size());
	size_t lowChanges = 0, mediumChanges = 0;
	int lowShadow = 0;
	for (int mode = 0; mode < 7; mode++)
	{
		AdaptiveSharpness = mode == 1 || mode == 5 ? 0.35f : mode == 2 ? 0.65f : 0.0f;
		ShadowLift = mode == 3 || mode == 5 ? 0.35f : mode == 4 ? 0.65f : 0.0f;
		TextureAnisotropy = mode % 2 ? 16.0f : 8.0f;
		Lock(vec4(0.5f), vec4(0.0f), vec4(0.0f), nullptr, nullptr);
		SetSceneNode(&frame);
		pushconstants.objectToProjection = mat4::identity();
		pushconstants.objectToView = mat4::identity();
		pushconstants.nearClip = vec4(0,0,0,1);
		const float grays[] = {0.0f, 0.05f, 0.1f, 0.2f, 0.4f, 0.6f, 0.8f, 1.0f};
		for (int band = 0; band < 8; band++)
			rect(-0.8f + band * 0.2f, -0.6f + band * 0.2f, 0.5f, vec4(grays[band],grays[band],grays[band],1), false);
		Unlock(false);
		ReadPixels(pixels.data());
		if (!mode) clarityBaseline = pixels;
		auto at = [&](const std::vector<TextureColor>& image, int band) {
			return image[(size_t)(h / 2) * w + w * (15 + band * 10) / 100].R;
		};
		require(std::abs(int(at(pixels, 0)) - at(clarityBaseline, 0)) <= 1, "clarity black preservation");
		require(std::abs(int(at(pixels, 7)) - at(clarityBaseline, 7)) <= 1, "clarity white preservation");
		if (mode == 1 || mode == 2)
		{
			for (int band = 1; band < 7; band++)
				require(std::abs(int(at(pixels, band)) - at(clarityBaseline, band)) <= 1, "sharpening flat gray preservation");
			size_t changes = 0;
			for (size_t i = 0; i < pixels.size(); i++)
				changes += std::abs(int(pixels[i].R) - clarityBaseline[i].R) > 1;
			if (mode == 1) lowChanges = changes; else mediumChanges = changes;
			require(changes > 0, "sharpening must affect gray boundaries");
		}
		if (mode == 3 || mode == 4 || mode == 5)
		{
			require(at(pixels, 2) > at(clarityBaseline, 2) && at(pixels, 4) > at(clarityBaseline, 4), "shadow and midtone lift");
			if (mode == 3) lowShadow = at(pixels, 2);
			if (mode == 4) require(at(pixels, 2) > lowShadow, "medium shadow strength");
		}
		if (mode == 6)
			for (size_t i = 0; i < pixels.size(); i++)
				require(std::abs(int(pixels[i].R) - clarityBaseline[i].R) <= 1 && std::abs(int(pixels[i].G) - clarityBaseline[i].G) <= 1 && std::abs(int(pixels[i].B) - clarityBaseline[i].B) <= 1, "clarity off round trip");
	}
	LogMessage("RUNE_CLARITY_PROBE_OK native=1 samples=4 black=1 white=1 flat_gray=1 shadows=1 midtones=1 off_roundtrip=1 sharp_low_changed=" + std::to_string(lowChanges) + " sharp_medium_changed=" + std::to_string(mediumChanges));
	AdaptiveSharpness = savedSharpness; ShadowLift = savedShadowLift; TextureAnisotropy = savedAnisotropy;
	InPassResolve = savedResolve;
	VisualEnhanced = savedEnhanced; Bloom = savedBloom; GammaCorrectScreenshots = savedGamma;
	HitX = savedHitX; HitY = savedHitY; HitWidth = savedHitWidth; HitHeight = savedHitHeight;
	CurrentFrame = nullptr;
	LogMessage("RUNE_VULKAN_PROBE_OK native=1 samples=4 resolve_paths=" + std::to_string(savedResolve ? 2 : 1) + " frames=" + std::to_string(savedResolve ? 48 : 24) + " continuation=2 depth=1 alpha=1 hit_before=1 hit_after=1 hit_miss=1 original=1 enhanced=1 capture_pixels=1");
}
