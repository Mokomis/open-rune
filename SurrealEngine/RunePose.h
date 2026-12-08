#pragma once
#include "Math/rotator.h"
#include "Math/quaternion.h"
#include <algorithm>
#include <atomic>
#include <cmath>

namespace RuneAnimation {
// Engine-thread option, set once at launch. Off retains the old sampler for A/B checks.
inline bool Interpolate = true;
// Visual-only smoothness polish (cubic frame interpolation, smooth 8-way locomotion
// cross-fades, subtle torso banking lean, dual-wield stance smoothing, 3D weapon ribbons).
inline std::atomic<bool> SmoothMotion{true};
// Sample the animated IK target without feeding a previous physical result back
// into the muscles. Nested sampling/attachment evaluation preserves this scope.
inline thread_local unsigned TargetDepth=0;
struct TargetPoseScope {
    TargetPoseScope(){++TargetDepth;}
    ~TargetPoseScope(){--TargetDepth;}
    TargetPoseScope(const TargetPoseScope&)=delete;
};
}

struct RuneJointPose
{
    vec3 Position = vec3(0.0f);
    Rotator Rotation = {0,0,0};
    vec3 Scale = vec3(1.0f);
};

// Rune's local rotation convention, before the root joint's separate transpose.
// Existing conversion moved from USkelModel.cpp; UE Viewer reference (MIT),
// copyright 2022 Konstantin Nosov. See Docs/RuneModel-THIRD-PARTY.txt.
inline mat4 RunePoseRotation(const Rotator& r)
{
    constexpr float unit=3.14159265358979323846f/65536.0f;
    float sz=std::sin(r.Yaw*unit),cz=std::cos(r.Yaw*unit);
    float sy=std::sin(-r.Pitch*unit),cy=std::cos(-r.Pitch*unit);
    float sx=std::sin(-r.Roll*unit),cx=std::cos(-r.Roll*unit);
    return mat4::transpose(mat4::quaternion(cx*sy*sz-sx*cy*cz,-cx*sy*cz-sx*cy*sz,
        sx*sy*cz-cx*cy*sz,cx*cy*cz+sx*sy*sz));
}

inline Rotator RunePoseEuler(const mat4& m)
{
    constexpr float units=32768.0f/3.14159265358979323846f;
    // Columns are the rotated basis vectors: Rz(yaw) Ry(-pitch) Rx(-roll).
    float pitch=std::asin(std::clamp(m[2],-1.0f,1.0f));
    float yaw,roll;
    if(std::abs(std::cos(pitch))>1e-5f) { yaw=std::atan2(m[1],m[0]);roll=std::atan2(-m[6],m[10]); }
    else { yaw=std::atan2(-m[4],m[5]);roll=0; }
    return { (int)std::lround(pitch*units),(int)std::lround(yaw*units),(int)std::lround(roll*units) };
}

inline RuneJointPose BlendRunePose(const RuneJointPose& a,const RuneJointPose& b,float t)
{
    if(t<=0) return a;
    if(t>=1) return b;
    RuneJointPose p;
    p.Position=mix(a.Position,b.Position,t); p.Scale=mix(a.Scale,b.Scale,t);
    if(a.Rotation==b.Rotation) p.Rotation=a.Rotation;
    else {
        auto q0=normalize(quaternion::rotation_matrix(RunePoseRotation(a.Rotation)));
        auto q1=normalize(quaternion::rotation_matrix(RunePoseRotation(b.Rotation)));
        auto q=normalize(slerp(q0,q1,t));
        p.Rotation=RunePoseEuler(mat4::quaternion(q.x,q.y,q.z,q.w));
    }
    return p;
}

inline vec3 CatmullRomClamped(const vec3& p0, const vec3& p1, const vec3& p2, const vec3& p3, float t)
{
    float t2 = t * t;
    float t3 = t2 * t;
    vec3 v = 0.5f * ((2.0f * p1) + (-p0 + p2) * t + (2.0f * p0 - 5.0f * p1 + 4.0f * p2 - p3) * t2 + (-p0 + 3.0f * p1 - 3.0f * p2 + p3) * t3);
    // Gentle overshoot clamp (12% of segment span) prevents whip on sharp melee clips.
    for (int axis = 0; axis < 3; ++axis) {
        float lo = std::min(p1[axis], p2[axis]);
        float hi = std::max(p1[axis], p2[axis]);
        float pad = (hi - lo) * 0.12f;
        v[axis] = std::clamp(v[axis], lo - pad, hi + pad);
    }
    return v;
}

inline RuneJointPose BlendRunePoseCubic(const RuneJointPose& pPrev, const RuneJointPose& p0, const RuneJointPose& p1, const RuneJointPose& pNext, float t)
{
    if (t <= 0.0f) return p0;
    if (t >= 1.0f) return p1;
    RuneJointPose p;
    p.Position = CatmullRomClamped(pPrev.Position, p0.Position, p1.Position, pNext.Position, t);
    p.Scale = mix(p0.Scale, p1.Scale, t);
    if (pPrev.Rotation == p0.Rotation && p0.Rotation == p1.Rotation && p1.Rotation == pNext.Rotation) {
        p.Rotation = p0.Rotation;
    } else {
        auto qdot = [](const quaternion& a, const quaternion& b) { return a.x*b.x + a.y*b.y + a.z*b.z + a.w*b.w; };
        auto qneg = [](const quaternion& a) { return quaternion(-a.x, -a.y, -a.z, -a.w); };
        auto qPrev = normalize(quaternion::rotation_matrix(RunePoseRotation(pPrev.Rotation)));
        auto q0 = normalize(quaternion::rotation_matrix(RunePoseRotation(p0.Rotation)));
        auto q1 = normalize(quaternion::rotation_matrix(RunePoseRotation(p1.Rotation)));
        auto qNext = normalize(quaternion::rotation_matrix(RunePoseRotation(pNext.Rotation)));
        // Hemisphere continuity across the 4-frame window.
        if (qdot(qPrev, q0) < 0.0f) qPrev = qneg(qPrev);
        if (qdot(q0, q1) < 0.0f) q1 = qneg(q1);
        if (qdot(q1, qNext) < 0.0f) qNext = qneg(qNext);
        if (qdot(q0, q1) > 0.99999f && qdot(qPrev, q0) > 0.99999f && qdot(q1, qNext) > 0.99999f) {
            p.Rotation = p0.Rotation;
        } else {
            // Cubic spherical Bezier (De Casteljau slerp) with Catmull-Rom tangents.
            quaternion a0 = normalize(q0 + (q1 - qPrev) * (1.0f / 6.0f));
            quaternion a1 = normalize(q1 - (qNext - q0) * (1.0f / 6.0f));
            if (qdot(q0, a0) < 0.0f) a0 = qneg(a0);
            if (qdot(q1, a1) < 0.0f) a1 = qneg(a1);
            quaternion s0 = slerp(q0, a0, t);
            quaternion s1 = slerp(a0, a1, t);
            quaternion s2 = slerp(a1, q1, t);
            quaternion r0 = slerp(s0, s1, t);
            quaternion r1 = slerp(s1, s2, t);
            quaternion q = normalize(slerp(r0, r1, t));
            p.Rotation = RunePoseEuler(mat4::quaternion(q.x, q.y, q.z, q.w));
        }
    }
    return p;
}
