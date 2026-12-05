#pragma once
#include "VisibleRuneEffects.h"
#include "Packages/Engine/Actors/Pawn/UPawn.h"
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
	constexpr double maxAge = 0.18;
	auto texture = RuneEffects::Texture(0, false);
	int budget = 96;

	for (auto* actor : engine->Level->Actors) {
		auto* p = UObject::TryCast<UPawn>(actor);
		if (!p || p->bDeleteMe() || p->bHidden() || p->Health() <= 0)
			continue;
		if (length(p->Location() - frame->ViewLocation.xyz()) > 1200.0f)
			continue;

		auto* weapon = UObject::TryCast<UActor>(p->GetUObject("Weapon"));
		if (!weapon || weapon->bDeleteMe() || weapon->bHidden() || weapon->Owner() != p || weapon->GetUObject("AttachParent") != p)
			continue;

		const NameString wstate = weapon->GetStateName();
		const bool swinging = (wstate == "Swinging" || wstate == "Throw" || (weapon->HasProperty("bSwiping") && weapon->GetBool("bSwiping")));

		auto& state = trails[weapon];
		state.lastSeen = now;

		if (swinging) {
			auto* model = UObject::TryCast<USkelModel>(GetRuneDisplayMesh(p));
			int joint = weapon->GetByte("AttachParentJoint");
			if (model && joint >= 0 && joint < int(model->Joints.size())) {
				auto bones = model->ActorJointMatrices(p);
				mat4 jointWorld = GetRuneMeshToWorld(p) * bones[joint];
				vec3 base = (jointWorld * vec4(0.0f, 0.0f, 0.0f, 1.0f)).xyz();
				vec3 axisX = normalize((jointWorld * vec4(1.0f, 0.0f, 0.0f, 0.0f)).xyz());
				vec3 axisZ = normalize((jointWorld * vec4(0.0f, 0.0f, 1.0f, 0.0f)).xyz());
				vec3 bladeDir = normalize(axisX * 0.75f + axisZ * 0.66f);
				float bladeLen = 36.0f * std::clamp(weapon->DrawScale(), 0.6f, 2.0f);
				vec3 tip = base + bladeDir * bladeLen;

				bool pushSample = (state.count == 0);
				if (!pushSample) {
					const auto& prev = state.samples[(state.head + WeaponTrailState::MaxSamples - 1) % WeaponTrailState::MaxSamples];
					if (length(tip - prev.tip) > 3.5f || (now - prev.time) > 0.016)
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
			continue;

		const bool powered = weapon->HasProperty("bPoweredUp") && weapon->GetBool("bPoweredUp");
		const bool bloodlust = p->Bloodlust.phase != 0;
		vec3 tint = bloodlust ? vec3(1.0f, 0.34f, 0.14f) : (powered ? vec3(0.42f, 0.88f, 1.0f) : vec3(0.84f, 0.90f, 0.96f));
		float baseAlpha = (bloodlust || powered) ? 0.62f : 0.40f;

		int startIdx = (state.head - state.count + WeaponTrailState::MaxSamples) % WeaponTrailState::MaxSamples;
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
			RuneEffects::Quad(frame, texture, (midA + midB) * 0.5f, seg * 0.55f, span, tint, baseAlpha * taper, PF_Highlighted);
		}
		if (!swinging && liveCount == 0)
			state.count = 0;
	}

	if (trails.size() > 64) {
		for (auto it = trails.begin(); it != trails.end(); ) {
			if (now - it->second.lastSeen > 5.0) it = trails.erase(it);
			else ++it;
		}
	}
}

}
