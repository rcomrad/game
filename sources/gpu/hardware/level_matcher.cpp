#include "level_matcher.hpp"

#include <vulkan/vulkan.hpp>

#include <mutex>
#include <shared_mutex>

namespace gpu::hard
{

LevelMatcher::LevelMatcher()
{
    addDefaultMessageLevels();

    registrateBaseCommand("vulkan msglvl clear",
                          "Clear every Vulkan message-level rule.");
    registrateBaseCommand("vulkan msglvl default",
                          "Restore the default Vulkan message-level rules.");
}

void
LevelMatcher::addDefaultMessageLevels()
{
    // // Both core checks and GPU-AV are enabled on purpose: the project
    // prefers
    // // the strictest validation configuration. The layer only warns about the
    // // resulting slowdown.
    // m_levels.insert_or_assign("VALIDATION-SETTINGS", core::LogLevel::INFO);

    // // VK_EXT_debug_utils is required by the debug callback itself.
    // m_levels.insert_or_assign("BestPractices-specialuse-extension",
    //                           core::LogLevel::INFO);

    // // GPU-AV forces the features it needs in vkCreateDevice(). These
    // messages
    // // describe the layer's own configuration, not an application problem.
    // m_levels.insert_or_assign("WARNING-GPU-Assisted-Validation",
    //                           core::LogLevel::INFO);

    setRule("BestPractices-vkBindBufferMemory-small-dedicated-allocation",
            core::LogLevel::INFO);
    setRule("BestPractices-vkBindImageMemory-small-dedicated-allocation",
            core::LogLevel::INFO);
}

void
LevelMatcher::setRule(std::string const& a_name, core::LogLevel a_level)
{
    if (a_name.empty())
    {
        THROW("Empty msg rule");
    }

    std::unique_lock<RWLockBase> const lock(m_mutex);
    m_levels.insert_or_assign(a_name, a_level);
}

void
LevelMatcher::removeRule(std::string const& a_name)
{
    std::unique_lock<RWLockBase> const lock(m_mutex);

    auto const it = m_levels.find(a_name);
    if (m_levels.end() == it)
    {
        THROW("No such rule '%s'", a_name);
    }

    m_levels.erase(a_name);
}

void
LevelMatcher::clearAllRules()
{
    std::unique_lock<RWLockBase> const lock(m_mutex);
    m_levels.clear();
}

core::LogLevel
LevelMatcher::getLevel(
    vk::DebugUtilsMessageSeverityFlagBitsEXT a_severity,
    const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData) const
{
    std::shared_lock<RWLockBase> const lock(m_mutex);
    auto const it = m_levels.find(pCallbackData->pMessageIdName);
    if (m_levels.end() == it)
    {
        return severityToLogLevel(a_severity);
    }
    return it->second;
}

core::LogLevel
LevelMatcher::severityToLogLevel(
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
LevelMatcher::clearMsgLevelsCommand(core::Command& a_command)
{
    a_command.noVars().noArgs(); // TODO: Add throw inside command checks
    clearAllRules();
    LOG_CMD("All Vulkan message-level rules cleared");
}

void
LevelMatcher::defaultMsgLevelsCommand(core::Command& a_command)
{
    a_command.noVars().noArgs();
    clearAllRules();
    addDefaultMessageLevels();
    LOG_CMD("Default Vulkan message-level rules restored");
}

} // namespace gpu::hard
