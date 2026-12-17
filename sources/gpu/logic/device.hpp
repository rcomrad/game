#pragma once

#include "kernel/utility/macroses/holy_trinity.hpp"
#include <vulkan/vulkan.hpp>

#include "gpu/utils/typedef.hpp"

namespace gpu::hard
{
class Device;
}

namespace gpu::logic
{

class Device : public vk::Device
{
public:
    Device(hard::Device& a_device,
           type::FamilyIndex a_family_index,
           bool const a_mount_surface);
    ~Device();
    HOLY_TRINITY_ONLY_MOVE(Device);

    type::MemoryTypeIndex getMemoryTypeIndex(
        type::MemoryTypeBits a_type_filter,
        vk::MemoryPropertyFlags a_properties) const;

private:
    float priority;
    hard::Device& m_physical_device;

    using FeatureChain =
        vk::StructureChain<vk::PhysicalDeviceFeatures2,
                           vk::PhysicalDeviceTimelineSemaphoreFeatures,
                           vk::PhysicalDeviceVulkanMemoryModelFeatures,
                           vk::PhysicalDeviceBufferDeviceAddressFeatures,
                           vk::PhysicalDeviceScalarBlockLayoutFeatures,
                           vk::PhysicalDevice8BitStorageFeatures,
                           vk::PhysicalDevice16BitStorageFeatures,
                           vk::PhysicalDeviceShaderFloat16Int8Features>;
    static FeatureChain getNext(hard::Device& a_device);

    static vk::Device create(hard::Device& a_device,
                             type::FamilyIndex a_family_index,
                             float& a_priority,
                             bool const a_mount_surface);
};

} // namespace gpu::logic
