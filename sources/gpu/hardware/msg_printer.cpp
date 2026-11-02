#include "msg_printer.hpp"

#include <vulkan/vulkan.hpp>

#include <format>

namespace gpu::hard
{

MsgPrinter::MsgPrinter(LevelMatcher::RuleSet const& a_rules)
    : m_lvl_matcher(a_rules)
{
}

void
MsgPrinter::print(
    VkDebugUtilsMessageSeverityFlagBitsEXT const a_severity,
    VkDebugUtilsMessageTypeFlagsEXT const a_type,
    VkDebugUtilsMessengerCallbackDataEXT const* pCallbackData) const
{
    if (pCallbackData == nullptr || pCallbackData->pMessage == nullptr)
    {
        return;
    }

    auto const severity =
        static_cast<vk::DebugUtilsMessageSeverityFlagBitsEXT>(a_severity);
    auto const type = static_cast<vk::DebugUtilsMessageTypeFlagBitsEXT>(a_type);
    auto const msg  = std::format("Vulkan {} log: {}", getMsgType(type),
                                  pCallbackData->pMessage);
    writeLog(m_lvl_matcher.getLevel(severity, pCallbackData), msg);
}

std::string
MsgPrinter::getMsgType(vk::DebugUtilsMessageTypeFlagBitsEXT const a_type)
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
MsgPrinter::writeLog(core::LogLevel const a_level, std::string const& a_message)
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
