#pragma once

#include "kernel/tester/fixture.hpp"

#include "gpu/sprite/animation.hpp"
#include "gpu/sprite/texture_info.hpp"

#include "animation_mock.hpp"

namespace kustest
{

class TextureInfoMock : public gpu::sprite::TextureInfo
{
    using AnimationMap = std::unordered_map<std::string, std::vector<int>>;

public:
    void setDementions(int a_x, int a_y);
    void setAnimation(AnimationMap&& a_map);

    AnimationMock constructAnimation();
};

} // namespace kustest
