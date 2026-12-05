#pragma once
#include "VisibleRuneEffects.h"
#include "Utils/CommandLine.h"
#include <array>
#include <mutex>
#include <cmath>

namespace RuneClashPresentation {

struct ClashEvent {
	vec3 pos{ 0.0f };
	double startTime = -10.0;
	int kind = 0; // 0 = flesh hit, 1 = steel/shield clash, 2 = perfect parry / rune burst
	uint32_t seed = 0;
};

struct ClashBuffer {
	static constexpr int MaxEvents = 16;
	std::mutex mutex;
	std::array<ClashEvent, MaxEvents> events{};
	int head = 0;
};

inline ClashBuffer& Buffer() {
	static ClashBuffer buf;
	return buf;
}

inline void Record(const vec3& worldPos, int kind, double now) {
	static uint32_t seq = 1;
	auto& b = Buffer();
	std::lock_guard<std::mutex> lock(b.mutex);
	b.events[b.head] = { worldPos, now, kind, seq++ * 2654435761u };
	b.head = (b.head + 1) % ClashBuffer::MaxEvents;
}

struct FlashLight {
	vec3 pos{ 0.0f };
	float invRadiusSq = 1.0f / (280.0f * 280.0f);
	vec3 color{ 0.0f };
};

inline int CollectFlashLights(FlashLight* out, int maxOut, double now) {
	static const bool enabled = commandline->GetArgInt("", "--render-clash-lights", 1) != 0;
	if (!enabled || maxOut <= 0 || !RuneVisualEffects::Enabled.load())
		return 0;
	std::array<ClashEvent, ClashBuffer::MaxEvents> snapshot;
	{
		auto& b = Buffer();
		std::lock_guard<std::mutex> lock(b.mutex);
		snapshot = b.events;
	}
	int count = 0;
	for (const auto& ev : snapshot) {
		double age = now - ev.startTime;
		const double dur = ev.kind == 2 ? 0.30 : 0.18;
		if (age < 0.0 || age > dur) continue;
		float fade = 1.0f - float(age / dur);
		fade = fade * fade;
		float radius = ev.kind == 2 ? 360.0f : (ev.kind == 1 ? 260.0f : 200.0f);
		vec3 col = ev.kind == 2 ? vec3(1.0f, 0.88f, 0.42f) * (fade * 1.15f)
		         : (ev.kind == 1 ? vec3(1.0f, 0.72f, 0.30f) * (fade * 0.85f)
		                         : vec3(0.95f, 0.35f, 0.12f) * (fade * 0.55f));
		out[count++] = { ev.pos, 1.0f / (radius * radius), col };
		if (count >= maxOut) break;
	}
	return count;
}

inline void Draw(VisibleFrame* frame) {
	static const bool enabled = commandline->GetArgInt("", "--render-clash-sparks", 1) != 0;
	if (!enabled || frame->ShadowView || frame->PortalDepth || frame->MirrorFlag || !engine || !engine->LaunchInfo.IsRune() || !RuneVisualEffects::Enabled.load())
		return;

	std::array<ClashEvent, ClashBuffer::MaxEvents> snapshot;
	{
		auto& b = Buffer();
		std::lock_guard<std::mutex> lock(b.mutex);
		snapshot = b.events;
	}

	const double now = engine->TotalTime;
	auto texture = RuneEffects::Texture(0, false);
	vec3 right = frame->ViewRotation.YAxis;
	vec3 up = frame->ViewRotation.ZAxis;

	for (const auto& ev : snapshot) {
		double age = now - ev.startTime;
		const double duration = ev.kind == 2 ? 0.34 : 0.22;
		if (age < 0.0 || age > duration)
			continue;
		if (length(ev.pos - frame->ViewLocation.xyz()) > 1400.0f)
			continue;

		float t = float(age / duration);
		float invT = 1.0f - t;
		vec3 coreColor = ev.kind == 2 ? vec3(1.0f, 0.92f, 0.48f) : (ev.kind == 1 ? vec3(1.0f, 0.82f, 0.42f) : vec3(1.0f, 0.38f, 0.16f));

		// Impact core flash (first 40% of duration)
		if (t < 0.45f && frame->EffectQuadBudget > 0) {
			float flash = (1.0f - t / 0.45f);
			float size = (ev.kind == 2 ? 26.0f : (ev.kind == 1 ? 16.0f : 12.0f)) * (0.6f + 0.8f * t);
			RuneEffects::Quad(frame, texture, ev.pos, right * size, up * size, coreColor, flash * (ev.kind == 2 ? 0.95f : 0.72f), PF_Highlighted);
		}

		// Radial spark burst with ballistic arc
		int count = ev.kind == 2 ? 14 : (ev.kind == 1 ? 10 : 6);
		for (int i = 0; i < count; ++i) {
			if (frame->EffectQuadBudget <= 0)
				return;
			uint32_t h = ev.seed ^ (uint32_t(i + 1) * 747796405u);
			h = ((h >> ((h >> 28u) + 4u)) ^ h) * 277803737u;
			float a1 = float(h & 1023u) * (6.2831853f / 1024.0f);
			float a2 = float((h >> 10) & 1023u) * (2.0f / 1024.0f) - 0.5f;
			float speed = (ev.kind == 2 ? 150.0f : 110.0f) * (0.55f + 0.65f * float((h >> 20) & 255u) / 255.0f);
			vec3 dir = normalize(vec3(std::cos(a1), std::sin(a1), a2 + 0.35f));
			vec3 p = ev.pos + dir * (speed * float(age)) + vec3(0.0f, 0.0f, -180.0f * float(age * age));
			vec3 vel = normalize(dir * speed + vec3(0.0f, 0.0f, -360.0f * float(age)));
			vec3 side = normalize(cross(vel, frame->ViewRotation.XAxis));
			if (dot(side, side) < 0.01f) side = right;
			float len = (ev.kind == 2 ? 11.0f : 7.5f) * invT;
			float width = (ev.kind == 2 ? 1.8f : 1.3f) * invT;
			RuneEffects::Quad(frame, texture, p, vel * len, side * width, coreColor, invT * invT * 0.9f, PF_Highlighted);
		}
	}
}

}
