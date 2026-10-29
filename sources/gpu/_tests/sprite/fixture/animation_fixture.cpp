#include "animation_fixture.hpp"

#include "gpu/sprite/sprite_push_data.hpp"
#include "gpu/sprite/texture_info.hpp"

namespace kustest
{

void
AnimationFixture::checkAllOffsets(AnimationMock const& a_animation)
{
    int num = 0;
    for (int i = 0; i < dimensions.x; ++i)
    {
        for (int j = 0; j < dimensions.y; ++j)
        {
            double x = 1. / dimensions.x * i;
            double y = 1. / dimensions.y * j;
            checkPushOffset(a_animation, num, x, y);
            ++num;
        }
    }
    EXPECT_GT(num, 0);
}

void
AnimationFixture::checkPushOffset(AnimationMock const& a_animation,
                                  int a_frame_num,
                                  double a_x,
                                  double a_y)
{
    auto benchmark = constructWithGarbage<gpu::sprite::SpritePushData>();
    gpu::sprite::SpritePushData tested = benchmark;

    benchmark.uv_scaler.x = 1. / dimensions.x;
    benchmark.uv_scaler.y = 1. / dimensions.y;

    benchmark.uv_offset.x = a_x;
    benchmark.uv_offset.y = a_y;

    a_animation.drawAnimation(tested, a_frame_num);
    EXPECT_EQ(tested, benchmark);
}

} // namespace kustest
