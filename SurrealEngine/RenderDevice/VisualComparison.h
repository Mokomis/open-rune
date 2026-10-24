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
inline std::atomic<float> EngineFps{0.0f};
}
