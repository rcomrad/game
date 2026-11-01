#include "level_matcher.hpp"

#include <vulkan/vulkan.hpp>

#include <mutex>
#include <shared_mutex>

namespace gpu::hard
{

LevelMatcher::LevelMatcher()
{
    std::unique_lock<RWLockBase> const lock(m_mutex);
    addDefaultMessageLevels();
}

void
LevelMatcher::addDefaultMessageLevels()
{
    // Both core checks and GPU-AV are enabled on purpose: the project prefers
    // the strictest validation configuration. The layer only warns about the
    // resulting slowdown.
    m_levels.insert_or_assign("VALIDATION-SETTINGS", core::LogLevel::INFO);

    // VK_EXT_debug_utils is required by the debug callback itself.
    m_levels.insert_or_assign("BestPractices-specialuse-extension",
                              core::LogLevel::INFO);

    // GPU-AV forces the features it needs in vkCreateDevice(). These messages
    // describe the layer's own configuration, not an application problem.
    m_levels.insert_or_assign("WARNING-GPU-Assisted-Validation",
                              core::LogLevel::INFO);

    m_levels.insert_or_assign(
        "BestPractices-vkBindBufferMemory-small-dedicated-allocation",
        core::LogLevel::INFO);
    m_levels.insert_or_assign(
        "BestPractices-vkBindImageMemory-small-dedicated-allocation",
        core::LogLevel::INFO);

#ifdef TESTING
    // Implicit third-party layers installed on the test machine (screen
    // capture tools, overlays, ...) may be older than the requested Vulkan
    // version. They are outside the project, so keep their version notices
    // out of the test warning stream. Errors with this id name are not
    // affected because only warnings are remapped.
    m_levels.insert_or_assign("Loader Message", core::LogLevel::INFO);
#endif
}

void
LevelMatcher::resetToDefaults()
{
    std::unique_lock<RWLockBase> const lock(m_mutex);
    m_levels.clear();
    addDefaultMessageLevels();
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

} // namespace gpu::hard
