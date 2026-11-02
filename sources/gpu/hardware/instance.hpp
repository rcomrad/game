#pragma once

#include <vulkan/vulkan.hpp>

//*************************

#include "kernel/utility/macroses/holy_trinity.hpp"
#include <GLFW/glfw3.h>

#include <memory>
#include <vector>

#include "gpu/utils/vk_converter.hpp"

#include "debug_callback.hpp"
#include "level_matcher.hpp"

namespace gpu::hard
{

class Instance : public vk::Instance
{
public:
    explicit Instance(LevelMatcher::RuleSet const& a_rules = {});
    ~Instance();
    HOLY_TRINITY_ONLY_MOVE(Instance);

    std::vector<vk::PhysicalDevice> getPhysicalDevices() const;

    VK_CONVERTER(vk::Instance);

private:
    std::unique_ptr<DebugCallback> m_debug_callback;

    static vk::Instance create(
        std::unique_ptr<DebugCallback> const& a_callback);

    static vk::ApplicationInfo getAppInfo();
    static std::vector<const char*> getLayers();
    static std::vector<const char*> getExtensions();
    static std::vector<vk::ValidationFeatureEnableEXT> getFeatures();
};

} // namespace gpu::hard
