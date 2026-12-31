#pragma once

//------------------------------------------------------------------------------

#include <cstdint>
#include <string_view>

//------------------------------------------------------------------------------

namespace utils
{

struct ASCIIBox
{
public:
    constexpr ASCIIBox()
    {
        data[1] = data[0] = 0;
    }

    constexpr ASCIIBox(char const* a_str) : ASCIIBox()
    {
        set(a_str);
    }

    constexpr ASCIIBox(std::string_view const a_str) : ASCIIBox()
    {
        set(a_str);
    }

    constexpr void set(char const a_ch)
    {
        if (static_cast<unsigned char>(a_ch) < 128)
        {
            data[getBase(a_ch)] |= getMask(a_ch);
        }
    }

    constexpr void set(char const* a_str)
    {
        while (*a_str)
        {
            set(*a_str);
            ++a_str;
        }
    }

    constexpr void set(std::string_view const a_str)
    {
        for (char const ch : a_str)
        {
            set(ch);
        }
    }

    [[nodiscard]]
    constexpr bool get(char const a_ch) const
    {
        return static_cast<unsigned char>(a_ch) < 128 &&
               (data[getBase(a_ch)] & getMask(a_ch));
    }

private:
    // TODO: is std::array faster?
    std::uint64_t data[2];

    static constexpr unsigned getBase(char const a_ch)
    {
        return static_cast<unsigned char>(a_ch) >> 6;
    }

    static constexpr std::uint64_t getMask(char const a_ch)
    {
        return 1ULL << (a_ch & 63);
    }
};

} // namespace utils

//------------------------------------------------------------------------------
