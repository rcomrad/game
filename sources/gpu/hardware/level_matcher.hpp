#pragma once

#include "kernel/framework/command/include_me.hpp"
#include "kernel/framework/logger/basic/include_me.hpp"
#include "kernel/utility/synchronization/rw_lock.hpp"
#include <vulkan/vulkan.hpp>

#include <string>
#include <unordered_map>
#include <vector>

namespace gpu::hard
{

class LevelMatcher : public core::CommandCallerManager
{
public:
    LevelMatcher();

    core::LogLevel getLevel(
        vk::DebugUtilsMessageSeverityFlagBitsEXT a_severity,
        vk::DebugUtilsMessengerCallbackDataEXT const* a_callback_data) const;

private:
    mutable RWLockBase m_mutex;
    std::unordered_map<std::string, core::LogLevel> m_name_rules;
    std::unordered_map<std::string, core::LogLevel> m_text_rules;

    void setNameRule(std::string const& a_name, core::LogLevel a_level);
    void setTextRule(std::string const& a_name, core::LogLevel a_level);
    void removeRule(std::string const& a_name);

    void clearAllRules();
    void addDebugDefaultRules();
    void addMemorySmallAllocationRule();

    static core::LogLevel severityToLogLevel(
        vk::DebugUtilsMessageSeverityFlagBitsEXT a_severity);

    void msgLevelsCommand(core::Command& a_command);
};

} // namespace gpu::hard
