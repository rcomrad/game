#pragma once

#include <vulkan/vulkan.hpp>

//*************************

#include "kernel/utility/macroses/holy_trinity.hpp"
#include <GLFW/glfw3.h>

#include <memory>
#include <vector>

#include "gpu/utils/vk_converter.hpp"

#include "debug_callback.hpp"

namespace gpu::hard
{

class InstanceParams;

class Instance : public vk::Instance
{
public:
    Instance(InstanceParams&& a_params);
    ~Instance();
    HOLY_TRINITY_ONLY_MOVE(Instance);

    std::vector<vk::PhysicalDevice> getPhysicalDevices() const;

    VK_CONVERTER(vk::Instance);

private:
    std::unique_ptr<DebugCallback> m_debug_callback;

    static vk::ApplicationInfo getAppInfo();
    static std::vector<const char*> getLayers();
    static std::vector<const char*> getExtensions(bool a_mount_glfw);
    static std::vector<vk::ValidationFeatureEnableEXT> getFeatures();
};

} // namespace gpu::hard
