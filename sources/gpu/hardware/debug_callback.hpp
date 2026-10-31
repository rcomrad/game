#pragma once

#include "kernel/framework/logger/basic/include_me.hpp"
#include <vulkan/vulkan.hpp>

#include <cstdint>
#include <string>
#include <string_view>

namespace gpu::hard
{

class DebugCallback
{
public:
    // Lowers/raises the log level of Vulkan messages that contain
    // `a_pattern` either in their text or in their message id name (for
    // example a VUID or "VALIDATION-SETTINGS"). The validation check itself
    // stays enabled, only the presentation in the log changes. Rules added
    // here take precedence over the built-in project rules.
    static void setMessageLevel(std::string a_pattern, core::LogLevel a_level);

    // Same as above, but matches VkDebugUtilsMessengerCallbackDataEXT::
    // messageIdNumber exactly.
    static void setMessageLevelById(uint32_t a_message_id,
                                    core::LogLevel a_level);

    // Removes a pattern rule added by setMessageLevel().
    static void removeMessageLevel(std::string_view a_pattern);

    // Removes all rules added by the functions above. Built-in project rules
    // stay active.
    static void clearMessageLevels();

    void subscribe(vk::Instance a_instance);

    static std::string getMsgType(vk::DebugUtilsMessageTypeFlagBitsEXT a_type);

    // Exposed so VkInstanceCreateInfo can chain it and route messages emitted
    // during instance creation through the same callback (and therefore
    // through the same message level rules).
    static vk::DebugUtilsMessengerCreateInfoEXT generateCreateInfo() noexcept;

private:
    using UniqueDebugUtilsMessengerExt =
        vk::UniqueHandle<vk::DebugUtilsMessengerEXT,
                         vk::detail::DispatchLoaderDynamic>;
    UniqueDebugUtilsMessengerExt m_messenger;

    vk::detail::DispatchLoaderDynamic m_dispatch;
};

} // namespace gpu::hard
