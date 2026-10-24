#pragma once

#include <atomic>

// Android only queues this request. Map and actor changes run between frames.
namespace RuneCombat
{
inline std::atomic<bool> RequestedNewFight{false};
inline std::atomic<bool> Ready{false};
}
