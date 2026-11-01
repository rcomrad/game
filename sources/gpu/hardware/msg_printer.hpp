#pragma once

#include "kernel/framework/logger/basic/include_me.hpp"
#include "kernel/utility/synchronization/rw_lock.hpp"
#include <vulkan/vulkan.hpp>

#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

#include "level_matcher.hpp"

namespace gpu::hard
{

class MsgPrinter
{
public:
    void print(VkDebugUtilsMessageSeverityFlagBitsEXT a_severity,
               VkDebugUtilsMessageTypeFlagsEXT a_type,
               const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData) const;

private:
    LevelMatcher m_lvl_matcher;

    static std::string getMsgType(vk::DebugUtilsMessageTypeFlagBitsEXT a_type);
    static void writeLog(core::LogLevel a_level, const std::string& a_message);
};

} // namespace gpu::hard
