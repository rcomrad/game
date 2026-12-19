#include "level.hpp"

#include "exception.hpp"

core::LogLevel core::g_log_level = LogLevel::TRACE;

core::LogLevel
core::strToLogLevel(std::string_view const a_str)
{
    if (a_str == "none")
    {
        return core::LogLevel::NONE;
    }
    if (a_str == "spam")
    {
        return core::LogLevel::SPAM;
    }
    if (a_str == "cmd")
    {
        return core::LogLevel::CMD;
    }
    else if (a_str == "trace")
    {
        return core::LogLevel::TRACE;
    }
    else if (a_str == "info")
    {
        return core::LogLevel::INFO;
    }
    else if (a_str == "warn")
    {
        return core::LogLevel::WARN;
    }
    else if (a_str == "error")
    {
        return core::LogLevel::ERROR;
    }
    else if (a_str == "exept")
    {
        return core::LogLevel::EXEPT;
    }
    else if (a_str == "max")
    {
        return core::LogLevel::MAX;
    }

    THROW("Can't parse log level");
    return core::LogLevel::NONE;
}
