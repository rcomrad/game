#include <vulkan/vulkan.hpp>

#include "fixtures/logic.hpp"

namespace kustest
{

TEST_F(LogicFixture, LogicDeviceDelegatesMemoryTypeSelection)
{
    vk::BufferCreateInfo info;
    info.setSize(256).setUsage(vk::BufferUsageFlagBits::eTransferSrc);
    auto buffer = getLogicDevice().createBufferUnique(info);

    auto requirements = getLogicDevice().getBufferMemoryRequirements(*buffer);

    for (auto prop : {vk::MemoryPropertyFlagBits::eDeviceLocal,
                      vk::MemoryPropertyFlagBits::eHostVisible})
    {
        auto index = getLogicDevice().getMemoryTypeIndex(
            requirements.memoryTypeBits, prop);

        auto properties = getHardDevice().getMemoryProperties();
        EXPECT_LT(index.value, properties.memoryTypeCount);
        EXPECT_TRUE(static_cast<bool>(
            properties.memoryTypes[index.value].propertyFlags & prop));
    }
}

} // namespace kustest
