#pragma once

#include "gpu/sprite/pixel_array.hpp"

namespace kustest
{

class PixelArrayMock : public gpu::sprite::PixelArray
{
public:
    PixelArrayMock(uint32_t a_width, uint32_t a_height);
};

} // namespace kustest
