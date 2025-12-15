#pragma once

#include <string>
#include <format>
#include <iostream>
#include <fstream>
#include <mutex>
#include <chrono>

namespace Engine {

enum class LogLevel {
    Trace,
    Debug,
    Info,
    Warning,
    Error,
    Fatal
};

class Logger {
public:
    static void Init();
    static void Shutdown();

    template<typename... Args>
    static void Log(LogLevel level, const std::string& fmt, Args&&... args) {
        std::string message;
        if constexpr (sizeof...(args) > 0) {
            message = std::vformat(fmt, std::make_format_args(args...));
        } else {
            message = fmt;
        }
        LogMessage(level, message);
    }

private:
    static void LogMessage(LogLevel level, const std::string& message);
    static const char* LevelToString(LogLevel level);
    static const char* LevelToColor(LogLevel level);

    static std::mutex s_Mutex;
    static std::ofstream s_LogFile;
    static bool s_Initialized;
};

// Convenience macros
#define LOG_TRACE(...)   ::Engine::Logger::Log(::Engine::LogLevel::Trace, __VA_ARGS__)
#define LOG_DEBUG(...)   ::Engine::Logger::Log(::Engine::LogLevel::Debug, __VA_ARGS__)
#define LOG_INFO(...)    ::Engine::Logger::Log(::Engine::LogLevel::Info, __VA_ARGS__)
#define LOG_WARNING(...) ::Engine::Logger::Log(::Engine::LogLevel::Warning, __VA_ARGS__)
#define LOG_ERROR(...)   ::Engine::Logger::Log(::Engine::LogLevel::Error, __VA_ARGS__)
#define LOG_FATAL(...)   ::Engine::Logger::Log(::Engine::LogLevel::Fatal, __VA_ARGS__)

#ifdef _DEBUG
    #define ENGINE_ASSERT(condition, message) \
        do { \
            if (!(condition)) { \
                LOG_FATAL("Assertion failed: {} at {}:{}", message, __FILE__, __LINE__); \
                __debugbreak(); \
            } \
        } while(false)
#else
    #define ENGINE_ASSERT(condition, message) ((void)0)
#endif

} // namespace Engine
