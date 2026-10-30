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

    vk::UniqueDescriptorSetLayout createDescriptorSetLayout();
    vk::UniqueDescriptorPool createDescriptorPool();
    vk::UniquePipelineLayout createPipelineLayout(
        vk::DescriptorSetLayout a_descriptor_set_layout);

    // The descriptor set layout and pool must outlive the returned sprite:
    // the sprite's descriptor set is allocated from the pool, and the layout
    // must be the same one used to create the pipeline layout.
    gpu::sprite::Sprite createSprite(
        gpu::sprite::RawTexture& a_texture,
        vk::DescriptorSetLayout a_descriptor_set_layout,
        vk::DescriptorPool a_descriptor_pool);
};

} // namespace kustest
