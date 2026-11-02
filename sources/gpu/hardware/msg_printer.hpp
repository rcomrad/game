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
    explicit MsgPrinter(LevelMatcher::RuleSet const& a_rules = {});

    void print(VkDebugUtilsMessageSeverityFlagBitsEXT const a_severity,
               VkDebugUtilsMessageTypeFlagsEXT const a_type,
               VkDebugUtilsMessengerCallbackDataEXT const* pCallbackData) const;

private:
    LevelMatcher m_lvl_matcher;

    static std::string getMsgType(
        vk::DebugUtilsMessageTypeFlagBitsEXT const a_type);
    static void writeLog(core::LogLevel const a_level,
                         std::string const& a_message);
};

} // namespace gpu::hard
