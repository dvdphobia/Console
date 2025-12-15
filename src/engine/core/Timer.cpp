#include "engine/core/Timer.h"
#include "engine/core/Logger.h"

namespace Engine {

ScopedTimer::ScopedTimer(const char* name)
    : m_Name(name)
    , m_StartTime(std::chrono::high_resolution_clock::now())
{
}

ScopedTimer::~ScopedTimer()
{
    auto endTime = std::chrono::high_resolution_clock::now();
    std::chrono::duration<float, std::milli> duration = endTime - m_StartTime;
    LOG_DEBUG("{} took {:.3f}ms", m_Name, duration.count());
}

} // namespace Engine
