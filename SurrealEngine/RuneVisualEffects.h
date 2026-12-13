#pragma once
#include <atomic>
#include <mutex>
#include <string>
namespace RuneVisualEffects {
inline std::atomic<bool> Enabled{true};
inline std::atomic<bool> CinematicPost{true};
inline std::atomic<bool> TaaEnabled{false};
inline std::atomic<bool> HexagonNpuEnabled{false};
inline std::atomic<bool> HexagonNpuActive{false};
inline std::atomic<float> HexagonNpuLastMs{0.0f};
inline std::mutex HexagonNpuPathMutex;
inline std::string HexagonNpuLibDir;
inline std::string HexagonNpuModelDir;
inline std::string HexagonNpuStatus{"Not initialized"};
inline std::atomic<bool> LockOnEnabled{true};
inline std::atomic<bool> LockOnToggleRequested{false};
inline std::atomic<bool> ScreenFlashes{true};
inline std::atomic<bool> ClassicDeathMessages{false};
inline std::atomic<bool> AutoPickup{false};
}
