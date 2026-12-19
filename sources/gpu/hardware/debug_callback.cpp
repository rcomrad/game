#include "debug_callback.hpp"

#include "kernel/framework/command/registrate_command.hpp"
#include "kernel/framework/core/kernel.hpp"
#include <vulkan/vulkan.hpp>

gpu::hard::DebugCallback::DebugCallback()
{
    m_messenger_create_info = generateCreateInfo();
}

void
gpu::hard::DebugCallback::subscribe(vk::Instance a_instance)
{
    SCOPED_TRACE_FUNC("Subscribe Instance to debug message callback");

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
        m_messenger_create_info, nullptr, m_dispatch);

    set_termination_level(core::LogLevel::WARN);
    REGISTRATE_COMMAND(msgTermLevelCommand, "vulkan termlvl",
                       "Manage Vulkan termination message-level.",
                       "trace | info | warn | error | max");
}

void
gpu::hard::DebugCallback::subscribe(vk::ValidationFeaturesEXT& a_validation)
{
    SCOPED_TRACE_FUNC("Subscribe ValidationFeatures to debug message callback");

    // Chain the messenger into the instance create info as well: messages
    // emitted during vkCreateInstance() are then routed through the same
    // callback (and the same message level rules) as later messages instead
    // of being printed by the validation layer with its default formatting.
    a_validation.setPNext(&m_messenger_create_info);
}

vk::DebugUtilsMessengerCreateInfoEXT
gpu::hard::DebugCallback::generateCreateInfo() noexcept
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

void
gpu::hard::DebugCallback::set_termination_level(core::LogLevel a_level)
{
    m_termination_level = a_level;
}

VKAPI_ATTR vk::Bool32 VKAPI_CALL
gpu::hard::DebugCallback::debugCallback(
    vk::DebugUtilsMessageSeverityFlagBitsEXT a_severity,
    vk::DebugUtilsMessageTypeFlagsEXT a_type,
    const vk::DebugUtilsMessengerCallbackDataEXT* a_callback_data,
    void* a_user_data) noexcept
{
    auto* callback = static_cast<DebugCallback*>(a_user_data);
    if (callback != nullptr)
    {
        auto const level =
            callback->m_msg_printer.print(a_severity, a_type, a_callback_data);
        auto const& term_lvl = callback->m_termination_level;
        if (term_lvl.has_value() && *term_lvl <= level)
        {
            std::terminate();
        }
    }
    else
    {
        LOG_ERROR("No debug callback!");
        std::terminate();
    }

    return VK_FALSE; // The calling function should not be aborted
}

void
gpu::hard::DebugCallback::msgTermLevelCommand(core::Command& a_command)
{
    a_command.argCount(1).noVars();
    std::string const& level_str = a_command.arguments[0];
    set_termination_level(core::strToLogLevel(level_str));
}
