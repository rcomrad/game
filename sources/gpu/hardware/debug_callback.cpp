#include "debug_callback.hpp"

#include "kernel/framework/core/kernel.hpp"

#include <vulkan/vulkan.hpp>

namespace gpu::hard
{

DebugCallback::DebugCallback()
{
    m_messenger_create_info = generateCreateInfo();

    if (core::Kernel::isCreated())
    {
        registrateBaseCommand(
            "vulkan msglvl clear",
            "Clear every Vulkan message-level rule.");
        registrateBaseCommand(
            "vulkan msglvl default",
            "Restore the default Vulkan message-level rules.");
    }
}

void
DebugCallback::subscribe(vk::Instance a_instance)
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
}

void
DebugCallback::subscribe(vk::ValidationFeaturesEXT& a_validation)
{
    SCOPED_TRACE_FUNC("Subscribe ValidationFeatures to debug message callback");

    // Chain the messenger into the instance create info as well: messages
    // emitted during vkCreateInstance() are then routed through the same
    // callback (and the same message level rules) as later messages instead
    // of being printed by the validation layer with its default formatting.
    a_validation.setPNext(&m_messenger_create_info);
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
        callback->m_msg_printer.print(a_severity, a_type, pCallbackData);
    }

    return VK_FALSE; // The calling function should not be aborted
}

void
DebugCallback::clearMsgLevelsCommand(core::Command& a_command)
{
    if (!a_command.noArgs().noVars())
    {
        return;
    }

    m_msg_printer.clearMessageLevels();
    LOG_CMD("All Vulkan message-level rules cleared");
}

void
DebugCallback::defaultMsgLevelsCommand(core::Command& a_command)
{
    if (!a_command.noArgs().noVars())
    {
        return;
    }

    m_msg_printer.resetMessageLevels();
    LOG_CMD("Default Vulkan message-level rules restored");
}

} // namespace gpu::hard
