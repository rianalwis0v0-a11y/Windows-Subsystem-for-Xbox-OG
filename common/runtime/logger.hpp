#pragma once

#include <string_view>

namespace wsx {

enum class LogLevel { Info, Warning, Error };

// Writes one structured, single-line record to stderr.
void log(LogLevel level, std::string_view component, std::string_view message);

}
