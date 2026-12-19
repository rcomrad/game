#pragma once

#include "kernel/framework/logger/basic/include_me.hpp"
#include <vulkan/vulkan.hpp>

#include <string>

#include "level_matcher.hpp"

namespace gpu::hard
{

class MsgPrinter
{
public:
    core::LogLevel print(
        vk::DebugUtilsMessageSeverityFlagBitsEXT const a_severity,
        vk::DebugUtilsMessageTypeFlagsEXT const a_type,
        vk::DebugUtilsMessengerCallbackDataEXT const* a_callback_data) const;

private:
    LevelMatcher m_lvl_matcher;

    static std::string getMsgType(
        vk::DebugUtilsMessageTypeFlagsEXT const a_type);
    static void writeLog(core::LogLevel const a_level,
                         std::string const& a_message);
};

} // namespace gpu::hard
