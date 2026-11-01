#pragma once

#include "kernel/framework/logger/basic/include_me.hpp"
#include "kernel/utility/synchronization/rw_lock.hpp"
#include <vulkan/vulkan.hpp>

#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace gpu::hard
{

class LevelMatcher
{
public:
    LevelMatcher();

    void setRule(std::string const& a_name, core::LogLevel a_level);
    void removeRule(std::string const& a_name);
    void clearAllRules();

    core::LogLevel getLevel(
        vk::DebugUtilsMessageSeverityFlagBitsEXT a_severity,
        const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData) const;

private:
    mutable RWLockBase m_mutex;
    std::unordered_map<std::string, core::LogLevel> m_levels;

    void addDefaultMessageLevels();

    static core::LogLevel severityToLogLevel(
        vk::DebugUtilsMessageSeverityFlagBitsEXT a_severity);
};

} // namespace gpu::hard
