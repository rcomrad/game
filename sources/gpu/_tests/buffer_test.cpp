#include "kernel/framework/logger/basic/exception.hpp"
#include <vulkan/vulkan.hpp>

#include <array>
#include <string>
#include <vector>

#include "fixtures/logic.hpp"
#include "gpu/buffers/base_buffer.hpp"
#include "gpu/buffers/mapped_buffer.hpp"
#include "gpu/buffers/staging_buffer.hpp"

namespace kustest
{

class BufferTest : public LogicFixture
{
protected:
    vk::UniqueImage createTransferImage(uint32_t a_width, uint32_t a_height)
    {
        vk::ImageCreateInfo info;
        info.setImageType(vk::ImageType::e2D)
            .setFormat(vk::Format::eR8G8B8A8Unorm)
            .setExtent(vk::Extent3D(a_width, a_height, 1))
            .setMipLevels(1)
            .setArrayLayers(1)
            .setSamples(vk::SampleCountFlagBits::e1)
            .setTiling(vk::ImageTiling::eOptimal)
            .setUsage(vk::ImageUsageFlagBits::eTransferDst |
                      vk::ImageUsageFlagBits::eSampled)
            .setSharingMode(vk::SharingMode::eExclusive)
            .setInitialLayout(vk::ImageLayout::eUndefined);
        return getLogicDevice().createImageUnique(info);
    }
};

TEST_F(BufferTest, MappedBufferAcceptsDataWithinCapacity)
{
    vk::BufferCreateInfo info;
    info.setSize(256).setUsage(vk::BufferUsageFlagBits::eTransferSrc);
    auto buffer       = getLogicDevice().createBufferUnique(info);
    auto requirements = getLogicDevice().getBufferMemoryRequirements(*buffer);

    gpu::buffer::MappedBuffer memory(
        getLogicDevice(), requirements.size, requirements.memoryTypeBits,
        vk::MemoryPropertyFlagBits::eHostVisible |
            vk::MemoryPropertyFlagBits::eHostCoherent);
    memory.bind(*buffer);

    const std::array<char, 16> data{};
    EXPECT_NO_THROW(memory.push(data.data(), data.size()));
    EXPECT_NO_THROW(memory.clear());
    EXPECT_NO_THROW(memory.push(data.data(), data.size()));

    buffer.reset();
}

TEST_F(BufferTest, StagingBufferUploadsPixelsIntoImage)
{
    const int size_x   = 3;
    const int size_y   = 4;
    const int size_all = size_x * size_y * 4;

    auto image     = createTransferImage(size_x, size_y);
    auto image_req = getLogicDevice().getImageMemoryRequirements(*image);

    gpu::buffer::BaseBuffer image_memory(
        getLogicDevice(), image_req.size, image_req.memoryTypeBits,
        vk::MemoryPropertyFlagBits::eDeviceLocal);
    image_memory.bind(*image);

    std::array<char, size_all> pixels;
    pixels.fill(static_cast<char>(0x7F));

    gpu::buffer::StagingBuffer staging(getLogicDevice(), size_all * 8);

    EXPECT_NO_THROW(staging.transfer_image(getQueue(), getCommandPool(), *image,
                                           pixels.data(), {size_x, size_y}));

    image.reset();
}

} // namespace kustest
