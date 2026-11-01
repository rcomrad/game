#include "msg_printer.hpp"

#include <vulkan/vulkan.hpp>

#include <format>

namespace gpu::hard
{

void
MsgPrinter::print(
    VkDebugUtilsMessageSeverityFlagBitsEXT a_severity,
    VkDebugUtilsMessageTypeFlagsEXT a_type,
    const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData) const noexcept
{
    if (pCallbackData == nullptr || pCallbackData->pMessage == nullptr)
    {
        return;
    }

    try
    {
        auto const severity =
            static_cast<vk::DebugUtilsMessageSeverityFlagBitsEXT>(a_severity);
        auto const type =
            static_cast<vk::DebugUtilsMessageTypeFlagBitsEXT>(a_type);
        auto const msg = std::format("Vulkan {} log: {}", getMsgType(type),
                                     pCallbackData->pMessage);
        writeLog(m_lvl_matcher.getLevel(severity, pCallbackData), msg);
    }
    catch (...)
    {
        // A logging failure must never unwind through the Vulkan callback.
        LOG_ERROR("Unable to print a Vulkan validation message");
    }
}

void
MsgPrinter::clearMessageLevels()
{
    m_lvl_matcher.clearAllRules();
}

void
MsgPrinter::resetMessageLevels()
{
    m_lvl_matcher.resetToDefaults();
}

std::string
MsgPrinter::getMsgType(vk::DebugUtilsMessageTypeFlagBitsEXT a_type)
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
MsgPrinter::writeLog(core::LogLevel a_level, const std::string& a_message)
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
