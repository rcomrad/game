#include "device.hpp"

#include "kernel/framework/logger/basic/include_me.hpp"

#include "gpu/hardware/device.hpp"

gpu::logic::Device::Device(hard::Device& a_device,
                           type::FamilyIndex a_family_index,
                           bool const a_mount_surface)
    : vk::Device(create(a_device, a_family_index, priority, a_mount_surface)),
      m_physical_device(a_device)
{
}

gpu::logic::Device::~Device()
{
    // this->destroy();
    // m_physical_device.destroyDevice(*static_cast<vk::Device*>(this));
}

gpu::type::MemoryTypeIndex
gpu::logic::Device::getMemoryTypeIndex(
    type::MemoryTypeBits a_type_filter,
    vk::MemoryPropertyFlags a_properties) const
{
    return m_physical_device.getMemoryTypeIndex(a_type_filter, a_properties);
}

gpu::logic::Device::FeatureChain
gpu::logic::Device::getNext(hard::Device& a_device)
{
    FeatureChain supported;
    a_device.getFeatures2(&supported.get<vk::PhysicalDeviceFeatures2>());

    FeatureChain result;

    auto const& base = supported.get<vk::PhysicalDeviceFeatures2>().features;
    result.get<vk::PhysicalDeviceFeatures2>()
        .features.setFragmentStoresAndAtomics(base.fragmentStoresAndAtomics)
        .setVertexPipelineStoresAndAtomics(base.vertexPipelineStoresAndAtomics)
        .setShaderInt16(base.shaderInt16)
        .setShaderInt64(base.shaderInt64);

    auto const& timeline =
        supported.get<vk::PhysicalDeviceTimelineSemaphoreFeatures>();
    result.get<vk::PhysicalDeviceTimelineSemaphoreFeatures>()
        .setTimelineSemaphore(timeline.timelineSemaphore);

    auto const& memory_model =
        supported.get<vk::PhysicalDeviceVulkanMemoryModelFeatures>();
    result.get<vk::PhysicalDeviceVulkanMemoryModelFeatures>()
        .setVulkanMemoryModel(memory_model.vulkanMemoryModel)
        .setVulkanMemoryModelDeviceScope(
            memory_model.vulkanMemoryModelDeviceScope);

    auto const& bda =
        supported.get<vk::PhysicalDeviceBufferDeviceAddressFeatures>();
    result.get<vk::PhysicalDeviceBufferDeviceAddressFeatures>()
        .setBufferDeviceAddress(bda.bufferDeviceAddress);

    auto const& scalar =
        supported.get<vk::PhysicalDeviceScalarBlockLayoutFeatures>();
    result.get<vk::PhysicalDeviceScalarBlockLayoutFeatures>()
        .setScalarBlockLayout(scalar.scalarBlockLayout);

    auto const& storage8 =
        supported.get<vk::PhysicalDevice8BitStorageFeatures>();
    result.get<vk::PhysicalDevice8BitStorageFeatures>()
        .setStorageBuffer8BitAccess(storage8.storageBuffer8BitAccess);

    auto const& storage16 =
        supported.get<vk::PhysicalDevice16BitStorageFeatures>();
    result.get<vk::PhysicalDevice16BitStorageFeatures>()
        .setStorageBuffer16BitAccess(storage16.storageBuffer16BitAccess);

    auto const& shader_float16_int8 =
        supported.get<vk::PhysicalDeviceShaderFloat16Int8Features>();
    result.get<vk::PhysicalDeviceShaderFloat16Int8Features>().setShaderInt8(
        shader_float16_int8.shaderInt8);

    return result;
}

vk::Device
gpu::logic::Device::create(hard::Device& a_device,
                           type::FamilyIndex a_family_index,
                           float& a_priority,
                           bool const a_mount_surface)
{
    SCOPED_TRACE_INIT("logical device");

    a_priority = 1.0;

    std::vector<char const*> extensions;
    if (a_mount_surface)
    {
        extensions.emplace_back(VK_KHR_SWAPCHAIN_EXTENSION_NAME);
    }

    std::vector<vk::DeviceQueueCreateInfo> queue_info;
    queue_info.emplace_back()
        .setQueueFamilyIndex(a_family_index)
        .setPQueuePriorities(&a_priority)
        .setQueueCount(1);

    auto features = getNext(a_device);

    vk::DeviceCreateInfo device_info;
    device_info.setQueueCreateInfos(queue_info)
        .setPEnabledExtensionNames(extensions)
        .setPEnabledFeatures(nullptr)
        .setPNext(&features.get<vk::PhysicalDeviceFeatures2>());

    return a_device.createDevice(device_info);
}
