#include "sprite_fixture.hpp"

#include "gpu/_tests/sprite/mock/pixel_array_mock.hpp"
#include "gpu/sprite/texture_info.hpp"

namespace kustest
{

gpu::sprite::RawTexture
SpriteFixture::createRawTexture(uint32_t a_width, uint32_t a_height)
{
    gpu::sprite::RawTexture texture(getLogicDevice(),
                                    PixelArrayMock(a_width, a_height));
    EXPECT_EQ(texture.getSize(), gpu::type::CoordinateSize(a_width, a_height));
    EXPECT_TRUE(static_cast<bool>(*texture.obtainImage()));
    EXPECT_GT(texture.getMemReq(getLogicDevice()).size, 0u);
    return texture;
}

gpu::buffer::BaseBuffer
SpriteFixture::createBaseBuffer(gpu::sprite::RawTexture& a_texture)
{
    auto requirements = a_texture.getMemReq(getLogicDevice());
    // constexpr vk::DeviceSize min_block_size = 1024 * 1024;
    // const auto block_size = std::max(requirements.size, min_block_size);
    return gpu::buffer::BaseBuffer(getLogicDevice(), requirements.size,
                                   requirements.memoryTypeBits,
                                   vk::MemoryPropertyFlagBits::eDeviceLocal);
}

gpu::buffer::StagingBuffer
SpriteFixture::createStagingBuffer(vk::DeviceSize a_size)
{
    return gpu::buffer::StagingBuffer(getLogicDevice(), a_size);
}

vk::UniquePipelineLayout
SpriteFixture::createPipelineLayout()
{
    auto temp = createDescriptorSetLayout();
    std::vector<vk::DescriptorSetLayout> layouts{*temp};

    vk::PipelineLayoutCreateInfo info;
    info.setSetLayouts(layouts);
    return getLogicDevice().createPipelineLayoutUnique(info);
}

gpu::sprite::Sprite
SpriteFixture::createSprite(gpu::sprite::RawTexture& a_texture)
{
    m_sprite_descriptor_layout = createDescriptorSetLayout();
    m_sprite_descriptor_pool   = createDescriptorPool();

    gpu::sprite::TextureInfo info;
    info.dimensions = gpu::type::Dimensions(1, 1);
    return gpu::sprite::Sprite(getLogicDevice(), *m_sprite_descriptor_layout,
                               *m_sprite_descriptor_pool, a_texture, info);
}

vk::UniqueDescriptorSetLayout
SpriteFixture::createDescriptorSetLayout()
{
    std::vector<vk::DescriptorSetLayoutBinding> bindings;
    bindings.emplace_back()
        .setBinding(0)
        .setDescriptorType(vk::DescriptorType::eCombinedImageSampler)
        .setDescriptorCount(1)
        .setStageFlags(vk::ShaderStageFlagBits::eFragment);

    vk::DescriptorSetLayoutCreateInfo info;
    info.setBindings(bindings);
    return getLogicDevice().createDescriptorSetLayoutUnique(info);
}

vk::UniqueDescriptorPool
SpriteFixture::createDescriptorPool()
{
    std::vector<vk::DescriptorPoolSize> sizes;
    sizes.emplace_back()
        .setType(vk::DescriptorType::eCombinedImageSampler)
        .setDescriptorCount(1);

    vk::DescriptorPoolCreateInfo info;
    info.setMaxSets(1)
        .setPoolSizeCount(static_cast<uint32_t>(sizes.size()))
        .setPPoolSizes(sizes.data());
    return getLogicDevice().createDescriptorPoolUnique(info);
}

vk::UniquePipelineLayout
SpriteFixture::createPipelineLayout(
    vk::DescriptorSetLayout a_descriptor_set_layout)
{
    std::vector<vk::DescriptorSetLayout> layouts{a_descriptor_set_layout};

    vk::PipelineLayoutCreateInfo info;
    info.setSetLayouts(layouts);
    return getLogicDevice().createPipelineLayoutUnique(info);
}

} // namespace kustest
