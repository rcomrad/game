#include "kernel/utility/string/tokeniser.hpp"

#include <gtest/gtest.h>

#include <string>
#include <string_view>

namespace
{
using core::Tokeniser;

TEST(TokeniserTest, NestedValuesLeaveSeparatorsForTheParser)
{
    Tokeniser t(R"( [ {`ava`, {0, {name: `gav`, data: [1, 2], num: -6.7e1}}}])"
                "\n");
    ASSERT_TRUE(t.consumeWithSpace('['));
    ASSERT_TRUE(t.consumeWithSpace('{'));
    std::string key;
    ASSERT_TRUE(t.readData(key));
    EXPECT_EQ(key, "ava");
    ASSERT_TRUE(t.consumeExact(','));
    ASSERT_TRUE(t.consumeWithSpace('{'));
    int index{};
    ASSERT_TRUE(t.readData(index));
    EXPECT_EQ(index, 0);
    ASSERT_TRUE(t.consumeExact(','));
    ASSERT_TRUE(t.consumeWithSpace('{'));
    EXPECT_EQ(t.readIdentifier(), "name");
    std::string name;
    ASSERT_TRUE(t.readData(name));
    EXPECT_EQ(name, "gav");
    ASSERT_TRUE(t.consumeExact(','));
    EXPECT_EQ(t.readIdentifier(), "data");
    ASSERT_TRUE(t.consumeWithSpace('['));
    unsigned first{};
    int second{};
    ASSERT_TRUE(t.readData(first));
    EXPECT_EQ(first, 1u);
    ASSERT_TRUE(t.consumeExact(','));
    ASSERT_TRUE(t.readData(second));
    EXPECT_EQ(second, 2);
    ASSERT_TRUE(t.consumeExact(']'));
    ASSERT_TRUE(t.consumeExact(','));
    EXPECT_EQ(t.readIdentifier(), "num");
    double num{};
    ASSERT_TRUE(t.readData(num));
    EXPECT_EQ(num, -67.0);
    for (char ch : std::string_view("}}}]"))
    {
        ASSERT_TRUE(t.consumeExact(ch));
    }
    EXPECT_TRUE(t.isFinished());
}

TEST(TokeniserTest, SkipsWhitespaceOutsideStrings)
{
    Tokeniser t("{\n    `  string in struct  `\n}\n");
    ASSERT_TRUE(t.consumeExact('{'));
    EXPECT_FALSE(t.isFinished());
    std::string value;
    ASSERT_TRUE(t.readData(value));
    EXPECT_EQ(value, "  string in struct  ");
    ASSERT_TRUE(t.consumeWithSpace('}'));
    EXPECT_TRUE(t.isFinished());
}

TEST(TokeniserTest, ConsumeWithSpaceLeavesUnmatchedCharacter)
{
    Tokeniser data(" \r\n\t[ 1]\n");
    EXPECT_FALSE(data.consumeExact('['));
    EXPECT_FALSE(data.consumeWithSpace('{'));
    ASSERT_TRUE(data.consumeExact('['));
    EXPECT_TRUE(data.consumeExact(' '));
    int value{};
    ASSERT_TRUE(data.readData(value));
    EXPECT_EQ(value, 1);
    ASSERT_TRUE(data.consumeWithSpace(']'));
    EXPECT_TRUE(data.isFinished());
}

TEST(TokeniserTest, ConsumeExactChecksOnlyTheCurrentCharacter)
{
    Tokeniser t("5  ,\n}");
    int value{};
    ASSERT_TRUE(t.readData(value));
    EXPECT_EQ(value, 5);
    EXPECT_FALSE(t.consumeExact(','));
    ASSERT_TRUE(t.consumeExact(' '));
    EXPECT_FALSE(t.consumeExact(','));
    ASSERT_TRUE(t.consumeExact(' '));
    ASSERT_TRUE(t.consumeExact(','));
    EXPECT_FALSE(t.consumeExact('}'));
    ASSERT_TRUE(t.consumeExact('\n'));
    ASSERT_TRUE(t.consumeExact('}'));
    EXPECT_FALSE(t.consumeExact('}'));
}

TEST(TokeniserTest, LeavesUnconsumedInputForTheParser)
{
    Tokeniser adjacent("123true`abc`false0\n");
    int number{};
    bool flag{};
    std::string text;
    ASSERT_TRUE(adjacent.readData(number));
    EXPECT_EQ(number, 123);
    ASSERT_TRUE(adjacent.readData(flag));
    EXPECT_TRUE(flag);
    ASSERT_TRUE(adjacent.readData(text));
    EXPECT_EQ(text, "abc");
    ASSERT_TRUE(adjacent.readData(flag));
    EXPECT_FALSE(flag);
    ASSERT_TRUE(adjacent.readData(number));
    EXPECT_EQ(number, 0);
    EXPECT_TRUE(adjacent.isFinished());
}

TEST(TokeniserTest, FailedReadsPreserveInput)
{
    Tokeniser t("\tflag2: false, true\n\r");
    bool flag = true;
    EXPECT_FALSE(t.readData(flag));
    EXPECT_TRUE(flag);
    EXPECT_FALSE(t.consumeExact(','));
    EXPECT_EQ(t.readIdentifier(), "flag2");
    ASSERT_TRUE(t.readData(flag));
    EXPECT_FALSE(flag);
    EXPECT_TRUE(t.consumeExact(','));
    ASSERT_TRUE(t.readData(flag));
    EXPECT_TRUE(flag);
    EXPECT_TRUE(t.isFinished());
    std::string text = "previous";
    int number       = 42;
    EXPECT_FALSE(t.readData(text));
    EXPECT_EQ(text, "previous");
    EXPECT_FALSE(t.readIdentifier());
    EXPECT_FALSE(t.readData(number));
    EXPECT_EQ(number, 42);
    EXPECT_FALSE(t.consumeExact(','));
    EXPECT_FALSE(t.isFinished());
}

TEST(TokeniserTest, NumberConversion)
{
    Tokeniser t("-0.001, 3.4\n");
    double first{};
    float second{};
    ASSERT_TRUE(t.readData(first));
    EXPECT_EQ(first, -0.001);
    ASSERT_TRUE(t.consumeExact(','));
    ASSERT_TRUE(t.readData(second));
    EXPECT_EQ(second, 3.4f);
    EXPECT_TRUE(t.isFinished());

    for (auto input : {"1e9999", "+"})
    {
        Tokeniser invalid(input);
        double value = 2.5;
        EXPECT_FALSE(invalid.readData(value)) << input;
        EXPECT_EQ(value, 2.5);
        EXPECT_FALSE(invalid.isFinished());
    }
    Tokeniser overflow("99999999999999999999");
    int number = 7;
    EXPECT_FALSE(overflow.readData(number));
    EXPECT_EQ(number, 7);
    EXPECT_TRUE(overflow.consumeExact('9'));
}

TEST(TokeniserTest, ReadsOwnedAndEmptyStrings)
{
    char input[] = "`He said, \"Hello!\"`, ``\n";
    Tokeniser data(input);

    std::string value;
    ASSERT_TRUE(data.readData(value));
    input[1] = 'X';
    EXPECT_EQ(value, "He said, \"Hello!\"");
    ASSERT_TRUE(data.consumeExact(','));

    ASSERT_TRUE(data.readData(value));
    EXPECT_TRUE(value.empty());
    EXPECT_TRUE(data.isFinished());
}

TEST(TokeniserTest, RejectsParenthesizedString)
{
    Tokeniser t("(`hello`)\n");
    std::string value = "previous";
    EXPECT_FALSE(t.readData(value));
    EXPECT_EQ(value, "previous");
    EXPECT_TRUE(t.consumeExact('('));
}

TEST(TokeniserTest, RejectsUnterminatedString)
{
    Tokeniser t("`unfinished");
    std::string value = "previous";
    EXPECT_FALSE(t.readData(value));
    EXPECT_EQ(value, "previous");
    EXPECT_TRUE(t.consumeExact('`'));
}

TEST(TokeniserTest, RequiresFinalLineBreak)
{
    for (auto input : {"42\n", "42\n\r"})
    {
        Tokeniser t(input);
        int value{};
        ASSERT_TRUE(t.readData(value)) << input;
        EXPECT_EQ(value, 42);
        EXPECT_TRUE(t.isFinished());
    }

    for (auto input : {"42", "42 ", "42\t", "42\r", "42\n\n", "42 \n", "42\n "})
    {
        Tokeniser t(input);
        int value{};
        ASSERT_TRUE(t.readData(value)) << input;
        EXPECT_EQ(value, 42);
        EXPECT_FALSE(t.isFinished());
    }
}

TEST(TokeniserTest, ReadsFieldNameAndConsumesColon)
{
    {
        Tokeniser correct("  name: 42");
        EXPECT_EQ(correct.readIdentifier(), "name");
        int value{};
        ASSERT_TRUE(correct.readData(value));
        EXPECT_EQ(value, 42);
    }

    for (auto input : {"name   : 42", "name\t: 42", "name\n: 42"})
    {
        Tokeniser invalid(input);
        EXPECT_FALSE(invalid.readIdentifier());
        EXPECT_TRUE(invalid.consumeExact('n'));
    }

    {
        Tokeniser closed("}, next: 1");
        EXPECT_FALSE(closed.readIdentifier());
        EXPECT_TRUE(closed.consumeExact('}'));
    }

    {
        Tokeniser corrupted("name}, next: 1");
        EXPECT_FALSE(corrupted.readIdentifier());
        EXPECT_TRUE(corrupted.consumeExact('n'));
    }

    {
        Tokeniser missing("name");
        EXPECT_FALSE(missing.readIdentifier());
        EXPECT_TRUE(missing.consumeExact('n'));
    }

    {
        Tokeniser empty(" :");
        EXPECT_FALSE(empty.readIdentifier());
        EXPECT_TRUE(empty.consumeExact(':'));
    }
}

} // namespace
