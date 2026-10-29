#include "texture_info_mock.hpp"

#include "gpu/sprite/sprite_push_data.hpp"
#include "gpu/sprite/texture_info.hpp"

namespace kustest
{

void
TextureInfoMock::setDementions(int a_x, int a_y)
{
    dimensions = gpu::type::Dimensions(a_x, a_y);
}

void
TextureInfoMock::setAnimation(AnimationMap&& a_map)
{
    animation = std::move(a_map);
}

AnimationMock
TextureInfoMock::constructAnimation()
{
    return AnimationMock(*this);
}

} // namespace kustest
