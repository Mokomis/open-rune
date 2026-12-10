#pragma once
#include <atomic>
namespace RuneVisualEffects {
inline std::atomic<bool> Enabled{true};
inline std::atomic<bool> CinematicPost{true};
inline std::atomic<bool> TaaEnabled{false};
inline std::atomic<bool> LockOnEnabled{true};
inline std::atomic<bool> LockOnToggleRequested{false};
inline std::atomic<bool> ScreenFlashes{true};
inline std::atomic<bool> ClassicDeathMessages{false};
inline std::atomic<bool> AutoPickup{false};
}
