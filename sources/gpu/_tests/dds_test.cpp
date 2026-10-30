#include "kernel/tester/fixture.hpp"

#include <cstring>
#include <string>

#include "gpu/sprite/dds_structs.hpp"

namespace kustest
{

namespace
{

std::string
makeDDS(uint32_t a_width, uint32_t a_height)
{
    const size_t size = sizeof(gpu::sprite::DDSFile) + a_width * a_height * 4;
    std::string content(size, 0);
    Fixture::fillWithGarbage(content.data(), size);

    auto* file = reinterpret_cast<gpu::sprite::DDSFile*>(content.data());

    std::memcpy(file->magic, "DDS ", 4);
    file->header.size                 = 124;
    file->header.flags                = 0x1007;
    file->header.width                = a_width;
    file->header.height               = a_height;
    file->header.pitch_or_linear_size = a_width * 4;
    file->header.pixel_format.size    = 32;
    file->header.pixel_format.flags   = 0x41;

    return content;
}

} // namespace

TEST(DDSTest, ParsesDimensionsAndPixelPointer)
{
    const int size_x = 2;
    const int size_y = 5;

    const auto content       = makeDDS(size_x, size_y);
    auto copy                = content;
    const auto real_data_ptr = content.data() + sizeof(gpu::sprite::DDSFile);

    auto pixels = gpu::sprite::pixelArrayFromDDS(std::move(copy));

    EXPECT_EQ(pixels.size, gpu::type::CoordinateSize(size_x, size_y));
    ASSERT_NE(pixels.data_ptr, nullptr);
    EXPECT_EQ(pixels.data_ptr,
              pixels.allocated_buffer.data() + sizeof(gpu::sprite::DDSFile));

    EXPECT_STREQ(pixels.data_ptr, static_cast<const char*>(real_data_ptr));
}

} // namespace kustest
