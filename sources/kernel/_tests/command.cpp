#include "kernel/framework/command/command_caller.hpp"
#include "kernel/framework/command/include_me.hpp"
#include "kernel/framework/command/registrate_command.hpp"
#include "kernel/framework/core/kernel.hpp"
#include "kernel/framework/logger/include_me.hpp"
#include "kernel/tester/commands_fixture.hpp"

#include <memory>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace kustest
{

namespace
{

class CommandOwner : public core::CommandCallerManager
{
public:
    CommandOwner() = default;

    CommandOwner(CommandOwner&& other) noexcept
    {
        *this = std::move(other);
    }
    CommandOwner& operator=(CommandOwner&& other) noexcept
    {
        core::CommandCallerManager::operator=(std::move(other));
        m_call_count = 0;
        return *this;
    }

    CommandOwner(const CommandOwner&)            = delete;
    CommandOwner& operator=(const CommandOwner&) = delete;

    void registrate(std::string_view const a_name,
                    std::string_view const a_desc = "")
    {
        REGISTRATE_COMMAND(handle, a_name, a_desc);
    }

    int callCount() const noexcept
    {
        return m_call_count;
    }

    std::string const& lastValue() const noexcept
    {
        return m_last_value;
    }

    std::vector<std::string> const& lastArguments() const noexcept
    {
        return m_last_arguments;
    }

    std::unordered_map<std::string, std::string> const& lastVariables()
        const noexcept
    {
        return m_last_variables;
    }

private:
    int m_call_count = 0;
    std::string m_last_value;
    std::vector<std::string> m_last_arguments;
    std::unordered_map<std::string, std::string> m_last_variables;

    void handle(core::Command& a_command)
    {
        ++m_call_count;
        m_last_value     = a_command.value;
        m_last_arguments = a_command.arguments;
        m_last_variables = a_command.variables;
        LOG_CMD("handled");
    }
};

} // namespace

class UTestCommand : public CommandsFixture
{
public:
    static bool hasError(std::string const& a_result)
    {
        return a_result.find(ERROR_PREFIX) != std::string::npos;
    }

private:
    static constexpr const char* ERROR_PREFIX = "no suitable command handler";
};

TEST_F(UTestCommand, simple_command)
{
    {
        CommandOwner owner;
        owner.registrate("ut_simple", "Test command.");

        EXPECT_EQ(execCommand("ut_simple"), "handled");
        EXPECT_EQ(owner.callCount(), 1);
        EXPECT_EQ(owner.lastValue(), "ut_simple");
        EXPECT_TRUE(owner.lastArguments().empty());
        EXPECT_TRUE(owner.lastVariables().empty());

        auto help_str = execCommand("help");
        EXPECT_NE(help_str.find("ut_simple"), std::string::npos);
        EXPECT_NE(help_str.find("Test command."), std::string::npos);
    }
    EXPECT_TRUE(hasError(execCommand("ut_simple")));

    auto help = execCommand("help");
    EXPECT_EQ(help.find("ut_simple"), std::string::npos);
    EXPECT_EQ(help.find("Test command."), std::string::npos);
}

TEST_F(UTestCommand, multi_word_command_preserves_arguments_and_variables)
{
    CommandOwner owner;
    owner.registrate("ut multi word command");

    EXPECT_TRUE(hasError(execCommand("ut")));
    EXPECT_TRUE(hasError(execCommand("ut multi")));
    EXPECT_TRUE(hasError(execCommand("ut multi word")));
    EXPECT_EQ(owner.callCount(), 0);

    EXPECT_EQ(execCommand("ut multi word command arg1 arg2 key=value"),
              "handled");
    EXPECT_EQ(owner.callCount(), 1);
    EXPECT_EQ(owner.lastValue(), "ut multi word command");

    ASSERT_EQ(owner.lastArguments().size(), 2);
    EXPECT_EQ(owner.lastArguments().at(0), "arg1");
    EXPECT_EQ(owner.lastArguments().at(1), "arg2");

    ASSERT_EQ(owner.lastVariables().size(), 1);
    EXPECT_EQ(owner.lastVariables().at("key"), "value");
}

TEST_F(UTestCommand, removing_one_command_keeps_shared_prefix)
{
    {
        CommandOwner first;
        first.registrate("ut.shared one");

        {
            CommandOwner second;
            second.registrate("ut.shared two");

            EXPECT_EQ(execCommand("ut.shared one"), "handled");
            EXPECT_EQ(execCommand("ut.shared two"), "handled");
        }

        EXPECT_EQ(execCommand("ut.shared one"), "handled");
        EXPECT_TRUE(hasError(execCommand("ut.shared two")));
    }

    EXPECT_TRUE(hasError(execCommand("ut.shared one")));

    CommandOwner combined;
    combined.registrate("ut.shared two");
    EXPECT_TRUE(hasError(execCommand("ut.shared one")));
    EXPECT_EQ(execCommand("ut.shared two"), "handled");

    combined.registrate("ut.shared one");
    EXPECT_EQ(execCommand("ut.shared one"), "handled");
    EXPECT_EQ(execCommand("ut.shared two"), "handled");
}

TEST_F(UTestCommand, move_construction_rebinds_registered_commands)
{
    CommandOwner source;
    source.registrate("ut_moved");

    EXPECT_EQ(execCommand("ut_moved"), "handled");
    EXPECT_EQ(source.callCount(), 1);

    auto target1 = std::move(source);
    EXPECT_EQ(execCommand("ut_moved"), "handled");
    EXPECT_EQ(source.callCount(), 1);
    EXPECT_EQ(target1.callCount(), 1);

    CommandOwner target2;
    target2 = std::move(target1);
    EXPECT_EQ(execCommand("ut_moved"), "handled");
    EXPECT_EQ(source.callCount(), 1);
    EXPECT_EQ(target1.callCount(), 1);
    EXPECT_EQ(target2.callCount(), 1);
}

} // namespace kustest
