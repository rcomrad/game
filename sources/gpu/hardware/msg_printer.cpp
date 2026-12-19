#include "msg_printer.hpp"

#include <vulkan/vulkan.hpp>

#include <format>

namespace gpu::hard
{

core::LogLevel
MsgPrinter::print(
    vk::DebugUtilsMessageSeverityFlagBitsEXT const a_severity,
    vk::DebugUtilsMessageTypeFlagsEXT const a_type,
    vk::DebugUtilsMessengerCallbackDataEXT const* a_callback_data) const
{
    auto const msg   = std::format("Vulkan {} log: {}", getMsgType(a_type),
                                   a_callback_data->pMessage);
    auto const level = m_lvl_matcher.getLevel(a_severity, a_callback_data);
    writeLog(level, msg);
    return level;
}

std::string
MsgPrinter::getMsgType(vk::DebugUtilsMessageTypeFlagsEXT const a_type)
{
    using std::string_literals::operator""s;

    switch (static_cast<vk::DebugUtilsMessageTypeFlagBitsEXT>(
        static_cast<VkFlags>(a_type)))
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
        case core::LogLevel::NONE:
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
