#include "kernel/utility/datastructs/ascii_box.hpp"

#include <gtest/gtest.h>

#include <string_view>

namespace
{
using utils::ASCIIBox;
using namespace std::string_view_literals;

TEST(ASCIIBoxTest, InitiallyEmpty)
{
    const ASCIIBox box;
    for (int i = 0; i < 128; ++i)
        EXPECT_FALSE(box.get(static_cast<char>(i))) << i;
}

TEST(ASCIIBoxTest, EachBitIsIndependent)
{
    for (int i = 0; i < 128; ++i)
    {
        ASCIIBox box;
        box.set(static_cast<char>(i));
        for (int j = 0; j < 128; ++j)
            EXPECT_EQ(box.get(static_cast<char>(j)), i == j)
                << "set=" << i << " get=" << j;
    }
}

TEST(ASCIIBoxTest, AllBitsCanCoexist)
{
    ASCIIBox box;
    for (int i = 0; i < 128; ++i) box.set(static_cast<char>(i));
    for (int i = 0; i < 128; ++i)
        EXPECT_TRUE(box.get(static_cast<char>(i))) << i;
}

TEST(ASCIIBoxTest, CStringStopsAtNull)
{
    const ASCIIBox box("a\0b");
    EXPECT_TRUE(box.get('a'));
    EXPECT_FALSE(box.get('\0'));
    EXPECT_FALSE(box.get('b'));
}

TEST(ASCIIBoxTest, ViewIncludesNull)
{
    const ASCIIBox box("a\0b"sv);
    EXPECT_TRUE(box.get('a'));
    EXPECT_TRUE(box.get('\0'));
    EXPECT_TRUE(box.get('b'));
}

TEST(ASCIIBoxTest, ConstructorHonorsViewLength)
{
    const ASCIIBox box("abcd"sv.substr(1, 2));
    EXPECT_FALSE(box.get('a'));
    EXPECT_TRUE(box.get('b'));
    EXPECT_TRUE(box.get('c'));
    EXPECT_FALSE(box.get('d'));
}

TEST(ASCIIBoxTest, SetHonorsUnterminatedBuffer)
{
    const char chars[] = {'a', 'b', 'z'};
    ASCIIBox box;
    box.set(std::string_view(chars, 2));
    EXPECT_TRUE(box.get('a'));
    EXPECT_TRUE(box.get('b'));
    EXPECT_FALSE(box.get('z'));
}

TEST(ASCIIBoxTest, EmptyViews)
{
    ASCIIBox box(std::string_view{});
    box.set("x"sv.substr(0, 0));
    box.set("");
    EXPECT_FALSE(box.get('x'));
    EXPECT_FALSE(box.get('\0'));
}

TEST(ASCIIBoxTest, MixedCallsAccumulate)
{
    ASCIIBox box(", ");
    box.set(",.");
    box.set(";,"sv);
    box.set(',');
    for (char c : " ,.;"sv) EXPECT_TRUE(box.get(c));
    EXPECT_FALSE(box.get(':'));
}

TEST(ASCIIBoxTest, IgnoresNonAsciiBytes)
{
    ASCIIBox box;
    for (int i = 128; i < 256; ++i)
    {
        const auto ch = static_cast<char>(i);
        box.set(ch);
        EXPECT_FALSE(box.get(ch));
    }
    for (int i = 0; i < 128; ++i)
        EXPECT_FALSE(box.get(static_cast<char>(i)));
}

} // namespace
