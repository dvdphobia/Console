#pragma once

#include <chrono>

namespace Engine {

class Timer {
public:
    Timer()
        : m_LastTime(std::chrono::high_resolution_clock::now())
        , m_DeltaTime(0.0f)
        , m_TotalTime(0.0f)
    {}

    // Returns delta time in seconds
    float Tick()
    {
        auto currentTime = std::chrono::high_resolution_clock::now();
        std::chrono::duration<float> delta = currentTime - m_LastTime;
        m_LastTime = currentTime;
        
        m_DeltaTime = delta.count();
        m_TotalTime += m_DeltaTime;
        
        return m_DeltaTime;
    }

    float GetDeltaTime() const { return m_DeltaTime; }
    float GetTotalTime() const { return m_TotalTime; }
    float GetFPS() const { return m_DeltaTime > 0.0f ? 1.0f / m_DeltaTime : 0.0f; }

    void Reset()
    {
        m_LastTime = std::chrono::high_resolution_clock::now();
        m_DeltaTime = 0.0f;
        m_TotalTime = 0.0f;
    }

private:
    std::chrono::high_resolution_clock::time_point m_LastTime;
    float m_DeltaTime;
    float m_TotalTime;
};

// Scoped timer for profiling
class ScopedTimer {
public:
    ScopedTimer(const char* name);
    ~ScopedTimer();

private:
    const char* m_Name;
    std::chrono::high_resolution_clock::time_point m_StartTime;
};

#define PROFILE_SCOPE(name) ::Engine::ScopedTimer timer##__LINE__(name)
#define PROFILE_FUNCTION() PROFILE_SCOPE(__FUNCTION__)

} // namespace Engine
