#include <vulkan/vulkan.hpp>

#include "fixtures/logic.hpp"

namespace kustest
{

class HardwareTest : public LogicFixture
{
};

TEST_F(HardwareTest, InstanceEnumeratesPhysicalDevices)
{
    auto devices = getInstance().getPhysicalDevices();
    EXPECT_FALSE(devices.empty());
}

TEST_F(HardwareTest, PhysicalDeviceHasName)
{
    EXPECT_FALSE(getHardDevice().getName().empty());
}

TEST_F(HardwareTest, PhysicalDeviceReportsQueueFamilies)
{
    auto families = getHardDevice().getQueueFamilyProperties();
    EXPECT_FALSE(families.empty());
    EXPECT_LT(getGraphicFamilyIndex().value, families.size());
}

TEST_F(HardwareTest, FindsDeviceLocalMemoryForBuffer)
{
    vk::BufferCreateInfo info;
    info.setSize(1024).setUsage(vk::BufferUsageFlagBits::eTransferSrc);
    auto buffer = getLogicDevice().createBufferUnique(info);

    auto requirements = getLogicDevice().getBufferMemoryRequirements(*buffer);
    auto index        = getHardDevice().getMemoryTypeIndex(
        requirements.memoryTypeBits, vk::MemoryPropertyFlagBits::eDeviceLocal);

    auto properties = getHardDevice().getMemoryProperties();
    EXPECT_LT(index.value, properties.memoryTypeCount);
    EXPECT_TRUE(
        static_cast<bool>(properties.memoryTypes[index.value].propertyFlags &
                          vk::MemoryPropertyFlagBits::eDeviceLocal));
}

TEST_F(HardwareTest, LogicDeviceDelegatesMemoryTypeSelection)
{
    vk::BufferCreateInfo info;
    info.setSize(256).setUsage(vk::BufferUsageFlagBits::eTransferSrc);
    auto buffer = getLogicDevice().createBufferUnique(info);

    auto requirements = getLogicDevice().getBufferMemoryRequirements(*buffer);
    auto index        = getLogicDevice().getMemoryTypeIndex(
        requirements.memoryTypeBits, vk::MemoryPropertyFlagBits::eHostVisible);

    auto properties = getHardDevice().getMemoryProperties();
    EXPECT_LT(index.value, properties.memoryTypeCount);
    EXPECT_TRUE(
        static_cast<bool>(properties.memoryTypes[index.value].propertyFlags &
                          vk::MemoryPropertyFlagBits::eHostVisible));
}

} // namespace kustest
