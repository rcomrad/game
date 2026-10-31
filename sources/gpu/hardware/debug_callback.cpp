#include "debug_callback.hpp"

#include <vulkan/vulkan.hpp>

#include <format>
#include <mutex>
#include <shared_mutex>
#include <utility>

namespace gpu::hard
{

DebugCallback::DebugCallback(
    std::vector<MessageLevelRule> a_message_levels)
{
    addDefaultMessageLevels();

    for (auto& rule : a_message_levels)
    {
        setMessageLevel(std::move(rule.message_id_name), rule.level);
    }
}

void
DebugCallback::setMessageLevel(std::string a_message_id_name,
                               core::LogLevel a_level)
{
    if (a_message_id_name.empty())
    {
        return;
    }

    std::unique_lock<RWLock<>> lock(m_message_levels_lock);
    m_message_levels.insert_or_assign(std::move(a_message_id_name), a_level);
}

void
DebugCallback::removeMessageLevel(std::string_view a_message_id_name)
{
    std::unique_lock<RWLock<>> lock(m_message_levels_lock);
    m_message_levels.erase(std::string(a_message_id_name));
}

void
DebugCallback::clearMessageLevels()
{
    std::unique_lock<RWLock<>> lock(m_message_levels_lock);
    m_message_levels.clear();
}

void
DebugCallback::subscribe(vk::Instance a_instance)
{
    SCOPED_TRACE_FUNC("Subscribe to debug message callback");

    auto vkGetInstanceProcAddr =
        m_loader.getProcAddress<PFN_vkGetInstanceProcAddr>(
            "vkGetInstanceProcAddr");
    if (vkGetInstanceProcAddr == nullptr)
    {
        THROW("No vkGetInstanceProcAddr");
    }
    m_dispatch.init(vkGetInstanceProcAddr);
    m_dispatch.init(a_instance);

    // The UniqueHandle and its deleter must use the same explicitly
    // initialized dispatcher; the static/default dispatcher has a different
    // type and cannot be mixed with this handle.
    m_messenger = a_instance.createDebugUtilsMessengerEXTUnique(
        generateCreateInfo(), nullptr, m_dispatch);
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
        .setPUserData(this)
        .setPfnUserCallback(&DebugCallback::debugCallback);

    return info;
}

VKAPI_ATTR VkBool32 VKAPI_CALL
DebugCallback::debugCallback(
    VkDebugUtilsMessageSeverityFlagBitsEXT a_severity,
    VkDebugUtilsMessageTypeFlagsEXT a_type,
    const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData,
    void* pUserData)
{
    auto* callback = static_cast<DebugCallback*>(pUserData);
    if (callback != nullptr)
    {
        callback->processMessage(
            static_cast<vk::DebugUtilsMessageSeverityFlagBitsEXT>(a_severity),
            static_cast<vk::DebugUtilsMessageTypeFlagBitsEXT>(a_type),
            pCallbackData);
    }

    return VK_FALSE; // The calling function should not be aborted
}

void
DebugCallback::addDefaultMessageLevels()
{
    // Both core checks and GPU-AV are enabled on purpose: the project prefers
    // the strictest validation configuration. The layer only warns about the
    // resulting slowdown.
    setMessageLevel("VALIDATION-SETTINGS", core::LogLevel::INFO);

    // VK_EXT_debug_utils is required by the debug callback itself.
    setMessageLevel("BestPractices-specialuse-extension",
                    core::LogLevel::INFO);

    // GPU-AV forces the features it needs in vkCreateDevice(). These messages
    // describe the layer's own configuration, not an application problem.
    setMessageLevel("WARNING-GPU-Assisted-Validation",
                    core::LogLevel::INFO);
}

void
DebugCallback::processMessage(
    vk::DebugUtilsMessageSeverityFlagBitsEXT a_severity,
    vk::DebugUtilsMessageTypeFlagBitsEXT a_type,
    const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData) const
{
    const std::string_view message =
        pCallbackData != nullptr && pCallbackData->pMessage != nullptr
            ? pCallbackData->pMessage
            : "";
    const std::string log_msg =
        std::format("Vulkan {} log: {}", getMsgType(a_type), message);

    writeLog(getMessageLevel(a_severity, pCallbackData), log_msg);
}

core::LogLevel
DebugCallback::getMessageLevel(
    vk::DebugUtilsMessageSeverityFlagBitsEXT a_severity,
    const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData) const
{
    const auto default_level = severityToLogLevel(a_severity);

    // Only warnings can be remapped. Errors and informational messages must
    // keep their original level.
    if (a_severity != vk::DebugUtilsMessageSeverityFlagBitsEXT::eWarning ||
        pCallbackData == nullptr || pCallbackData->pMessageIdName == nullptr)
    {
        return default_level;
    }

    std::shared_lock<RWLock<>> lock(m_message_levels_lock);
    auto rule = m_message_levels.find(pCallbackData->pMessageIdName);
    if (rule == m_message_levels.end())
    {
        return default_level;
    }

    return rule->second;
}

core::LogLevel
DebugCallback::severityToLogLevel(
    vk::DebugUtilsMessageSeverityFlagBitsEXT a_severity) const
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

std::string
DebugCallback::getMsgType(vk::DebugUtilsMessageTypeFlagBitsEXT a_type) const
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

void
DebugCallback::writeLog(core::LogLevel a_level,
                        const std::string& a_message) const
{
    switch (a_level)
    {
        case core::LogLevel::NUN:
            break;
        case core::LogLevel::SPAM:
            LOG_SPAM("%s", a_message);
            break;
        case core::LogLevel::CMD:
            LOG_CMD("%s", a_message);
            break;
        case core::LogLevel::TRACE:
            LOG_TRACE("%s", a_message);
            break;
        case core::LogLevel::INFO:
            LOG_INFO("%s", a_message);
            break;
        case core::LogLevel::WARN:
            LOG_WARNING("%s", a_message);
            break;
        case core::LogLevel::ERROR:
            LOG_ERROR("%s", a_message);
            break;
        case core::LogLevel::EXEPT:
            LOG_EXEPT("%s", a_message);
            break;
    }
}

} // namespace gpu::hard
