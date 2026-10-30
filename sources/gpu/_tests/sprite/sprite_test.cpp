#include "fixture/sprite_fixture.hpp"
#include "gpu/_tests/sprite/mock/texture_info_mock.hpp"
#include "gpu/sprite/sprite_push_data.hpp"

namespace kustest
{

TEST_F(SpriteFixture, SpriteBuildsViewAndPushData)
{
    const int size_x = 6;
    const int size_y = 4;
    auto texture     = createRawTexture(size_x, size_y);

    auto image_memory = createBaseBuffer(texture);
    auto staging      = createStagingBuffer(size_x * size_y * 4 + 10);
    EXPECT_NO_THROW(texture.writeToBuffer(getQueue(), getCommandPool(),
                                          image_memory, staging));

    // Descriptor set layout and pool must stay alive for as long as the
    // sprite: its descriptor set is allocated from the pool and bound when
    // the sprite is drawn.
    auto descriptor_layout = createDescriptorSetLayout();
    auto descriptor_pool   = createDescriptorPool();

    auto sprite = createSprite(texture, *descriptor_layout, *descriptor_pool);
    auto view   = sprite.generateSpriteView(4);
    EXPECT_EQ(view.sprite_id, 4);
    EXPECT_EQ(view.size, gpu::type::CoordinateSize(size_x, size_y));
    EXPECT_EQ(view.hitbox_offset, gpu::type::Coordinates(0, 0));

    auto pipeline_layout = createPipelineLayout(*descriptor_layout);
    auto command         = getCommandPool().alocateBuffer();
    command.begin(vk::CommandBufferUsageFlagBits::eOneTimeSubmit);

    gpu::sprite::SpritePushData push{};
    push.coord_offset = {0.0f, 0.0f};
    sprite.draw(*pipeline_layout, command, push, 0);

    EXPECT_NO_THROW(command.end());

    EXPECT_FLOAT_EQ(push.coord_scaler.x, 1.0f);
    EXPECT_FLOAT_EQ(push.coord_scaler.y, 1.0f);
    EXPECT_FLOAT_EQ(push.coord_offset.x, 0.0f);
    EXPECT_FLOAT_EQ(push.coord_offset.y, 0.0f);
    EXPECT_FLOAT_EQ(push.uv_scaler.x, 1.0f);
    EXPECT_FLOAT_EQ(push.uv_scaler.y, 1.0f);
    EXPECT_FLOAT_EQ(push.uv_offset.x, 0.0f);
    EXPECT_FLOAT_EQ(push.uv_offset.y, 0.0f);
}

} // namespace kustest
