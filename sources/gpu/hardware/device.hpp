#pragma once

#include "kernel/framework/command/command_caller.hpp"
#include "kernel/framework/command/include_me.hpp"
#include "kernel/utility/macroses/holy_trinity.hpp"
#include <vulkan/vulkan.hpp>

#include "gpu/utils/typedef.hpp"
#include "gpu/utils/vk_converter.hpp"

namespace gpu::hard
{

// TODO: do we need deleter?
class Device : public vk::PhysicalDevice, public core::CommandCallerManager
{
public:
    Device(vk::PhysicalDevice& a_myself);
    HOLY_TRINITY_ONLY_MOVE(Device);

    void registrateCommand();

    VK_CONVERTER(vk::PhysicalDevice);

    std::string getName() const;

    type::MemoryTypeIndex getMemoryTypeIndex(
        type::MemoryTypeBits a_type_filter,
        vk::MemoryPropertyFlags a_properties);

private:
    void printFamilyProperty(core::Command& a_command);
};

} // namespace gpu::hard
