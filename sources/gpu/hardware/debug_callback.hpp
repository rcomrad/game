#pragma once

#include "kernel/framework/logger/basic/include_me.hpp"
#include "kernel/utility/synchronization/rw_lock.hpp"
#include <vulkan/vulkan.hpp>

#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

#include "msg_printer.hpp"

namespace gpu::hard
{

class DebugCallback
{
public:
    DebugCallback();

    void subscribe(vk::Instance a_instance);
    void subscribe(vk::ValidationFeaturesEXT a_validation);

private:
    using UniqueDebugUtilsMessengerExt =
        vk::UniqueHandle<vk::DebugUtilsMessengerEXT,
                         vk::detail::DispatchLoaderDynamic>;

    vk::detail::DynamicLoader m_loader;
    vk::detail::DispatchLoaderDynamic m_dispatch;
    UniqueDebugUtilsMessengerExt m_messenger;
    vk::DebugUtilsMessengerCreateInfoEXT m_messenger_create_info;

    MsgPrinter m_msg_printer;

    static VKAPI_ATTR VkBool32 VKAPI_CALL
    debugCallback(VkDebugUtilsMessageSeverityFlagBitsEXT a_severity,
                  VkDebugUtilsMessageTypeFlagsEXT a_type,
                  const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData,
                  void* pUserData);

    vk::DebugUtilsMessengerCreateInfoEXT generateCreateInfo() noexcept;
};

} // namespace gpu::hard
