#include "animation_mock.hpp"

#include "gpu/sprite/sprite_push_data.hpp"
#include "gpu/sprite/texture_info.hpp"

namespace kustest
{

AnimationMock::AnimationMock(gpu::sprite::TextureInfo const& a_info)
    : gpu::sprite::Animation(a_info)
{
}

} // namespace kustest
