#include "level_matcher.hpp"

#include <vulkan/vulkan.hpp>

#include <mutex>
#include <shared_mutex>
#include <utility>

gpu::hard::LevelMatcher::LevelMatcher(RuleSet const& a_rules)
{
    addRules(a_rules);

    registrateBaseCommand(
        "vulkan msglvl",
        "Manage Vulkan message-level rules (clear | default).");
}

gpu::hard::LevelMatcher::RuleSet
gpu::hard::LevelMatcher::defaultRules()
{
    // The current allocation strategy uses dedicated allocations for buffers
    // and images; the best-practices performance warning about them is not
    // actionable.
    RuleSet rules;
    rules.push_back(
        {"BestPractices-vkBindBufferMemory-small-dedicated-allocation",
         core::LogLevel::INFO});
    rules.push_back(
        {"BestPractices-vkBindImageMemory-small-dedicated-allocation",
         core::LogLevel::INFO});
    return rules;
}

gpu::hard::LevelMatcher::RuleSet
gpu::hard::LevelMatcher::testRules()
{
    RuleSet rules = defaultRules();

    // Both core checks and GPU-AV are enabled on purpose: the project prefers
    // the strictest validation configuration. The layer only warns about the
    // resulting slowdown.
    rules.push_back({"VALIDATION-SETTINGS", core::LogLevel::INFO});

    // VK_EXT_debug_utils is required by the debug callback itself, so the
    // best-practices warning about it is not actionable.
    rules.push_back(
        {"BestPractices-specialuse-extension", core::LogLevel::INFO});

    // GPU-AV forces the features it needs in vkCreateDevice(). These messages
    // describe the layer's own configuration, not an application problem.
    rules.push_back({"WARNING-GPU-Assisted-Validation", core::LogLevel::INFO});

    // Implicit third-party layers installed on the test machine (screen
    // capture tools, overlays, ...) may be older than the requested Vulkan
    // version. They are outside the project, so keep their version notices out
    // of the test warning stream. Only warnings are remapped, so loader errors
    // remain errors.
    rules.push_back({"Loader Message", core::LogLevel::INFO});
    return rules;
}

std::unordered_map<std::string, core::LogLevel>
gpu::hard::LevelMatcher::buildRuleMap(RuleSet const& a_rules)
{
    std::unordered_map<std::string, core::LogLevel> rules;
    for (auto const& rule : a_rules)
    {
        if (rule.name.empty())
        {
            THROW("Empty msg rule");
        }
        rules.insert_or_assign(rule.name, rule.level);
    }
    return rules;
}

void
gpu::hard::LevelMatcher::addRules(RuleSet const& a_rules)
{
    auto const rules = buildRuleMap(a_rules);

    std::unique_lock<RWLockBase> const lock(m_mutex);
    for (auto const& [name, level] : rules)
    {
        m_levels.insert_or_assign(name, level);
    }
}

void
gpu::hard::LevelMatcher::replaceRules(RuleSet const& a_rules)
{
    auto rules = buildRuleMap(a_rules);

    std::unique_lock<RWLockBase> const lock(m_mutex);
    m_levels = std::move(rules);
}

void
gpu::hard::LevelMatcher::clearAllRules()
{
    std::unique_lock<RWLockBase> const lock(m_mutex);
    m_levels.clear();
}

core::LogLevel
gpu::hard::LevelMatcher::getLevel(
    vk::DebugUtilsMessageSeverityFlagBitsEXT a_severity,
    const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData) const
{
    // Rules only remap warnings. Errors keep their severity even when their
    // message id is also used for harmless informational messages (the loader
    // uses "Loader Message" for both, for example).
    if (a_severity != vk::DebugUtilsMessageSeverityFlagBitsEXT::eWarning ||
        pCallbackData == nullptr || pCallbackData->pMessageIdName == nullptr)
    {
        return severityToLogLevel(a_severity);
    }

    std::shared_lock<RWLockBase> const lock(m_mutex);
    auto const it = m_levels.find(pCallbackData->pMessageIdName);
    if (m_levels.end() == it)
    {
        return severityToLogLevel(a_severity);
    }
    return it->second;
}

core::LogLevel
gpu::hard::LevelMatcher::severityToLogLevel(
    vk::DebugUtilsMessageSeverityFlagBitsEXT a_severity)
{
    switch (a_severity)
    {
        case vk::DebugUtilsMessageSeverityFlagBitsEXT::eVerbose:
            return core::LogLevel::SPAM;
        case vk::DebugUtilsMessageSeverityFlagBitsEXT::eInfo:
            return core::LogLevel::SPAM;
        case vk::DebugUtilsMessageSeverityFlagBitsEXT::eWarning:
            return core::LogLevel::WARN;
        case vk::DebugUtilsMessageSeverityFlagBitsEXT::eError:
            return core::LogLevel::ERROR;
        default:
            return core::LogLevel::ERROR;
    }
}

void
gpu::hard::LevelMatcher::msgLevelsCommand(core::Command& a_command)
{
    if (!a_command.argCount(1).noVars())
    {
        return;
    }

    std::string const& action = a_command.arguments[0];
    if (action == "clear")
    {
        clearAllRules();
        LOG_CMD("All Vulkan message-level rules cleared");
    }
    else if (action == "default")
    {
        replaceRules(defaultRules());
        LOG_CMD("Default Vulkan message-level rules restored");
    }
    else
    {
        LOG_ERROR("Unknown Vulkan message-level action '%s'", action);
    }
}
