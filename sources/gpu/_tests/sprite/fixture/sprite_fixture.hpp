#pragma once

#include "gpu/_tests/fixtures/logic.hpp"
#include "gpu/buffers/base_buffer.hpp"
#include "gpu/buffers/staging_buffer.hpp"
#include "gpu/sprite/raw_texture.hpp"
#include "gpu/sprite/sprite.hpp"

namespace kustest
{

class SpriteFixture : public LogicFixture
{
protected:
    gpu::sprite::RawTexture createRawTexture(uint32_t a_width,
                                             uint32_t a_height);
    gpu::buffer::BaseBuffer createBaseBuffer(
        gpu::sprite::RawTexture& a_texture);
    gpu::buffer::StagingBuffer createStagingBuffer(vk::DeviceSize a_size);
    vk::UniquePipelineLayout createPipelineLayout();

    gpu::sprite::Sprite createSprite(gpu::sprite::RawTexture& a_texture);

private:
    vk::UniqueDescriptorSetLayout m_sprite_descriptor_layout;
    vk::UniqueDescriptorPool m_sprite_descriptor_pool;

    vk::UniqueDescriptorSetLayout createDescriptorSetLayout();
    vk::UniqueDescriptorPool createDescriptorPool();
    vk::UniquePipelineLayout createPipelineLayout(
        vk::DescriptorSetLayout a_descriptor_set_layout);
};

} // namespace kustest
