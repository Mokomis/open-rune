#pragma once
#include "VisibleRuneEffects.h"
#include "Packages/Engine/UViewport.h"
#include "Packages/Engine/Actors/Pawn/UPlayerPawn.h"
#include "Packages/Engine/Actors/Info/UZoneInfo.h"
#include "Utils/CommandLine.h"
#include <array>
#include <cmath>

namespace RuneAtmospherePresentation {

struct Puff {
	vec3 pos{ 0.0f };
	vec3 vel{ 0.0f };
	vec3 color{ 0.75f };
	double startTime = -10.0;
	float size = 6.0f;
	float duration = 0.45f;
};

struct PuffRing {
	static constexpr int MaxPuffs = 48;
	std::array<Puff, MaxPuffs> items{};
	int head = 0;
	vec3 lastPlayerPos{ 0.0f };
	float stepAccum = 0.0f;
	bool hasPlayerPos = false;
	ULevel* lastLevel = nullptr;
};

inline PuffRing& Ring() {
	static PuffRing r;
	return r;
}

inline void SpawnPuff(const vec3& pos, const vec3& vel, const vec3& color, float size, float duration, double now) {
	auto& r = Ring();
	r.items[r.head] = { pos, vel, color, now, size, duration };
	r.head = (r.head + 1) % PuffRing::MaxPuffs;
}

inline void OnLanded(const vec3& pos, float strength, bool inWater, double now) {
	static const bool enabled = commandline->GetArgInt("", "--render-footstep-fx", 1) != 0;
	if (!enabled || !RuneVisualEffects::Enabled.load()) return;
	vec3 col = inWater ? vec3(0.72f, 0.88f, 0.96f) : vec3(0.68f, 0.64f, 0.56f);
	int count = std::clamp(int(4 + strength * 6), 4, 10);
	for (int i = 0; i < count; ++i) {
		float a = float(i) * (6.2831853f / float(count)) + float(now * 3.1);
		float spd = (inWater ? 55.0f : 38.0f) * (0.6f + 0.5f * strength);
		SpawnPuff(pos + vec3(std::cos(a) * 6.0f, std::sin(a) * 6.0f, 2.0f),
		          vec3(std::cos(a) * spd, std::sin(a) * spd, inWater ? 65.0f : 22.0f),
		          col, inWater ? 4.5f : 7.5f, inWater ? 0.38f : 0.52f, now);
	}
}

inline void Draw(VisibleFrame* frame) {
	if (frame->ShadowView || frame->PortalDepth || frame->MirrorFlag || !engine || !engine->LaunchInfo.IsRune() || !RuneVisualEffects::Enabled.load())
		return;

	static const bool dustEnabled = commandline->GetArgInt("", "--render-dust-motes", 1) != 0;
	static const bool footEnabled = commandline->GetArgInt("", "--render-footstep-fx", 1) != 0;
	const double now = engine->TotalTime;
	auto texture = RuneEffects::Texture(0, false);
	vec3 cam = frame->ViewLocation.xyz();
	vec3 right = frame->ViewRotation.YAxis;
	vec3 up = frame->ViewRotation.ZAxis;
	vec3 fwd = frame->ViewRotation.XAxis;

	// 1. Ambient floating dust motes / subtle dungeon embers in a 320-unit bubble around camera.
	if (dustEnabled && frame->EffectQuadBudget > 24) {
		const float cell = 96.0f;
		int cx = int(std::floor(cam.x / cell));
		int cy = int(std::floor(cam.y / cell));
		int cz = int(std::floor(cam.z / cell));
		int drawn = 0;
		for (int dx = -2; dx <= 2 && drawn < 24; ++dx)
		for (int dy = -2; dy <= 2 && drawn < 24; ++dy)
		for (int dz = -1; dz <= 1 && drawn < 24; ++dz) {
			uint32_t h = uint32_t((cx + dx) * 73856093) ^ uint32_t((cy + dy) * 19349663) ^ uint32_t((cz + dz) * 83492791);
			if ((h & 3u) != 0u) continue;
			float fx = float((h >> 2) & 255u) / 255.0f;
			float fy = float((h >> 10) & 255u) / 255.0f;
			float fz = float((h >> 18) & 255u) / 255.0f;
			float phase = float((h >> 26) & 63u) * 0.1f;
			vec3 p(
				(float(cx + dx) + fx) * cell + std::sin(float(now) * 0.55f + phase) * 12.0f,
				(float(cy + dy) + fy) * cell + std::cos(float(now) * 0.48f + phase * 1.3f) * 12.0f,
				(float(cz + dz) + fz) * cell + std::sin(float(now) * 0.35f + phase * 0.7f) * 8.0f
			);
			vec3 toP = p - cam;
			float dist = length(toP);
			if (dist < 40.0f || dist > 300.0f || dot(toP / dist, fwd) < 0.25f) continue;
			float fade = std::min((dist - 40.0f) / 50.0f, (300.0f - dist) / 80.0f);
			float twinkle = 0.55f + 0.45f * std::sin(float(now) * 1.7f + phase * 2.3f);
			float sz = 1.4f + 0.8f * fx;
			RuneEffects::Quad(frame, texture, p, right * sz, up * sz, vec3(0.92f, 0.84f, 0.68f), fade * twinkle * 0.20f, PF_Highlighted);
			drawn++;
		}
	}

	// 2. Footstep water splashes & sprint dust puffs for the local player.
	if (!footEnabled) return;
	auto& ring = Ring();
	if (engine->Level != ring.lastLevel) {
		ring.lastLevel = engine->Level;
		ring.hasPlayerPos = false;
		ring.stepAccum = 0.0f;
		for (auto& it : ring.items) it.startTime = -10.0;
	}
	if (auto* player = engine->viewport ? engine->viewport->Actor() : nullptr; player && !player->bDeleteMe() && player->Health() > 0) {
		vec3 cur = player->Location();
		if (ring.hasPlayerPos) {
			vec3 d = cur - ring.lastPlayerPos;
			d.z = 0.0f;
			float moved = length(d);
			if (moved > 0.5f && moved < 200.0f) {
				ring.stepAccum += moved;
				bool inWater = player->Region().Zone && player->Region().Zone->bWaterZone();
				float threshold = inWater ? 42.0f : 92.0f;
				float speed = length(vec2(player->Velocity().x, player->Velocity().y));
				if (ring.stepAccum >= threshold && (inWater || speed > 210.0f)) {
					ring.stepAccum = 0.0f;
					vec3 foot = cur - vec3(0.0f, 0.0f, player->CollisionHeight() * 0.85f);
					vec3 col = inWater ? vec3(0.70f, 0.88f, 0.96f) : vec3(0.65f, 0.62f, 0.55f);
					for (int k = 0; k < (inWater ? 4 : 2); ++k) {
						float a = float(now * 9.0 + k * 1.7);
						SpawnPuff(foot + vec3(std::cos(a) * 5.0f, std::sin(a) * 5.0f, 2.0f),
						          vec3(std::cos(a) * 24.0f, std::sin(a) * 24.0f, inWater ? 48.0f : 14.0f),
						          col, inWater ? 3.8f : 5.5f, inWater ? 0.35f : 0.42f, now);
					}
				}
			}
		}
		ring.lastPlayerPos = cur;
		ring.hasPlayerPos = true;
	}

	for (const auto& puff : ring.items) {
		double age = now - puff.startTime;
		if (age < 0.0 || age > puff.duration) continue;
		if (frame->EffectQuadBudget <= 0) return;
		float t = float(age / puff.duration);
		float invT = 1.0f - t;
		vec3 p = puff.pos + puff.vel * float(age) + vec3(0.0f, 0.0f, -90.0f * float(age * age));
		float sz = puff.size * (0.7f + 0.9f * t);
		RuneEffects::Quad(frame, texture, p, right * sz, up * sz, puff.color, invT * invT * 0.34f, PF_Highlighted);
	}
}

}
