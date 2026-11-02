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

class LevelMatcher : public core::CommandCaller
{
public:
    struct Rule
    {
        std::string name;
        core::LogLevel level;
    };
    using RuleSet = std::vector<Rule>;

    explicit LevelMatcher(RuleSet const& a_rules = {});

    core::LogLevel getLevel(
        vk::DebugUtilsMessageSeverityFlagBitsEXT a_severity,
        const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData) const;

    // Rules restored by "vulkan msglvl default".
    static RuleSet defaultRules();

    // Test-environment rules: defaultRules plus suppression of messages
    // produced by the local validation-layer configuration and by implicit
    // third-party layers. Only warnings are remapped, so loader errors stay
    // visible.
    static RuleSet testRules();

private:
    mutable RWLockBase m_mutex;
    std::unordered_map<std::string, core::LogLevel> m_levels;

    static std::unordered_map<std::string, core::LogLevel> buildRuleMap(
        RuleSet const& a_rules);
    void addRules(RuleSet const& a_rules);
    void replaceRules(RuleSet const& a_rules);
    void clearAllRules();

    static core::LogLevel severityToLogLevel(
        vk::DebugUtilsMessageSeverityFlagBitsEXT a_severity);

    COMMAND_HANDLER(msgLevelsCommand, 0);
};

} // namespace gpu::hard
