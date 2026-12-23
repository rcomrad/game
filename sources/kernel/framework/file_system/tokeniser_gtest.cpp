#include <gtest/gtest.h>

#include <cstddef>
#include <initializer_list>
#include <random>
#include <string>
#include <string_view>

#include "tokeniser.hpp"

namespace
{
using core::Tokeniser;
using namespace std::string_view_literals;

struct Step
{
    std::string_view delimiters;
    std::string_view expected;
};

void
checkTokens(std::string_view input, std::initializer_list<Step> steps)
{
    Tokeniser t(input);
    std::size_t index = 0;
    for (const auto& step : steps)
    {
        SCOPED_TRACE(++index);
        ASSERT_FALSE(t.isFinished());
        EXPECT_EQ(t.nextToken(step.delimiters), step.expected);
    }
    EXPECT_TRUE(t.isFinished());
}

TEST(TokeniserTest, EmptyString)
{
    checkTokens("", {});
}

TEST(TokeniserTest, SingleCharacter)
{
    checkTokens("a", {
                         {",", "a"}
    });
}

TEST(TokeniserTest, SingleToken)
{
    checkTokens("hello", {
                             {",", "hello"}
    });
}

TEST(TokeniserTest, MultipleTokens)
{
    checkTokens("one,two,three",
                {
                    {",", "one"  },
                    {",", "two"  },
                    {",", "three"}
    });
}

TEST(TokeniserTest, MultipleDelimiters)
{
    checkTokens(
        "one,two;three four",
        {
            {",; ", "one"  },
            {",; ", "two"  },
            {",; ", "three"},
            {",; ", "four" }
    });
}

TEST(TokeniserTest, ConsecutiveDelimiters)
{
    checkTokens("one,,,two,,,,three",
                {
                    {",", "one"  },
                    {",", "two"  },
                    {",", "three"}
    });
}

TEST(TokeniserTest, LeadingDelimiters)
{
    checkTokens(",,,one,two", {
                                  {",", "one"},
                                  {",", "two"}
    });
}

TEST(TokeniserTest, TrailingDelimiter)
{
    checkTokens("one,two,", {
                                {",", "one"},
                                {",", "two"}
    });
}

TEST(TokeniserTest, TrailingDelimiters)
{
    // The first trailing comma terminates "two". The rest yield one empty view.
    checkTokens("one,two,,,", {
                                  {",", "one"},
                                  {",", "two"},
                                  {",", ""   }
    });
}

TEST(TokeniserTest, OnlyDelimiters)
{
    checkTokens(",,,,,", {
                             {",", ""}
    });
}

TEST(TokeniserTest, EmptyDelimiterSet)
{
    checkTokens("one,two.three", {
                                     {"", "one,two.three"}
    });
}

TEST(TokeniserTest, DuplicateDelimiters)
{
    checkTokens("one,two;three",
                {
                    {",,,;;;", "one"  },
                    {",,,;;;", "two"  },
                    {",,,;;;", "three"}
    });
}

TEST(TokeniserTest, Whitespace)
{
    constexpr auto ws = " \t\r\n"sv;
    checkTokens("  one\t\ttwo\r\nthree  four",
                {
                    {ws, "one"  },
                    {ws, "two"  },
                    {ws, "three"},
                    {ws, "four" }
    });
}

TEST(TokeniserTest, ChangingDelimiters)
{
    checkTokens("45, 43, 45 as.asdf.asd", {
                                              {", ", "45"  },
                                              {", ", "43"  },
                                              {" ",  "45"  },
                                              {".",  "as"  },
                                              {".",  "asdf"},
                                              {".",  "asd" }
    });
}

TEST(TokeniserTest, ChangingDelimitersEveryCall)
{
    checkTokens("a,b.c:d;e|f", {
                                   {",", "a"},
                                   {".", "b"},
                                   {":", "c"},
                                   {";", "d"},
                                   {"|", "e"},
                                   {"",  "f"}
    });
}

TEST(TokeniserTest, DelimiterTableReset)
{
    checkTokens("a,b,c.d,e",
                {
                    {",", "a"  },
                    {".", "b,c"},
                    {",", "d"  },
                    {".", "e"  }
    });
}

TEST(TokeniserTest, PreviousDelimiterAsData)
{
    checkTokens("a,,b.c", {
                              {",", "a" },
                              {".", ",b"},
                              {".", "c" }
    });
}

TEST(TokeniserTest, IndependentTokenisers)
{
    Tokeniser a("1,2,3"), b("a.b.c");
    for (std::size_t i = 0; i < 3; ++i)
    {
        ASSERT_FALSE(a.isFinished());
        EXPECT_EQ(a.nextToken(","), "123"sv.substr(i, 1));
        ASSERT_FALSE(b.isFinished());
        EXPECT_EQ(b.nextToken("."), "abc"sv.substr(i, 1));
    }
    EXPECT_TRUE(a.isFinished());
    EXPECT_TRUE(b.isFinished());
}

TEST(TokeniserTest, OriginalStringUnchanged)
{
    std::string input = "one,two,three";
    checkTokens(input, {
                           {",", "one"  },
                           {",", "two"  },
                           {",", "three"}
    });
    EXPECT_EQ(input, "one,two,three");
}

TEST(TokeniserTest, NoCopy)
{
    constexpr auto input = "one,two,three"sv;
    Tokeniser t(input);
    const auto first = t.nextToken(",");
    ASSERT_FALSE(t.isFinished());
    const auto second = t.nextToken(",");
    ASSERT_FALSE(t.isFinished());
    const auto third = t.nextToken(",");
    EXPECT_EQ(first.data(), input.data());
    EXPECT_EQ(second.data(), input.data() + 4);
    EXPECT_EQ(third.data(), input.data() + 8);
    EXPECT_EQ(first, "one");
    EXPECT_EQ(second, "two");
    EXPECT_EQ(third, "three");
}

TEST(TokeniserTest, EmbeddedNullCharacter)
{
    checkTokens("one\0two\0three"sv,
                {
                    {"\0"sv, "one"  },
                    {"\0"sv, "two"  },
                    {"\0"sv, "three"}
    });
    checkTokens("a\0b,c"sv, {
                                {",", "a\0b"sv},
                                {",", "c"     }
    });
}

TEST(TokeniserTest, AllAsciiDelimiters)
{
    for (int i = 0; i < 128; ++i)
    {
        SCOPED_TRACE(i);
        const std::string delimiter(1, static_cast<char>(i));
        const std::string token = i == 'a' ? "b" : "a";
        checkTokens(token + delimiter + token,
                    {
                        {delimiter, token},
                        {delimiter, token}
        });
    }
}

TEST(TokeniserTest, LongString)
{
    const std::string first(100000, 'a'), second(100000, 'b');
    checkTokens(first + "," + second, {
                                          {",", first },
                                          {",", second}
    });
}

TEST(TokeniserTest, LongDelimiterSequence)
{
    checkTokens(std::string(100000, ',') + "hello", {
                                                        {",", "hello"}
    });
}

void
parseNumbers(Tokeniser& t)
{
    ASSERT_FALSE(t.isFinished());
    EXPECT_EQ(t.nextToken(", "), "45");
    ASSERT_FALSE(t.isFinished());
    EXPECT_EQ(t.nextToken(", "), "43");
    ASSERT_FALSE(t.isFinished());
    EXPECT_EQ(t.nextToken(" "), "45");
}

void
parseWords(Tokeniser& t)
{
    for (auto expected : {"as", "asdf", "asd"})
    {
        ASSERT_FALSE(t.isFinished());
        EXPECT_EQ(t.nextToken("."), expected);
    }
}

TEST(TokeniserTest, DifferentParsingFunctions)
{
    Tokeniser t("45, 43, 45 as.asdf.asd");
    ASSERT_NO_FATAL_FAILURE(parseNumbers(t));
    ASSERT_NO_FATAL_FAILURE(parseWords(t));
    EXPECT_TRUE(t.isFinished());
}

TEST(TokeniserTest, IsFinished)
{
    Tokeniser t("a,b,c");
    for (auto expected : {"a", "b", "c"})
    {
        ASSERT_FALSE(t.isFinished());
        EXPECT_EQ(t.nextToken(","), expected);
    }
    EXPECT_TRUE(t.isFinished());
    EXPECT_TRUE(t.isFinished());
}

TEST(TokeniserTest, RandomInputsAgainstStringView)
{
    std::mt19937 rng(70421);
    auto generate = [&rng](unsigned limit)
    {
        constexpr auto alphabet = "abc ,.;\t\0\x7f"sv;
        std::string s;
        for (auto n = rng() % limit; n > 0; --n)
            s += alphabet[rng() % alphabet.size()];
        return s;
    };
    for (int i = 0; i < 100000; ++i)
    {
        SCOPED_TRACE(i);
        const auto input = generate(100);
        std::string_view rest(input);
        Tokeniser t(input);
        while (!rest.empty())
        {
            ASSERT_FALSE(t.isFinished());
            const auto delimiters = generate(12);
            const auto start      = rest.find_first_not_of(delimiters);
            if (start == std::string_view::npos)
            {
                EXPECT_TRUE(t.nextToken(delimiters).empty());
                break;
            }
            rest.remove_prefix(start);
            const auto end = rest.find_first_of(delimiters);
            ASSERT_EQ(t.nextToken(delimiters), rest.substr(0, end));
            rest.remove_prefix(end == std::string_view::npos ? rest.size()
                                                             : end + 1);
        }
        EXPECT_TRUE(t.isFinished());
    }
}
} // namespace
