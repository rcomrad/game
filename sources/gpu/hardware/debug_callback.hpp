#pragma once

#include "kernel/framework/command/include_me.hpp"
#include <vulkan/vulkan.hpp>

#include "msg_printer.hpp"

namespace gpu::hard
{

class DebugCallback : public core::CommandCallerManager
{
public:
    DebugCallback();

    void subscribe(vk::Instance a_instance);
    void subscribe(vk::ValidationFeaturesEXT& a_validation);

    void set_termination_level(core::LogLevel a_level);

private:
    using UniqueDebugUtilsMessengerExt =
        vk::UniqueHandle<vk::DebugUtilsMessengerEXT,
                         vk::detail::DispatchLoaderDynamic>;

    vk::detail::DynamicLoader m_loader;
    vk::detail::DispatchLoaderDynamic m_dispatch;
    UniqueDebugUtilsMessengerExt m_messenger;
    vk::DebugUtilsMessengerCreateInfoEXT m_messenger_create_info;

    MsgPrinter m_msg_printer;
    std::optional<core::LogLevel> m_termination_level;

    static VKAPI_ATTR vk::Bool32 VKAPI_CALL
    debugCallback(vk::DebugUtilsMessageSeverityFlagBitsEXT a_severity,
                  vk::DebugUtilsMessageTypeFlagsEXT a_type,
                  const vk::DebugUtilsMessengerCallbackDataEXT* a_callback_data,
                  void* a_user_data) noexcept;

    vk::DebugUtilsMessengerCreateInfoEXT generateCreateInfo() noexcept;

    void msgTermLevelCommand(core::Command& a_command);
};

} // namespace gpu::hard
