#include "logic.hpp"

namespace kustest
{

LogicFixture::LogicFixture()
    : m_queue(getLogicDevice(), getGraphicFamilyIndex(), 0),
      m_command_pool(getLogicDevice(), getGraphicFamilyIndex())
{
}

gpu::logic::Queue&
LogicFixture::getQueue()
{
    return m_queue;
}

gpu::command::CommandPool&
LogicFixture::getCommandPool()
{
    return m_command_pool;
}

vk::UniqueImage
LogicFixture::createTransferImage(uint32_t a_width, uint32_t a_height)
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

} // namespace kustest
