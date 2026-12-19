#include "level_matcher.hpp"

#include "kernel/framework/command/registrate_command.hpp"
#include <vulkan/vulkan.hpp>

#include <mutex>
#include <shared_mutex>
#include <unordered_set>
#include <utility>

gpu::hard::LevelMatcher::LevelMatcher()
{
    REGISTRATE_COMMAND(msgLevelsCommand, "vulkan msglvl",
                       "Manage Vulkan message-level rules.", "clear");
}

core::LogLevel
gpu::hard::LevelMatcher::getLevel(
    vk::DebugUtilsMessageSeverityFlagBitsEXT a_severity,
    vk::DebugUtilsMessengerCallbackDataEXT const* a_callback_data) const
{
    std::shared_lock<RWLockBase> const lock(m_mutex);

    static std::unordered_set<std::string> specific_rules = {
        "Loader Message", "BestPractices-specialuse-extension",
        "VALIDATION-SETTINGS", "WARNING-GPU-Assisted-Validation"};
    auto cnt = specific_rules.count(a_callback_data->pMessageIdName);
    if (specific_rules.count(a_callback_data->pMessageIdName))
    {
        std::string_view const message = a_callback_data->pMessage;
        for (auto const& [text, lvl] : m_text_rules)
        {
            if (std::string_view::npos != message.find(text))
            {
                return lvl;
            }
        }
    }

    auto const it = m_name_rules.find(a_callback_data->pMessageIdName);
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
gpu::hard::LevelMatcher::addTestDefaultRules()
{
    // setTextRule(
    //     "Layer VK_LAYER_bandicam_helper uses API version 1.2 which is older",
    //     core::LogLevel::NONE);
    // setTextRule("Layer VK_LAYER_OBS_HOOK uses API version 1.3 which is
    // older",
    //             core::LogLevel::NONE);
    setTextRule("Both GPU Assisted Validation and Normal Core Check Validation "
                "are enabled",
                core::LogLevel::NONE);
    // setTextRule(
    //     "vkCreateInstance(): Attempting to enable extension
    //     VK_EXT_debug_utils", core::LogLevel::NONE);
    // setTextRule("vkCreateDevice(): Internal Warning: Ray Query validation "
    //             "option was enabled",
    //             core::LogLevel::NONE);
}

void
gpu::hard::LevelMatcher::addMemorySmallAllocationRule()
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
    a_command.argCount(1).noVars();

    std::string const& action = a_command.arguments[0];
    if (action == "clear")
    {
        clearAllRules();
        LOG_CMD("All Vulkan message-level rules cleared");
    }
    else if (action == "__test_default")
    {
        clearAllRules();
        addTestDefaultRules();
        LOG_CMD("Vulkan message-level rules default for tests now are imposed");
    }
    else if (action == "__tests_memory")
    {
        clearAllRules();
        addTestDefaultRules();
        addMemorySmallAllocationRule();
        LOG_CMD("Vulkan message-level rules now ignores small dedicated memory "
                "allocation");
    }
    else if (action == "__tests_special_case")
    {
        clearAllRules();
        addTestDefaultRules();
        setNameRule("test_msg_s", core::LogLevel::SPAM);
        setNameRule("test_msg_t", core::LogLevel::TRACE);
        setNameRule("test_msg_i", core::LogLevel::INFO);
        setNameRule("test_msg_w", core::LogLevel::WARN);
        setNameRule("test_msg_e", core::LogLevel::ERROR);
        LOG_CMD("Tests special message-level rules now imposed");
    }
    else
    {
        LOG_ERROR("Unknown Vulkan message-level action '%s'", action);
    }
}
