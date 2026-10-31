#define VULKAN_HPP_DISPATCH_LOADER_DYNAMIC 1
#include "debug_callback.hpp"

#include <vulkan/vulkan.hpp>

#include <algorithm>
#include <format>
#include <mutex>
#include <string_view>
#include <vector>

// ******

VULKAN_HPP_DEFAULT_DISPATCH_LOADER_DYNAMIC_STORAGE

namespace
{

struct MessageLevelRule
{
    uint32_t message_id  = 0;
    bool match_by_id     = false;
    std::string pattern;
    core::LogLevel level = core::LogLevel::WARN;
};

std::mutex&
rulesMutex()
{
    static std::mutex mutex;
    return mutex;
}

std::vector<MessageLevelRule>&
userRules()
{
    static std::vector<MessageLevelRule> rules;
    return rules;
}

MessageLevelRule
patternRule(const char* a_pattern, core::LogLevel a_level)
{
    MessageLevelRule rule;
    rule.pattern = a_pattern;
    rule.level   = a_level;
    return rule;
}

const std::vector<MessageLevelRule>&
defaultRules()
{
    static const std::vector<MessageLevelRule> rules = {
        // Both core checks and GPU-AV are enabled on purpose: the project
        // prefers the strictest validation configuration. The layer only
        // warns about the resulting slowdown.
        patternRule("Both GPU Assisted Validation and Normal Core Check "
                    "Validation are enabled",
                    core::LogLevel::INFO),
        // VK_EXT_debug_utils is required by the debug callback itself.
        patternRule("Attempting to enable extension VK_EXT_debug_utils",
                    core::LogLevel::INFO),
        // GPU-AV forces the features it needs in vkCreateDevice(). These
        // messages describe the layer's own configuration, not an
        // application problem. Keep the patterns specific: a new internal
        // warning should stay visible until it is reviewed.
        patternRule("vkCreateDevice(): Internal Warning: Forcing",
                    core::LogLevel::INFO),
        patternRule(
            "vkCreateDevice(): Internal Warning: Adding a VkPhysicalDevice",
            core::LogLevel::INFO),
        patternRule("vkCreateDevice(): Internal Warning: Ray Query validation "
                    "option",
                    core::LogLevel::INFO),
    };
    return rules;
}

bool
matches(const MessageLevelRule& a_rule,
        uint32_t a_message_id,
        std::string_view a_message_id_name,
        std::string_view a_message)
{
    if (a_rule.match_by_id)
    {
        return a_rule.message_id == a_message_id;
    }
    if (!a_message_id_name.empty() &&
        a_message_id_name.find(a_rule.pattern) != std::string_view::npos)
    {
        return true;
    }
    return a_message.find(a_rule.pattern) != std::string_view::npos;
}

core::LogLevel
severityToLogLevel(vk::DebugUtilsMessageSeverityFlagBitsEXT a_severity)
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
            return core::LogLevel::WARN;
    }
}

core::LogLevel
getMessageLevel(vk::DebugUtilsMessageSeverityFlagBitsEXT a_severity,
                const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData)
{
    const auto default_level = severityToLogLevel(a_severity);
    if (pCallbackData == nullptr)
    {
        return default_level;
    }

    const auto message_id = pCallbackData->messageIdNumber;
    const std::string_view id_name =
        pCallbackData->pMessageIdName != nullptr ? pCallbackData->pMessageIdName
                                                 : "";
    const std::string_view message =
        pCallbackData->pMessage != nullptr ? pCallbackData->pMessage : "";

    {
        std::lock_guard<std::mutex> lock(rulesMutex());
        const auto& rules = userRules();
        for (auto it = rules.rbegin(); it != rules.rend(); ++it)
        {
            if (matches(*it, message_id, id_name, message))
            {
                return it->level;
            }
        }
    }

    const auto& rules = defaultRules();
    for (auto it = rules.rbegin(); it != rules.rend(); ++it)
    {
        if (matches(*it, message_id, id_name, message))
        {
            return it->level;
        }
    }

    return default_level;
}

static VKAPI_ATTR VkBool32 VKAPI_CALL
debugCallback(VkDebugUtilsMessageSeverityFlagBitsEXT a_severity,
              VkDebugUtilsMessageTypeFlagsEXT a_type,
              const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData,
              void* pUserData)
{
    auto type = gpu::hard::DebugCallback::getMsgType(
        static_cast<vk::DebugUtilsMessageTypeFlagBitsEXT>(a_type));

    const std::string_view message =
        pCallbackData->pMessage != nullptr ? pCallbackData->pMessage : "";
    std::string log_msg = std::format("Vulkan {} log: {}", type, message);

    // To print object address
    // for (decltype(pCallbackData->objectCount) i = 0;
    //      i < pCallbackData->objectCount; i++)
    // {
    //     log_msg +=
    //         std::format("\n\t{}", pCallbackData->pObjects[i].objectHandle);
    // }

    const auto level = ::getMessageLevel(
        static_cast<vk::DebugUtilsMessageSeverityFlagBitsEXT>(a_severity),
        pCallbackData);

    switch (level)
    {
        case core::LogLevel::NUN:
            break;
        case core::LogLevel::SPAM:
            LOG_SPAM("%s", log_msg);
            break;
        case core::LogLevel::CMD:
            LOG_CMD("%s", log_msg);
            break;
        case core::LogLevel::TRACE:
            LOG_TRACE("%s", log_msg);
            break;
        case core::LogLevel::INFO:
            LOG_INFO("%s", log_msg);
            break;
        case core::LogLevel::WARN:
            LOG_WARNING("%s", log_msg);
            break;
        case core::LogLevel::ERROR:
            LOG_ERROR("%s", log_msg);
            break;
        case core::LogLevel::EXEPT:
            LOG_EXEPT("%s", log_msg);
            break;
    }

    return VK_FALSE; // The calling function should not be aborted
}

}; // namespace

namespace gpu::hard
{

void
DebugCallback::setMessageLevel(std::string a_pattern, core::LogLevel a_level)
{
    if (a_pattern.empty())
    {
        return;
    }

    MessageLevelRule rule;
    rule.pattern = std::move(a_pattern);
    rule.level   = a_level;

    std::lock_guard<std::mutex> lock(rulesMutex());
    auto& rules = userRules();
    std::erase_if(rules,
                  [&rule](const MessageLevelRule& a_rule)
                  {
                      return !a_rule.match_by_id &&
                             a_rule.pattern == rule.pattern;
                  });
    rules.push_back(std::move(rule));
}

void
DebugCallback::setMessageLevelById(uint32_t a_message_id,
                                   core::LogLevel a_level)
{
    MessageLevelRule rule;
    rule.message_id  = a_message_id;
    rule.match_by_id = true;
    rule.level       = a_level;

    std::lock_guard<std::mutex> lock(rulesMutex());
    auto& rules = userRules();
    std::erase_if(rules,
                  [a_message_id](const MessageLevelRule& a_rule)
                  {
                      return a_rule.match_by_id &&
                             a_rule.message_id == a_message_id;
                  });
    rules.push_back(std::move(rule));
}

void
DebugCallback::removeMessageLevel(std::string_view a_pattern)
{
    std::lock_guard<std::mutex> lock(rulesMutex());
    auto& rules = userRules();
    std::erase_if(rules,
                  [a_pattern](const MessageLevelRule& a_rule)
                  {
                      return !a_rule.match_by_id &&
                             a_rule.pattern == a_pattern;
                  });
}

void
DebugCallback::clearMessageLevels()
{
    std::lock_guard<std::mutex> lock(rulesMutex());
    userRules().clear();
}

void
DebugCallback::subscribe(vk::Instance a_instance)
{
    SCOPED_TRACE_FUNC("Subscribe to debug message callback");

    static vk::detail::DynamicLoader dl;
    auto vkGetInstanceProcAddr =
        dl.getProcAddress<PFN_vkGetInstanceProcAddr>("vkGetInstanceProcAddr");
    VULKAN_HPP_DEFAULT_DISPATCHER.init(vkGetInstanceProcAddr);
    VULKAN_HPP_DEFAULT_DISPATCHER.init(a_instance);
    m_messenger =
        a_instance.createDebugUtilsMessengerEXTUnique(generateCreateInfo());
}

vk::DebugUtilsMessengerCreateInfoEXT
DebugCallback::generateCreateInfo() noexcept
{
    vk::DebugUtilsMessengerCreateInfoEXT info;

    info.setMessageSeverity(vk::DebugUtilsMessageSeverityFlagBitsEXT::eVerbose |
                            vk::DebugUtilsMessageSeverityFlagBitsEXT::eInfo |
                            vk::DebugUtilsMessageSeverityFlagBitsEXT::eWarning |
                            vk::DebugUtilsMessageSeverityFlagBitsEXT::eError)
        .setMessageType(vk::DebugUtilsMessageTypeFlagBitsEXT::eGeneral |
                        vk::DebugUtilsMessageTypeFlagBitsEXT::eValidation |
                        vk::DebugUtilsMessageTypeFlagBitsEXT::ePerformance)
        .setPfnUserCallback(&debugCallback);

    return info;
}

std::string
DebugCallback::getMsgType(vk::DebugUtilsMessageTypeFlagBitsEXT a_type)
{
    using std::string_literals::operator""s;
    switch (a_type)
    {
        case vk::DebugUtilsMessageTypeFlagBitsEXT::eGeneral:
            return "general";
        case vk::DebugUtilsMessageTypeFlagBitsEXT::eValidation:
            return "validation";
        case vk::DebugUtilsMessageTypeFlagBitsEXT::ePerformance:
            return "performance";
        case vk::DebugUtilsMessageTypeFlagBitsEXT::eDeviceAddressBinding:
            return "device address binding";
        default:
            return "invalid ("s +
                   vk::toHexString(static_cast<uint32_t>(a_type)) + ")"s;
    }
}

} // namespace gpu::hard
