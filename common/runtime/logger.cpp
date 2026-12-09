#include "logger.hpp"

#include <chrono>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <mutex>

namespace wsx {

void log(LogLevel level, std::string_view component, std::string_view message) {
    static std::mutex output_mutex;
    const auto now = std::chrono::system_clock::now();
    const auto time = std::chrono::system_clock::to_time_t(now);
    std::tm utc{};
#if defined(_WIN32)
    gmtime_s(&utc, &time);
#else
    gmtime_r(&time, &utc);
#endif
    const char* label = "INFO";
    if (level == LogLevel::Warning) label = "WARN";
    if (level == LogLevel::Error) label = "ERROR";

    const std::lock_guard<std::mutex> lock(output_mutex);
    std::cerr << "{\"time_utc\":\"" << std::put_time(&utc, "%Y-%m-%dT%H:%M:%SZ")
              << "\",\"level\":\"" << label << "\",\"component\":\""
              << component << "\",\"message\":\"" << message << "\"}\n";
}

}
