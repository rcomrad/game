#include "kernel/framework/logger/basic/exception.hpp"
#include <vulkan/vulkan.hpp>

#include "fixtures/logic.hpp"
#include "gpu/buffers/base_buffer.hpp"
#include "gpu/command/base_command.hpp"
#include "gpu/command/one_time_command.hpp"

namespace kustest
{

class CommandTest : public LogicFixture
{
};

TEST_F(CommandTest, AllocatesCommandBufferAndRecordsEmptyCommand)
{
    auto command = getCommandPool().alocateBuffer();

    EXPECT_NO_THROW(
        command.begin(vk::CommandBufferUsageFlagBits::eOneTimeSubmit));
    EXPECT_NO_THROW(command.end());
}

TEST_F(CommandTest, BeginTwiceThrows)
{
    auto command = getCommandPool().alocateBuffer();
    EXPECT_THROW(command.end(), core::LoggerException);

    EXPECT_NO_THROW(
        command.begin(vk::CommandBufferUsageFlagBits::eOneTimeSubmit));

    EXPECT_THROW(command.begin(vk::CommandBufferUsageFlagBits::eOneTimeSubmit),
                 core::LoggerException);

    // The first begin succeeded, so the command buffer can still be ended.
    EXPECT_NO_THROW(command.end());
    EXPECT_THROW(command.end());
}

TEST_F(CommandTest, AllocatesDrawCommandBuffersWithIndexes)
{
    auto commands = getCommandPool().alocateDrawBuffers(3);

    ASSERT_EQ(commands.size(), 3u);
    for (int i = 0; i < 3; ++i)
    {
        EXPECT_EQ(commands[i].index, i);
        EXPECT_NO_THROW(commands[i].begin());
        EXPECT_NO_THROW(commands[i].end());
    }
}

TEST_F(CommandTest, SubmitsOneTimeCommandSynchronously)
{
    // OneTimeCommand begins recording in its constructor.
    auto command = getCommandPool().alocateOneTimeCommand();
    command.end(); // TOD: move end to submit?

    EXPECT_NO_THROW(getQueue().synchronousSubmit(command));
}

    // vk::UniqueImage createTransferImage(uint32_t a_width, uint32_t a_height)
    // {
    //     vk::ImageCreateInfo info;
    //     info.setImageType(vk::ImageType::e2D)
    //         .setFormat(vk::Format::eR8G8B8A8Unorm)
    //         .setExtent(vk::Extent3D(a_width, a_height, 1))
    //         .setMipLevels(1)
    //         .setArrayLayers(1)
    //         .setSamples(vk::SampleCountFlagBits::e1)
    //         .setTiling(vk::ImageTiling::eOptimal)
    //         .setUsage(vk::ImageUsageFlagBits::eTransferDst |
    //                   vk::ImageUsageFlagBits::eSampled)
    //         .setSharingMode(vk::SharingMode::eExclusive)
    //         .setInitialLayout(vk::ImageLayout::eUndefined);
    //     return getLogicDevice().createImageUnique(info);
    // }

TEST_F(CommandTest, RecordsImageLayoutBarriers)
{
    vk::ImageCreateInfo image_info;
    image_info.setImageType(vk::ImageType::e2D)
        .setFormat(vk::Format::eR8G8B8A8Unorm)
        .setExtent(vk::Extent3D(2, 2, 1))
        .setMipLevels(1)
        .setArrayLayers(1)
        .setSamples(vk::SampleCountFlagBits::e1)
        .setTiling(vk::ImageTiling::eOptimal)
        .setUsage(vk::ImageUsageFlagBits::eTransferDst |
                  vk::ImageUsageFlagBits::eSampled)
        .setSharingMode(vk::SharingMode::eExclusive)
        .setInitialLayout(vk::ImageLayout::eUndefined);

    auto image = getLogicDevice().createImageUnique(image_info);

    auto requirements = getLogicDevice().getImageMemoryRequirements(*image);
    gpu::buffer::BaseBuffer memory(getLogicDevice(), requirements.size,
                                   requirements.memoryTypeBits,
                                   vk::MemoryPropertyFlagBits::eDeviceLocal);
    memory.bind(*image);

    auto command = getCommandPool().alocateBuffer();
    command.begin(vk::CommandBufferUsageFlagBits::eOneTimeSubmit);
    command.pushBarrierFirstWrite(*image);
    command.pushBarrierReadPostWrite(*image);
    EXPECT_NO_THROW(command.end());

    image.reset();
}

} // namespace kustest
