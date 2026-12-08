#pragma once
#include "VisibleRuneEffects.h"
#include "RunePose.h"
#include "Packages/Engine/Actors/Pawn/UPawn.h"
#include "Packages/Engine/Actors/Inventory/UWeapon.h"
#include "Packages/Engine/Resources/Mesh/USkelModel.h"
#include "Packages/Engine/Resources/Level/ULevel.h"
#include "Utils/CommandLine.h"
#include <array>
#include <unordered_map>

namespace RuneWeaponTrailPresentation {

struct TrailSample {
	vec3 base{ 0.0f };
	vec3 tip{ 0.0f };
	double time = -1.0;
};

struct WeaponTrailState {
	static constexpr int MaxSamples = 10;
	std::array<TrailSample, MaxSamples> samples{};
	int count = 0;
	int head = 0;
	double lastSeen = -1.0;
};

// Procedural 128x128 ribbon gradient texture (created once, standard RGBA8 + mips,
// rendered through DrawGouraudPolygon — zero custom shaders or Vulkan pipeline changes).
struct RibbonTexture {
	std::array<UnrealMipmap, 8> mips;
	RibbonTexture() {
		auto& m = mips[0];
		m.Width = m.Height = 128;
		m.UBits = m.VBits = 7;
		m.Data.resize(128 * 128 * 4);
		for (int y = 0; y < 128; ++y) {
			for (int x = 0; x < 128; ++x) {
				// u = 0 at hilt, u = 1 at blade tip. Crisp bright blade edge near u=0.86,
				// soft taper back toward the hilt and smooth AA fade at the outer tip.
				float u = (x + 0.5f) / 128.0f;
				float hiltFade = std::clamp(u / 0.30f, 0.0f, 1.0f);
				float tipEdge = std::clamp((1.0f - u) / 0.08f, 0.0f, 1.0f);
				float core = 0.30f + 0.70f * std::pow(u, 1.5f);
				float a = std::clamp(hiltFade * tipEdge * core, 0.0f, 1.0f);
				int n = (y * 128 + x) * 4;
				uint8_t c = static_cast<uint8_t>(std::lround(a * 255.0f));
				m.Data[n + 0] = c;
				m.Data[n + 1] = c;
				m.Data[n + 2] = c;
				m.Data[n + 3] = c;
			}
		}
		for (int level = 1; level < 8; ++level) {
			auto& prev = mips[level - 1];
			auto& next = mips[level];
			next.Width = next.Height = prev.Width / 2;
			next.UBits = next.VBits = 7 - level;
			next.Data.resize(next.Width * next.Height * 4);
			for (int y = 0; y < next.Height; ++y) {
				for (int x = 0; x < next.Width; ++x) {
					for (int c = 0; c < 4; ++c) {
						int sum = 0;
						for (int j = 0; j < 2; ++j)
							for (int i = 0; i < 2; ++i)
								sum += prev.Data[((y * 2 + j) * prev.Width + x * 2 + i) * 4 + c];
						next.Data[(y * next.Width + x) * 4 + c] = static_cast<uint8_t>((sum + 2) / 4);
					}
				}
			}
		}
	}
	TextureInfo Info() {
		TextureInfo info;
		info.CacheID = reinterpret_cast<uint64_t>(this);
		info.Format = TextureFormat::RGBA8_;
		info.USize = info.VSize = 128;
		info.UScale = info.VScale = 1.0f;
		info.Mips = mips.data();
		info.NumMips = 8;
		return info;
	}
};

inline TextureInfo GetRibbonTexture() {
	static RibbonTexture tex;
	return tex.Info();
}

inline bool SampleWeaponEndpoints(UPawn* p, UActor* weapon, vec3& outBase, vec3& outTip) {
	// Prefer the weapon's exact SweepJoint1 (hilt) and SweepJoint2 (tip) joints.
	if (auto* wmodel = UObject::TryCast<USkelModel>(GetRuneDisplayMesh(weapon))) {
		int j1 = -1, j2 = -1;
		if (weapon->HasProperty("SweepJoint1") && weapon->HasProperty("SweepJoint2")) {
			const NameString n1 = weapon->GetName("SweepJoint1");
			const NameString n2 = weapon->GetName("SweepJoint2");
			for (size_t i = 0; i < wmodel->Joints.size(); ++i) {
				if (j1 < 0 && !n1.IsNone() && wmodel->Joints[i].Name == n1) j1 = static_cast<int>(i);
				if (j2 < 0 && !n2.IsNone() && wmodel->Joints[i].Name == n2) j2 = static_cast<int>(i);
			}
		}
		if (j1 >= 0 && j2 >= 0 && j1 != j2) {
			const auto wbones = wmodel->ActorJointMatrices(weapon);
			if (j1 < static_cast<int>(wbones.size()) && j2 < static_cast<int>(wbones.size())) {
				const mat4 toWorld = GetRuneMeshToWorld(weapon);
				outBase = (toWorld * wbones[j1] * vec4(0.0f, 0.0f, 0.0f, 1.0f)).xyz();
				outTip = (toWorld * wbones[j2] * vec4(0.0f, 0.0f, 0.0f, 1.0f)).xyz();
				if (dot(outTip - outBase, outTip - outBase) > 4.0f)
					return true;
			}
		}
	}
	// Fallback: derive from pawn attachment joint.
	auto* model = UObject::TryCast<USkelModel>(GetRuneDisplayMesh(p));
	int joint = weapon->GetByte("AttachParentJoint");
	if (model && joint >= 0 && joint < static_cast<int>(model->Joints.size())) {
		auto bones = model->ActorJointMatrices(p);
		mat4 jointWorld = GetRuneMeshToWorld(p) * bones[joint];
		outBase = (jointWorld * vec4(0.0f, 0.0f, 0.0f, 1.0f)).xyz();
		vec3 axisX = normalize((jointWorld * vec4(1.0f, 0.0f, 0.0f, 0.0f)).xyz());
		vec3 axisZ = normalize((jointWorld * vec4(0.0f, 0.0f, 1.0f, 0.0f)).xyz());
		vec3 bladeDir = normalize(axisX * 0.75f + axisZ * 0.66f);
		float bladeLen = 36.0f * std::clamp(weapon->DrawScale(), 0.6f, 2.0f);
		outTip = outBase + bladeDir * bladeLen;
		return true;
	}
	return false;
}

inline void UpdateAndDrawWeapon(
	VisibleFrame* frame,
	UPawn* p,
	UActor* weapon,
	bool isOffhand,
	bool smoothRibbon,
	double now,
	TextureInfo& legacyTex,
	TextureInfo& ribbonTex,
	std::unordered_map<UActor*, WeaponTrailState>& trails,
	int& budget)
{
	if (!weapon || weapon->bDeleteMe() || weapon->bHidden() || weapon->Owner() != p || weapon->GetUObject("AttachParent") != p)
		return;

	const NameString wstate = weapon->GetStateName();
	const bool swinging = (wstate == "Swinging" || wstate == "Throw" || (weapon->HasProperty("bSwiping") && weapon->GetBool("bSwiping")));

	auto& state = trails[weapon];
	state.lastSeen = now;

	if (swinging) {
		vec3 base{ 0.0f }, tip{ 0.0f };
		if (SampleWeaponEndpoints(p, weapon, base, tip)) {
			bool pushSample = (state.count == 0);
			if (!pushSample) {
				const auto& prev = state.samples[(state.head + WeaponTrailState::MaxSamples - 1) % WeaponTrailState::MaxSamples];
				const float minStep = smoothRibbon ? 2.0f : 3.5f;
				const double minDt = smoothRibbon ? 0.010 : 0.016;
				if (length(tip - prev.tip) > minStep || (now - prev.time) > minDt)
					pushSample = true;
			}
			if (pushSample) {
				state.samples[state.head] = { base, tip, now };
				state.head = (state.head + 1) % WeaponTrailState::MaxSamples;
				if (state.count < WeaponTrailState::MaxSamples) state.count++;
			}
		}
	}

	if (state.count < 2)
		return;

	constexpr double maxAge = 0.18;
	const bool powered = weapon->HasProperty("bPoweredUp") && weapon->GetBool("bPoweredUp");
	const bool bloodlust = p->Bloodlust.phase != 0;
	vec3 tint = bloodlust
		? vec3(1.0f, 0.34f, 0.14f)
		: (powered
			? vec3(0.42f, 0.88f, 1.0f)
			: (isOffhand ? vec3(0.68f, 0.84f, 1.0f) : vec3(0.90f, 0.93f, 0.98f)));
	float baseAlpha = (bloodlust || powered) ? 0.62f : (isOffhand ? 0.38f : 0.42f);

	const int startIdx = (state.head - state.count + WeaponTrailState::MaxSamples) % WeaponTrailState::MaxSamples;

	if (!smoothRibbon) {
		int liveCount = 0;
		for (int i = 0; i < state.count - 1; ++i) {
			if (budget-- <= 0 || frame->EffectQuadBudget <= 0)
				return;
			const auto& a = state.samples[(startIdx + i) % WeaponTrailState::MaxSamples];
			const auto& b = state.samples[(startIdx + i + 1) % WeaponTrailState::MaxSamples];
			double age = now - b.time;
			if (age < 0.0 || age > maxAge)
				continue;
			liveCount++;
			float t = 1.0f - float(age / maxAge);
			float taper = t * t;
			vec3 midA = (a.base + a.tip) * 0.5f;
			vec3 midB = (b.base + b.tip) * 0.5f;
			vec3 seg = midB - midA;
			if (dot(seg, seg) < 1.0f)
				continue;
			vec3 span = (b.tip - b.base) * (0.45f * (0.35f + 0.65f * t));
			RuneEffects::Quad(frame, legacyTex, (midA + midB) * 0.5f, seg * 0.55f, span, tint, baseAlpha * taper, PF_Highlighted);
		}
		if (!swinging && liveCount == 0)
			state.count = 0;
		return;
	}

	// Collect live samples in chronological order into a stack-allocated array (zero heap allocs).
	std::array<TrailSample, WeaponTrailState::MaxSamples> live{};
	int liveCount = 0;
	for (int i = 0; i < state.count; ++i) {
		const auto& s = state.samples[(startIdx + i) % WeaponTrailState::MaxSamples];
		double age = now - s.time;
		if (age >= 0.0 && age <= maxAge)
			live[liveCount++] = s;
	}
	if (liveCount < 2) {
		if (!swinging && liveCount == 0)
			state.count = 0;
		return;
	}

	const uint32_t polyFlags = PF_TwoSided | ((bloodlust || powered) ? PF_Highlighted : PF_Translucent);
	constexpr int SubSteps = 3;
	auto evalAlpha = [&](double sampleTime) {
		float t = std::clamp(1.0f - static_cast<float>((now - sampleTime) / maxAge), 0.0f, 1.0f);
		return baseAlpha * t * t;
	};

	for (int i = 0; i < liveCount - 1; ++i) {
		const auto& p0 = live[std::max(0, i - 1)];
		const auto& p1 = live[i];
		const auto& p2 = live[i + 1];
		const auto& p3 = live[std::min(liveCount - 1, i + 2)];

		vec3 prevBase = p1.base;
		vec3 prevTip = p1.tip;
		float prevAlpha = evalAlpha(p1.time);

		for (int step = 1; step <= SubSteps; ++step) {
			if (budget-- <= 0 || frame->EffectQuadBudget <= 0)
				return;
			const float u = static_cast<float>(step) / static_cast<float>(SubSteps);
			vec3 curBase = (step == SubSteps) ? p2.base : CatmullRomClamped(p0.base, p1.base, p2.base, p3.base, u);
			vec3 curTip = (step == SubSteps) ? p2.tip : CatmullRomClamped(p0.tip, p1.tip, p2.tip, p3.tip, u);
			double curTime = p1.time + (p2.time - p1.time) * static_cast<double>(u);
			float curAlpha = evalAlpha(curTime);

			vec3 seg = curTip - prevTip;
			if (dot(seg, seg) >= 0.25f) {
				GouraudVertex v[4];
				v[0].Point = prevBase; v[0].UV = { 0.0f, 0.0f };
				v[1].Point = prevTip;  v[1].UV = { 128.0f, 0.0f };
				v[2].Point = curTip;   v[2].UV = { 128.0f, 128.0f };
				v[3].Point = curBase;  v[3].UV = { 0.0f, 128.0f };

				const vec3 prevCol = tint * prevAlpha;
				const vec3 curCol = tint * curAlpha;
				v[0].Light = prevCol * 0.45f; v[0].Opacity = prevAlpha * 0.45f; v[0].Fog = vec4(0.0f);
				v[1].Light = prevCol;         v[1].Opacity = prevAlpha;         v[1].Fog = vec4(0.0f);
				v[2].Light = curCol;          v[2].Opacity = curAlpha;          v[2].Fog = vec4(0.0f);
				v[3].Light = curCol * 0.45f;  v[3].Opacity = curAlpha * 0.45f;  v[3].Fog = vec4(0.0f);

				frame->Device->DrawGouraudPolygon(&frame->Frame, ribbonTex, v, 4, polyFlags);
				frame->EffectQuadBudget--;
			}
			prevBase = curBase;
			prevTip = curTip;
			prevAlpha = curAlpha;
		}
	}
}

inline void Draw(VisibleFrame* frame) {
	static const bool enabled = commandline->GetArgInt("", "--render-weapon-trails", 1) != 0;
	if (!enabled || frame->ShadowView || frame->PortalDepth || frame->MirrorFlag || !engine || !engine->LaunchInfo.IsRune() || !RuneVisualEffects::Enabled.load())
		return;

	static ULevel* lastLevel = nullptr;
	static std::unordered_map<UActor*, WeaponTrailState> trails;
	if (engine->Level != lastLevel) {
		lastLevel = engine->Level;
		trails.clear();
	}

	const double now = engine->TotalTime;
	const bool smoothRibbon = RuneAnimation::SmoothMotion.load(std::memory_order_relaxed);
	auto legacyTex = RuneEffects::Texture(0, false);
	auto ribbonTex = GetRibbonTexture();
	int budget = smoothRibbon ? 160 : 96;

	for (auto* actor : engine->Level->Actors) {
		auto* p = UObject::TryCast<UPawn>(actor);
		if (!p || p->bDeleteMe() || p->bHidden() || p->Health() <= 0)
			continue;
		if (length(p->Location() - frame->ViewLocation.xyz()) > 1200.0f)
			continue;

		auto* weapon = UObject::TryCast<UActor>(p->GetUObject("Weapon"));
		if (weapon)
			UpdateAndDrawWeapon(frame, p, weapon, false, smoothRibbon, now, legacyTex, ribbonTex, trails, budget);

		if (smoothRibbon && p->Dual.offhand && p->Dual.offhand != weapon)
			UpdateAndDrawWeapon(frame, p, p->Dual.offhand, true, smoothRibbon, now, legacyTex, ribbonTex, trails, budget);
	}

	if (trails.size() > 64) {
		for (auto it = trails.begin(); it != trails.end(); ) {
			if (now - it->second.lastSeen > 5.0) it = trails.erase(it);
			else ++it;
		}
	}
}

}
