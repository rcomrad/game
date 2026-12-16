#include "instance.hpp"

#include <gpu/window/glfw.hpp>

#include <utility>

#include "instance_params.hpp"

gpu::hard::Instance::Instance(InstanceParams&& a_params)
    : m_debug_callback(std::move(a_params.debug_callback))
{
    SCOPED_TRACE_INIT("vulkan instance");

    auto app_info   = getAppInfo();
    auto layers     = getLayers();
    auto extensions = getExtensions(a_params.mount_glfw);
    auto features   = getFeatures();

    vk::ValidationFeaturesEXT validation;
    validation.setEnabledValidationFeatures(features);

    m_debug_callback->subscribe(validation);

    vk::Bool32 disabled                       = VK_FALSE;
    std::vector<vk::LayerSettingEXT> settings = {
        {"VK_LAYER_KHRONOS_validation", "gpuav_validate_ray_query",
         vk::LayerSettingTypeEXT::eBool32, 1, &disabled},

        {"VK_LAYER_KHRONOS_validation", "gpuav_validate_ray_hit_object",
         vk::LayerSettingTypeEXT::eBool32, 1, &disabled},

        {"VK_LAYER_KHRONOS_validation", "gpuav_mesh_shading",
         vk::LayerSettingTypeEXT::eBool32, 1, &disabled}
    };

    vk::LayerSettingsCreateInfoEXT layer_settings;
    layer_settings.setSettings(settings);
    layer_settings.setPNext(&validation);

    vk::InstanceCreateInfo info;
    info.setPApplicationInfo(&app_info)
        .setPEnabledLayerNames(layers)
        .setPEnabledExtensionNames(extensions)
        .setPNext(&layer_settings);

    auto instance = vk::createInstanceUnique(info);

    m_debug_callback->subscribe(instance.get());

    *static_cast<vk::Instance*>(this) = instance.release();
}

gpu::hard::Instance::~Instance()
{
    // TODO:
    // vk::destroyInstance(toBase());
    // vkDestroyInstance(toBase());
}

std::vector<vk::PhysicalDevice>
gpu::hard::Instance::getPhysicalDevices() const
{
    return this->enumeratePhysicalDevices();
}

vk::ApplicationInfo
gpu::hard::Instance::getAppInfo()
{
    vk::ApplicationInfo info;
    info.setApiVersion(VK_API_VERSION_1_4)
        .setPApplicationName("Lampa")
        .setApplicationVersion(VK_MAKE_API_VERSION(0, 1, 0, 0))
        .setPEngineName("KusEngine")
        .setEngineVersion(VK_MAKE_API_VERSION(0, 1, 0, 0));
    return info;
}

std::vector<const char*>
gpu::hard::Instance::getLayers()
{
    return {"VK_LAYER_KHRONOS_validation"};
}

std::vector<const char*>
gpu::hard::Instance::getExtensions(bool a_mount_glfw)
{
    std::vector<const char*> result;

    if (a_mount_glfw)
    {
        window::GLFW::init();
        result = window::GLFW::getExtensions();
    }

    result.emplace_back(VK_EXT_DEBUG_UTILS_EXTENSION_NAME);
    result.emplace_back(VK_EXT_LAYER_SETTINGS_EXTENSION_NAME);
    return result;
}

std::vector<vk::ValidationFeatureEnableEXT>
gpu::hard::Instance::getFeatures()
{
    std::vector<vk::ValidationFeatureEnableEXT> features = {
        vk::ValidationFeatureEnableEXT::eGpuAssisted,
        vk::ValidationFeatureEnableEXT::eBestPractices,
        vk::ValidationFeatureEnableEXT::eSynchronizationValidation};
    return features;
}
