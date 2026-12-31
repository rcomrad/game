#include "kernel/utility/string/tokeniser.hpp"

#include <gtest/gtest.h>

namespace
{
using core::Tokeniser;

TEST(TokeniserTest, NestedValuesLeaveSeparatorsForTheParser)
{
    Tokeniser t(R"( [ {`ava`, {0, {name: `gav`, data: [1, 2], num: -6.7e1}}}])"
                "\n");
    ASSERT_TRUE(t.consume(' '));
    ASSERT_TRUE(t.consume('['));
    ASSERT_TRUE(t.consume(' '));
    ASSERT_TRUE(t.consume('{'));
    EXPECT_EQ(t.readString(), "ava");
    ASSERT_TRUE(t.consume(','));
    ASSERT_TRUE(t.consume(' '));
    ASSERT_TRUE(t.consume('{'));
    EXPECT_EQ(t.readNumber<int>(), 0);
    ASSERT_TRUE(t.consume(','));
    ASSERT_TRUE(t.consume(' '));
    ASSERT_TRUE(t.consume('{'));
    EXPECT_EQ(t.readIdentifier(), "name");
    EXPECT_EQ(t.readString(), "gav");
    ASSERT_TRUE(t.consume(','));
    EXPECT_EQ(t.readIdentifier(), "data");
    ASSERT_TRUE(t.consume(' '));
    ASSERT_TRUE(t.consume('['));
    EXPECT_EQ(t.readNumber<unsigned>(), 1u);
    ASSERT_TRUE(t.consume(','));
    EXPECT_EQ(t.readNumber<int>(), 2);
    ASSERT_TRUE(t.consume(']'));
    ASSERT_TRUE(t.consume(','));
    EXPECT_EQ(t.readIdentifier(), "num");
    EXPECT_EQ(t.readNumber<double>(), -67.0);
    for (char ch : std::string_view("}}}]"))
    {
        ASSERT_TRUE(t.consume(ch));
    }
    EXPECT_TRUE(t.isFinished());
}

TEST(TokeniserTest, SkipsWhitespaceOutsideStrings)
{
    Tokeniser t("{\n    `  string in struct  `\n}\n");
    ASSERT_TRUE(t.consume('{'));
    EXPECT_FALSE(t.isFinished());
    EXPECT_EQ(t.readString(), "  string in struct  ");
    ASSERT_TRUE(t.consume('\n'));
    ASSERT_TRUE(t.consume('}'));
    EXPECT_TRUE(t.isFinished());
}

TEST(TokeniserTest, ConsumeChecksOnlyTheCurrentCharacter)
{
    Tokeniser t("5  ,\n}");
    ASSERT_EQ(t.readNumber<int>(), 5);
    EXPECT_FALSE(t.consume(','));
    ASSERT_TRUE(t.consume(' '));
    EXPECT_FALSE(t.consume(','));
    ASSERT_TRUE(t.consume(' '));
    ASSERT_TRUE(t.consume(','));
    EXPECT_FALSE(t.consume('}'));
    ASSERT_TRUE(t.consume('\n'));
    ASSERT_TRUE(t.consume('}'));
    EXPECT_FALSE(t.consume('}'));
}

TEST(TokeniserTest, LeavesUnconsumedInputForTheParser)
{
    Tokeniser adjacent("123true`abc`false0\n");
    EXPECT_EQ(adjacent.readNumber<int>(), 123);
    EXPECT_EQ(adjacent.readBool(), true);
    EXPECT_EQ(adjacent.readString(), "abc");
    EXPECT_EQ(adjacent.readBool(), false);
    EXPECT_EQ(adjacent.readNumber<int>(), 0);
    EXPECT_TRUE(adjacent.isFinished());
}

TEST(TokeniserTest, FailedReadsPreserveInput)
{
    Tokeniser t("\tflag2: false, true\n\r");
    EXPECT_FALSE(t.readBool().has_value());
    EXPECT_FALSE(t.consume(','));
    EXPECT_EQ(t.readIdentifier(), "flag2");
    EXPECT_EQ(t.readBool(), false);
    EXPECT_TRUE(t.consume(','));
    EXPECT_EQ(t.readBool(), true);
    EXPECT_TRUE(t.isFinished());
    EXPECT_FALSE(t.readString());
    EXPECT_FALSE(t.readIdentifier());
    EXPECT_FALSE(t.readNumber<int>());
    EXPECT_FALSE(t.consume(','));
    EXPECT_FALSE(t.isFinished());
}

TEST(TokeniserTest, NumberConversion)
{
    Tokeniser t("-0.001, 3.4\n");
    EXPECT_EQ(t.readNumber<double>(), -0.001);
    ASSERT_TRUE(t.consume(','));
    EXPECT_EQ(t.readNumber<float>(), 3.4f);
    EXPECT_TRUE(t.isFinished());

    for (auto input : {"1e9999", "+"})
    {
        Tokeniser invalid(input);
        EXPECT_FALSE(invalid.readNumber<double>()) << input;
        EXPECT_FALSE(invalid.isFinished());
    }
    Tokeniser overflow("99999999999999999999");
    EXPECT_FALSE(overflow.readNumber<int>());
    EXPECT_TRUE(overflow.consume('9'));
}

TEST(TokeniserTest, ReadsBorrowedAndEmptyStrings)
{
    constexpr std::string_view input = "`He said, \"Hello!\"`, ``\n";
    Tokeniser data(input);

    auto const value = data.readString();
    ASSERT_TRUE(value);
    EXPECT_EQ(value->data(), input.data() + 1);
    EXPECT_EQ(value, "He said, \"Hello!\"");
    ASSERT_TRUE(data.consume(','));

    EXPECT_EQ(data.readString(), "");
    EXPECT_TRUE(data.isFinished());
}

TEST(TokeniserTest, RejectsParenthesizedString)
{
    Tokeniser t("(`hello`)\n");
    EXPECT_FALSE(t.readString());
    EXPECT_TRUE(t.consume('('));
}

TEST(TokeniserTest, RejectsUnterminatedString)
{
    Tokeniser t("`unfinished");
    EXPECT_FALSE(t.readString());
    EXPECT_TRUE(t.consume('`'));
}

TEST(TokeniserTest, RequiresFinalLineBreak)
{
    for (auto input : {"42\n", "42\n\r"})
    {
        Tokeniser t(input);
        EXPECT_EQ(t.readNumber<int>(), 42);
        EXPECT_TRUE(t.isFinished());
    }

    for (auto input : {"42", "42 ", "42\t", "42\r", "42\n\n", "42 \n", "42\n "})
    {
        Tokeniser t(input);
        EXPECT_EQ(t.readNumber<int>(), 42);
        EXPECT_FALSE(t.isFinished());
    }
}

TEST(TokeniserTest, ReadsFieldNameAndConsumesColon)
{
    {
        Tokeniser correct("  name: 42");
        EXPECT_EQ(correct.readIdentifier(), "name");
        EXPECT_EQ(correct.readNumber<int>(), 42);
    }

    for (auto input : {"name   : 42", "name\t: 42", "name\n: 42"})
    {
        Tokeniser invalid(input);
        EXPECT_FALSE(invalid.readIdentifier());
        EXPECT_TRUE(invalid.consume('n'));
    }

    {
        Tokeniser closed("}, next: 1");
        EXPECT_FALSE(closed.readIdentifier());
        EXPECT_TRUE(closed.consume('}'));
    }

    {
        Tokeniser corrupted("name}, next: 1");
        EXPECT_FALSE(corrupted.readIdentifier());
        EXPECT_TRUE(corrupted.consume('n'));
    }

    {
        Tokeniser missing("name");
        EXPECT_FALSE(missing.readIdentifier());
        EXPECT_TRUE(missing.consume('n'));
    }

    {
        Tokeniser empty(" :");
        EXPECT_FALSE(empty.readIdentifier());
        EXPECT_TRUE(empty.consume(':'));
    }
}

} // namespace
