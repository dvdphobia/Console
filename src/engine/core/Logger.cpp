#include "engine/core/Logger.h"
#include <iomanip>
#include <sstream>

#ifdef _WIN32
#include <Windows.h>
#endif

namespace Engine {

std::mutex Logger::s_Mutex;
std::ofstream Logger::s_LogFile;
bool Logger::s_Initialized = false;

void Logger::Init()
{
    if (s_Initialized) return;

#ifdef _WIN32
    // Enable ANSI colors in Windows console
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(hOut, dwMode);
#endif

    s_LogFile.open("engine.log", std::ios::out | std::ios::trunc);
    s_Initialized = true;
}

void Logger::Shutdown()
{
    if (s_LogFile.is_open()) {
        s_LogFile.close();
    }
    s_Initialized = false;
}

void Logger::LogMessage(LogLevel level, const std::string& message)
{
    std::lock_guard<std::mutex> lock(s_Mutex);

    // Get current time
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);
    std::tm tm;
#ifdef _WIN32
    localtime_s(&tm, &time);
#else
    localtime_r(&time, &tm);
#endif

    std::stringstream timestamp;
    timestamp << std::put_time(&tm, "%H:%M:%S");

    // Console output with colors
    std::cout << LevelToColor(level) 
              << "[" << timestamp.str() << "] "
              << "[" << LevelToString(level) << "] "
              << message 
              << "\033[0m" << std::endl;

    // File output without colors
    if (s_LogFile.is_open()) {
        s_LogFile << "[" << timestamp.str() << "] "
                  << "[" << LevelToString(level) << "] "
                  << message << std::endl;
    }
}

const char* Logger::LevelToString(LogLevel level)
{
    switch (level) {
        case LogLevel::Trace:   return "TRACE";
        case LogLevel::Debug:   return "DEBUG";
        case LogLevel::Info:    return "INFO";
        case LogLevel::Warning: return "WARN";
        case LogLevel::Error:   return "ERROR";
        case LogLevel::Fatal:   return "FATAL";
        default:                return "UNKNOWN";
    }
}

const char* Logger::LevelToColor(LogLevel level)
{
    switch (level) {
        case LogLevel::Trace:   return "\033[37m";      // White
        case LogLevel::Debug:   return "\033[36m";      // Cyan
        case LogLevel::Info:    return "\033[32m";      // Green
        case LogLevel::Warning: return "\033[33m";      // Yellow
        case LogLevel::Error:   return "\033[31m";      // Red
        case LogLevel::Fatal:   return "\033[35m";      // Magenta
        default:                return "\033[0m";       // Reset
    }
}

} // namespace Engine
