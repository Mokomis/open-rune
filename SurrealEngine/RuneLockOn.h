#pragma once
#include "RuneVisualEffects.h"
#include "Engine.h"
#include "Packages/Engine/Actors/Pawn/UPlayerPawn.h"
#include "Packages/Engine/Resources/Level/ULevel.h"
#include "Math/coords.h"
#include "Utils/CommandLine.h"
#include <algorithm>
#include <atomic>
#include <cmath>

namespace RuneLockOn {

inline ULevel* LockedLevel = nullptr;
inline UPawn* LockedTarget = nullptr;

inline void Clear() {
	LockedTarget = nullptr;
	LockedLevel = nullptr;
}

inline bool IsValidTarget(UPawn* player, UPawn* target, float maxDist) {
	if (!player || !target || target == player || !engine || engine->Level != LockedLevel)
		return false;
	if (target->bDeleteMe() || target->bHidden() || target->Health() <= 0)
		return false;
	vec3 delta = target->Location() - player->Location();
	return dot(delta, delta) <= maxDist * maxDist;
}

inline void Toggle(UPlayerPawn* player, const vec3& camLoc, const Rotator& camRot) {
	static const bool enabled = commandline->GetArgInt("", "--combat-lockon", 1) != 0;
	if (!enabled || !RuneVisualEffects::LockOnEnabled.load() || !player || !engine || !engine->Level) {
		Clear();
		return;
	}
	if (LockedTarget && IsValidTarget(player, LockedTarget, 1100.0f)) {
		Clear();
		return;
	}
	Clear();
	vec3 camFwd = Coords::Rotation(camRot).XAxis;
	UPawn* best = nullptr;
	float bestScore = 1e9f;
	for (UActor* actor : engine->Level->Actors) {
		auto* p = UObject::TryCast<UPawn>(actor);
		if (!p || p == player || p->bDeleteMe() || p->bHidden() || p->Health() <= 0)
			continue;
		vec3 d = p->Location() - camLoc;
		float dist = length(d);
		if (dist < 24.0f || dist > 900.0f)
			continue;
		float align = dot(d / dist, camFwd);
		if (align < 0.35f)
			continue;
		// Prefer targets closer to screen center and within melee/duel distance.
		float score = dist * (1.35f - align);
		if (score < bestScore) {
			bestScore = score;
			best = p;
		}
	}
	if (best) {
		LockedLevel = engine->Level;
		LockedTarget = best;
	}
}

inline void Apply(UPlayerPawn* player, float realDt, const vec3& camLoc, Rotator& camRot) {
	if (!RuneVisualEffects::LockOnEnabled.load()) { Clear(); RuneVisualEffects::LockOnToggleRequested.store(false); return; }
	if (RuneVisualEffects::LockOnToggleRequested.exchange(false)) Toggle(player, camLoc, camRot);
	if (!LockedTarget) return;
	if (!IsValidTarget(player, LockedTarget, 1100.0f)) {
		Clear();
		return;
	}
	vec3 aim = LockedTarget->Location() + vec3(0.0f, 0.0f, 14.0f) - camLoc;
	if (dot(aim, aim) < 16.0f) return;
	Rotator desired = Rotator::FromVector(aim);
	float alpha = 1.0f - std::exp(-std::clamp(realDt, 0.0f, 0.05f) * 12.0f);

	auto lerpAngle = [alpha](int cur, int target) {
		int diff = ((target - cur + 32768) & 65535) - 32768;
		return (cur + int(diff * alpha)) & 65535;
	};
	camRot.Yaw = lerpAngle(camRot.Yaw, desired.Yaw);
	int desiredPitch = ((desired.Pitch + 32768) & 65535) - 32768;
	desiredPitch = std::clamp(desiredPitch, -8000, 6000);
	camRot.Pitch = lerpAngle(camRot.Pitch, desiredPitch & 65535);

	// Gently steer player facing toward the locked opponent for crisp strafing/blocking.
	Rotator pRot = player->Rotation();
	vec3 pAim = LockedTarget->Location() - player->Location();
	if (dot(pAim, pAim) > 16.0f) {
		Rotator pDesired = Rotator::FromVector(pAim);
		pRot.Yaw = lerpAngle(pRot.Yaw, pDesired.Yaw);
		player->Rotation() = pRot;
	}
}

}
