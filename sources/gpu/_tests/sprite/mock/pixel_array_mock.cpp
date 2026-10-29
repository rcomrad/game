#include "pixel_array_mock.hpp"

#include "kernel/tester/fixture.hpp"

namespace kustest
{

PixelArrayMock::PixelArrayMock(uint32_t a_width, uint32_t a_height)
{
    allocated_buffer.resize(a_width * a_height * 4, 0);
    data_ptr = allocated_buffer.data();
    size     = gpu::type::CoordinateSize(a_width, a_height);

    Fixture::fillWithGarbage(allocated_buffer.data(), allocated_buffer.size());
}

} // namespace kustest
