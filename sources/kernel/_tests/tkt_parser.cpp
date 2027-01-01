#include "kernel/utility/string/tkt_parser.hpp"

#include <gtest/gtest.h>

#include <array>
#include <functional>
#include <map>
#include <optional>
#include <set>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

namespace
{
using core::TKTParser;

struct Numbers
{
    int level;
    double ndc;
    int type;
    float size;
};

struct Record
{
    std::string name;
    std::array<int, 5> coordinates;
    double size;

    bool operator==(Record const&) const = default;
};

using Records = std::map<std::string, std::pair<int, Record>>;

TEST(TKTParserTest, ReadsStandaloneValues)
{
    EXPECT_EQ(TKTParser::operator()<int>("42\n"), 42);
    EXPECT_EQ(TKTParser::operator()<double>("-0.001\n"), -0.001);
    EXPECT_EQ(TKTParser::operator()<std::string>("`abc`\n"), "abc");
    EXPECT_EQ(TKTParser::operator()<bool>("false\n"), false);
    EXPECT_FALSE(TKTParser::operator()<int>("42x\n"));
}

TEST(TKTParserTest, ReadsNamedNumericFields)
{
    auto const result = TKTParser::operator()<Numbers>(R"({
    level: 4,
    ndc: -0.001,
    type: 3,
    size: 3.4
}
)");
    ASSERT_TRUE(result);
    EXPECT_EQ(result->level, 4);
    EXPECT_EQ(result->ndc, -0.001);
    EXPECT_EQ(result->type, 3);
    EXPECT_EQ(result->size, 3.4f);
}

TEST(TKTParserTest, MatchesFieldsByNameRegardlessOfOrder)
{
    auto const result = TKTParser::operator()<Record>(
        "{size: 2, coordinates: [1, 2, 3, 4, 5], name: `test`}\n");
    ASSERT_TRUE(result);
    Record const expected{
        "test", {1, 2, 3, 4, 5},
         2
    };
    EXPECT_EQ(*result, expected);
}

TEST(TKTParserTest, RequiresExactlyTwoValuesInPair)
{
    using Pair        = std::pair<bool, int>;
    auto const result = TKTParser::operator()<Pair>("{false, 7}\n");
    ASSERT_TRUE(result);
    EXPECT_EQ(*result, (Pair{false, 7}));

    for (auto input : {"{false}\n", "{false 7}\n", "{false, 7, 8}\n"})
    {
        EXPECT_FALSE(TKTParser::operator()<Pair>(input)) << input;
    }
}

TEST(TKTParserTest, ReadsStringVectorInOrder)
{
    using Strings = std::vector<std::string>;
    auto const result =
        TKTParser::operator()<Strings>("[`abc`, `gg`, `fufr`]\n");
    ASSERT_TRUE(result);
    EXPECT_EQ(*result, (Strings{"abc", "gg", "fufr"}));
}

TEST(TKTParserTest, ReadsBooleanVectorAndRejectsInvalidElements)
{
    using Flags       = std::vector<bool>;
    auto const result = TKTParser::operator()<Flags>("[true, false, true]\n");
    ASSERT_TRUE(result);
    EXPECT_EQ(*result, (Flags{true, false, true}));
    EXPECT_FALSE(TKTParser::operator()<Flags>("[true, invalid]\n"));
}

TEST(TKTParserTest, ReadsOptionalFieldInsideNestedVectorElements)
{
    struct Texture
    {
        std::string name;
        std::optional<int> level;
    };

    struct Sprite
    {
        Texture texture;
    };

    using Sprites     = std::vector<Sprite>;
    auto const result = TKTParser::operator()<Sprites>(R"([
    {texture: {name: `grass`, level: 0}},
    {texture: {name: `stone`}},
    {texture: {level: 3, name: `sand`}}
]
)");
    ASSERT_TRUE(result);
    ASSERT_EQ(result->size(), 3u);
    EXPECT_EQ((*result)[0].texture.level, 0);
    EXPECT_EQ((*result)[1].texture.name, "stone");
    EXPECT_FALSE((*result)[1].texture.level.has_value());
    EXPECT_EQ((*result)[2].texture.level, 3);

    EXPECT_FALSE(TKTParser::operator()<Sprites>(
        "[{texture: {name: `grass`, level: }}]\n"));
}

TEST(TKTParserTest, ReadsOrderedAndUnorderedSets)
{
    using Ordered        = std::set<int, std::greater<int>>;
    using Unordered      = std::unordered_set<int>;
    constexpr auto input = "[3, 1, 2]\n";

    auto const ordered   = TKTParser::operator()<Ordered>(input);
    auto const unordered = TKTParser::operator()<Unordered>(input);
    ASSERT_TRUE(ordered);
    ASSERT_TRUE(unordered);
    EXPECT_EQ(*ordered, (Ordered{3, 2, 1}));
    EXPECT_EQ(*unordered, (Unordered{1, 2, 3}));

    EXPECT_FALSE(TKTParser::operator()<Ordered>("[1, 1]\n"));
    EXPECT_FALSE(TKTParser::operator()<Unordered>("[1, 1]\n"));
}

TEST(TKTParserTest, RejectsEmptyBlocks)
{
    using Values     = std::vector<int>;
    using Rows       = std::vector<Values>;
    using EmptyArray = std::array<int, 0>;

    EXPECT_FALSE(TKTParser::operator()<Numbers>("{}\n"));
    EXPECT_FALSE(TKTParser::operator()<Values>("[]\n"));
    EXPECT_FALSE(TKTParser::operator()<EmptyArray>("[ ]\n"));
    EXPECT_FALSE(TKTParser::operator()<Rows>("[[1], [\n  ]]\n"));

    auto const result = TKTParser::operator()<Values>("[0]\n");
    ASSERT_TRUE(result);
    EXPECT_EQ(*result, Values{0});
}

TEST(TKTParserTest, AllowsIndentationBeforeBracketsButNotBeforeCommas)
{
    using Rows = std::vector<std::vector<int>>;
    auto const result = TKTParser::operator()<Rows>(
        "[\r\n\t[1, 2],\r\n\t[3, 4]\r\n]\n");
    ASSERT_TRUE(result);
    EXPECT_EQ(*result, (Rows{{1, 2}, {3, 4}}));
    EXPECT_FALSE(TKTParser::operator()<Rows>("[[1, 2] , [3, 4]]\n"));
}

TEST(TKTParserTest, ReadsMapOfPairsWithNestedRecords)
{
    auto const result = TKTParser::operator()<Records>(R"([
    {
        `ava`,
        {0, {name: `gav`, coordinates: [1,2,3,4, 5], size: 0.6}}
    },
    {
        `vufr`,
        {1, {name: `gav2`, coordinates: [0, 0,0,3, 3], size: -67}}
    }
]
)");
    ASSERT_TRUE(result);
    Records const expected{
        {"ava",  {0, {"gav", {1, 2, 3, 4, 5}, 0.6}} },
        {"vufr", {1, {"gav2", {0, 0, 0, 3, 3}, -67}}}
    };
    EXPECT_EQ(*result, expected);
}

TEST(TKTParserTest, RejectsInvalidFieldsAndMissingSeparators)
{
    for (auto input : {"{level: 4\ntype: 3}\n", "{unknown: 4}\n",
                       "{level : 4}\n", "{level: 4x}\n"})
    {
        EXPECT_FALSE(TKTParser::operator()<Numbers>(input)) << input;
    }
}

TEST(TKTParserTest, RejectsMalformedNestedValues)
{
    for (auto input :
         {"[{`k`, {0, {name: `v`, coordinates: [1,2,3,4], size: 0.6}}}]\n",
          "[{`k`, {0, {name: `v`, coordinates: [1,2,3,4,5,6], size: 0.6}}}]\n",
          "[{`k`, {0, {name: `v`, coordinates: [1,2,3,4,5], size: 0.6}}]\n"})
    {
        EXPECT_FALSE(TKTParser::operator()<Records>(input)) << input;
    }
}

TEST(TKTParserTest, RequiresOneCompleteDocument)
{
    for (auto input :
         {"[`abc` `gg`]\n", "[`abc`]", "[`abc`] extra\n", "[`abc`\n"})
    {
        EXPECT_FALSE(TKTParser::operator()<std::vector<std::string>>(input))
            << input;
    }
}
} // namespace
