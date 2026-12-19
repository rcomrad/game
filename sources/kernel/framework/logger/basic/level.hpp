#pragma once

#include <string_view>

namespace core
{

enum class LogLevel
{
    NONE,
    SPAM,
    CMD, // todo: swap with TRACE
    TRACE,
    INFO,
    WARN,
    ERROR,
    EXEPT,
    MAX
};

extern LogLevel g_log_level;

LogLevel
strToLogLevel(std::string_view const a_str);

} // namespace core
