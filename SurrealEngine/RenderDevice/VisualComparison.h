#pragma once

#include <atomic>

// UI requests are consumed only on the engine thread, between frames.
// These are session diagnostics, separate from the game's saved configuration.
namespace VisualComparison
{
inline std::atomic<int> RequestedMode{-1};
inline std::atomic<int> AppliedMode{-1};
inline std::atomic<int> RequestedUpscale{-1};
inline std::atomic<int> AppliedUpscale{-1};
// bits 0-1: sharpening (0/1/2), bit 2: 16x filtering, bits 3-4: shadow lift (0/1/2).
inline std::atomic<int> RequestedClarity{-1};
inline std::atomic<int> AppliedClarity{-1};
inline std::atomic<float> EngineFps{0.0f};
}
