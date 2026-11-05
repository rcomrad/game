#include "level_matcher.hpp"

#include <vulkan/vulkan.hpp>

#include <mutex>
#include <shared_mutex>
#include <unordered_set>
#include <utility>

#include "kernel/framework/core/kernel.hpp"

gpu::hard::LevelMatcher::LevelMatcher()
{
    KERNEL.registrateCommand(
        "vulkan msglvl",
        "Manage Vulkan message-level rules (clear | default).", "",
        [this](core::Command& a_command) { msgLevelsCommand(a_command); });
}

gpu::hard::LevelMatcher::~LevelMatcher()
{
    KERNEL.unregistrateCommand("vulkan msglvl");
}

core::LogLevel
gpu::hard::LevelMatcher::getLevel(
    vk::DebugUtilsMessageSeverityFlagBitsEXT a_severity,
    const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData) const
{
    std::shared_lock<RWLockBase> const lock(m_mutex);

    static std::unordered_set<std::string> specific_rules = {
        "Loader Message", "BestPractices-specialuse-extension",
        "VALIDATION-SETTINGS", "WARNING-GPU-Assisted-Validation"};
    auto cnt = specific_rules.count(pCallbackData->pMessageIdName);
    if (specific_rules.count(pCallbackData->pMessageIdName))
    {
        std::string_view const message = pCallbackData->pMessage;
        for (auto const& [text, lvl] : m_text_rules)
        {
            if (std::string_view::npos != message.find(text))
            {
                return lvl;
            }
        }
    }

    auto const it = m_name_rules.find(pCallbackData->pMessageIdName);
    if (m_name_rules.end() == it)
    {
        if (a_severity == vk::DebugUtilsMessageSeverityFlagBitsEXT::eWarning)
        {
            int yy = 0;
            ++yy;
        }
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

//----------------------------------------------

void
gpu::hard::LevelMatcher::setNameRule(std::string const& a_name,
                                     core::LogLevel a_level)
{
    if (a_name.empty())
    {
        THROW("Empty msg rule");
    }

    std::unique_lock<RWLockBase> const lock(m_mutex);
    m_name_rules.insert_or_assign(a_name, a_level);
}

void
gpu::hard::LevelMatcher::setTextRule(std::string const& a_name,
                                     core::LogLevel a_level)
{
    std::unique_lock<RWLockBase> const lock(m_mutex);
    m_text_rules.insert_or_assign(a_name, a_level);
}

void
gpu::hard::LevelMatcher::removeRule(std::string const& a_name)
{
    std::unique_lock<RWLockBase> const lock(m_mutex);

    auto const it = m_name_rules.find(a_name);
    if (m_name_rules.end() == it)
    {
        THROW("No such rule '%s'", a_name);
    }

    m_name_rules.erase(a_name);
}

//----------------------------------------------

void
gpu::hard::LevelMatcher::clearAllRules()
{
    std::unique_lock<RWLockBase> const lock(m_mutex);
    m_name_rules.clear();
}

void
gpu::hard::LevelMatcher::addTestRules()
{
    setTextRule(
        "Layer VK_LAYER_bandicam_helper uses API version 1.2 which is older",
        core::LogLevel::INFO);
    setTextRule("Layer VK_LAYER_OBS_HOOK uses API version 1.3 which is older",
                core::LogLevel::INFO);
    setTextRule("vkCreateInstance(): Both GPU Assisted Validation and Normal "
                "Core Check Validation are enabled",
                core::LogLevel::INFO);
    setTextRule(
        "vkCreateInstance(): Attempting to enable extension VK_EXT_debug_utils",
        core::LogLevel::INFO);
    setTextRule("vkCreateDevice(): Internal Warning: Ray Query validation "
                "option was enabled",
                core::LogLevel::INFO);
}

void
gpu::hard::LevelMatcher::addDefaultMessageLevels()
{
    setNameRule("BestPractices-vkBindBufferMemory-small-dedicated-allocation",
                core::LogLevel::INFO);
    setNameRule("BestPractices-vkBindImageMemory-small-dedicated-allocation",
                core::LogLevel::INFO);
}

//----------------------------------------------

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
        clearAllRules();
        addDefaultMessageLevels();
        LOG_CMD("Default Vulkan message-level rules set");
    }
    else if (action == "__default_for_test")
    {
        clearAllRules();
        addDefaultMessageLevels();
        addTestRules();
        LOG_CMD("__default_for_test Vulkan message-level rules set");
    }
    else if (action == "__special_test_case")
    {
        clearAllRules();
        setNameRule("test_msg_s", core::LogLevel::SPAM);
        setNameRule("test_msg_t", core::LogLevel::TRACE);
        setNameRule("test_msg_i", core::LogLevel::INFO);
        setNameRule("test_msg_w", core::LogLevel::WARN);
        setNameRule("test_msg_e", core::LogLevel::ERROR);
        LOG_CMD("__special_test_case Vulkan message-level rules set");
    }
    else
    {
        LOG_ERROR("Unknown Vulkan message-level action '%s'", action);
    }
}
