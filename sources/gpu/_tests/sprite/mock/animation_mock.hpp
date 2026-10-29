#pragma once

#include "kernel/tester/fixture.hpp"

#include "gpu/sprite/animation.hpp"
#include "gpu/sprite/texture_info.hpp"

namespace kustest
{

class AnimationMock : public gpu::sprite::Animation
{
public:
    AnimationMock(gpu::sprite::TextureInfo const& a_info);

    using Animation::drawAnimation;
};

} // namespace kustest
