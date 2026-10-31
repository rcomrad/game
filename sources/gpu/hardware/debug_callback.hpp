#pragma once

#include "kernel/framework/logger/basic/include_me.hpp"
#include "kernel/utility/synchronization/rw_lock.hpp"
#include <vulkan/vulkan.hpp>

#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace gpu::hard
{

class DebugCallback
{
public:
    struct MessageLevelRule
    {
        std::string message_id_name;
        core::LogLevel level;
    };

    // The constructor installs the built-in rules. Extra rules are applied
    // on top of them and can be added or removed later.
    explicit DebugCallback(
        std::vector<MessageLevelRule> a_message_levels = {});
    DebugCallback(const DebugCallback&)            = delete;
    DebugCallback& operator=(const DebugCallback&) = delete;

    // Changes the log level of warnings with the given
    // VkDebugUtilsMessengerCallbackDataEXT::pMessageIdName (VUID or
    // validation-layer message name). Rules are matched against the id name
    // only, never against the numeric message id or the message text.
    void setMessageLevel(std::string a_message_id_name,
                         core::LogLevel a_level);
    void removeMessageLevel(std::string_view a_message_id_name);

    // Removes every rule, including the built-in ones.
    void clearMessageLevels();

    void subscribe(vk::Instance a_instance);

    vk::DebugUtilsMessengerCreateInfoEXT generateCreateInfo() noexcept;

private:
    using MessageLevelMap = std::unordered_map<std::string, core::LogLevel>;
    using UniqueDebugUtilsMessengerExt =
        vk::UniqueHandle<vk::DebugUtilsMessengerEXT,
                         vk::detail::DispatchLoaderDynamic>;

    static VKAPI_ATTR VkBool32 VKAPI_CALL debugCallback(
        VkDebugUtilsMessageSeverityFlagBitsEXT a_severity,
        VkDebugUtilsMessageTypeFlagsEXT a_type,
        const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData,
        void* pUserData);

    void addDefaultMessageLevels();
    void processMessage(
        vk::DebugUtilsMessageSeverityFlagBitsEXT a_severity,
        vk::DebugUtilsMessageTypeFlagBitsEXT a_type,
        const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData) const;
    core::LogLevel getMessageLevel(
        vk::DebugUtilsMessageSeverityFlagBitsEXT a_severity,
        const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData) const;
    core::LogLevel severityToLogLevel(
        vk::DebugUtilsMessageSeverityFlagBitsEXT a_severity) const;
    std::string getMsgType(
        vk::DebugUtilsMessageTypeFlagBitsEXT a_type) const;
    void writeLog(core::LogLevel a_level, const std::string& a_message) const;

    mutable RWLock<> m_message_levels_lock;
    MessageLevelMap m_message_levels;

    vk::detail::DynamicLoader m_loader;
    vk::detail::DispatchLoaderDynamic m_dispatch;
    UniqueDebugUtilsMessengerExt m_messenger;
};

} // namespace gpu::hard
