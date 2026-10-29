#pragma once

#include "kernel/tester/fixture.hpp"

#include "gpu/_tests/sprite/mock/animation_mock.hpp"
#include "gpu/_tests/sprite/mock/texture_info_mock.hpp"
#include "gpu/sprite/animation.hpp"

namespace kustest
{

class AnimationFixture : public Fixture, public TextureInfoMock
{
public:
    void checkAllOffsets(AnimationMock const& a_animation);

private:
    void checkPushOffset(AnimationMock const& a_animation,
                         int a_frame_num,
                         double a_x,
                         double a_y);
};

} // namespace kustest
