#include "kernel/framework/command/include_me.hpp"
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

constexpr const char* ERROR_PREFIX = "no suitable command handler";

bool
hasError(std::string const& a_result)
{
    return a_result.find(ERROR_PREFIX) != std::string::npos;
}

struct CommandTarget
{
    int call_count = 0;

    void handle(core::Command&)
    {
        ++call_count;
        LOG_CMD("target");
    }
};

// Registers commands the way production owners do: the lambda receives the
// owner instance and CommandCaller handles move rebinding and deregistration.
class CommandOwner : public core::CommandCaller<CommandOwner>
{
public:
    CommandOwner() = default;

    CommandOwner(CommandOwner&&) noexcept            = default;
    CommandOwner& operator=(CommandOwner&&) noexcept = default;

    CommandOwner(const CommandOwner&)            = delete;
    CommandOwner& operator=(const CommandOwner&) = delete;

    void registrate(const char* a_name,
                    const char* a_description = "",
                    const char* a_args        = "")
    {
        registrateBaseCommand(a_name, a_description, a_args,
                              [](core::Command& a_command, CommandOwner& a_self)
                              { a_self.handle(a_command); });
    }

    void registrateOn(const char* a_name, CommandTarget& a_target)
    {
        registrateBaseCommand(
            a_name, "", "", &a_target,
            [](core::Command& a_command, CommandTarget& a_self)
            { a_self.handle(a_command); });
    }

    void retarget(const char* a_name, CommandTarget& a_target)
    {
        updateCommandInstance(a_name, &a_target);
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
};

TEST_F(UTestCommand, simple_command)
{
    CommandOwner owner;
    owner.registrate("ut_simple", "Test command.");

    EXPECT_EQ(execCommand("ut_simple"), "handled");
    EXPECT_EQ(owner.callCount(), 1);
    EXPECT_EQ(owner.lastValue(), "ut_simple");
    EXPECT_TRUE(owner.lastArguments().empty());
    EXPECT_TRUE(owner.lastVariables().empty());
}

TEST_F(UTestCommand, multi_word_command_preserves_arguments_and_variables)
{
    CommandOwner owner;
    owner.registrate("ut multi word command");

    EXPECT_EQ(execCommand("ut multi word command arg1 arg2 key=value"),
              "handled");
    EXPECT_EQ(owner.callCount(), 1);
    EXPECT_EQ(owner.lastValue(), "ut multi word command");

    ASSERT_EQ(owner.lastArguments().size(), 2u);
    EXPECT_EQ(owner.lastArguments()[0], "arg1");
    EXPECT_EQ(owner.lastArguments()[1], "arg2");

    ASSERT_EQ(owner.lastVariables().size(), 1u);
    EXPECT_EQ(owner.lastVariables().at("key"), "value");
}

TEST_F(UTestCommand, incomplete_multi_word_command_reports_error)
{
    CommandOwner owner;
    owner.registrate("ut multi word command");

    EXPECT_TRUE(hasError(execCommand("ut")));
    EXPECT_TRUE(hasError(execCommand("ut multi")));
    EXPECT_TRUE(hasError(execCommand("ut multi word")));
    EXPECT_EQ(owner.callCount(), 0);
}

TEST_F(UTestCommand, unknown_command_reports_error)
{
    EXPECT_TRUE(hasError(execCommand("ut_missing_command")));
}

TEST_F(UTestCommand, destructor_removes_registered_command)
{
    {
        CommandOwner owner;
        owner.registrate("ut_removed");
        EXPECT_EQ(execCommand("ut_removed"), "handled");
    }

    EXPECT_TRUE(hasError(execCommand("ut_removed")));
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
}

TEST_F(UTestCommand, help_lists_only_registered_commands)
{
    {
        CommandOwner owner;
        owner.registrate("ut_visible", "Visible test description.");

        auto help = execCommand("help");
        EXPECT_NE(help.find("ut_visible"), std::string::npos);
        EXPECT_NE(help.find("Visible test description."), std::string::npos);
    }

    auto help = execCommand("help");
    EXPECT_EQ(help.find("ut_visible"), std::string::npos);
    EXPECT_EQ(help.find("Visible test description."), std::string::npos);
}

TEST_F(UTestCommand, duplicate_name_keeps_first_handler)
{
    CommandOwner first;
    CommandOwner second;
    first.registrate("ut_duplicate");
    second.registrate("ut_duplicate");

    EXPECT_EQ(execCommand("ut_duplicate"), "handled");
    EXPECT_EQ(first.callCount(), 1);
    EXPECT_EQ(second.callCount(), 0);
}

TEST_F(UTestCommand, exact_word_takes_precedence_over_prefix)
{
    CommandOwner owner;
    owner.registrate("ut_collision");
    owner.registrate("ut_collision sub");

    EXPECT_EQ(execCommand("ut_collision sub"), "handled");
    EXPECT_EQ(owner.lastValue(), "ut_collision");

    ASSERT_EQ(owner.lastArguments().size(), 1u);
    EXPECT_EQ(owner.lastArguments()[0], "sub");
}

TEST_F(UTestCommand, move_construction_rebinds_registered_commands)
{
    auto source = std::make_unique<CommandOwner>();
    source->registrate("ut_moved");

    auto target = std::make_unique<CommandOwner>(std::move(*source));
    source.reset();

    EXPECT_EQ(execCommand("ut_moved"), "handled");
    EXPECT_EQ(target->callCount(), 1);
    EXPECT_EQ(target->lastValue(), "ut_moved");
}

TEST_F(UTestCommand, move_assignment_rebinds_registered_commands)
{
    CommandOwner source;
    source.registrate("ut_move_assigned");

    CommandOwner target;
    target = std::move(source);

    EXPECT_EQ(execCommand("ut_move_assigned"), "handled");
    EXPECT_EQ(target.callCount(), 1);
    EXPECT_EQ(target.lastValue(), "ut_move_assigned");
}

TEST_F(UTestCommand, external_instance_can_be_retargeted)
{
    CommandOwner owner;
    CommandTarget first;
    CommandTarget second;

    owner.registrateOn("ut_target", first);

    EXPECT_EQ(execCommand("ut_target"), "target");
    EXPECT_EQ(first.call_count, 1);
    EXPECT_EQ(second.call_count, 0);

    owner.retarget("ut_target", second);

    EXPECT_EQ(execCommand("ut_target"), "target");
    EXPECT_EQ(first.call_count, 1);
    EXPECT_EQ(second.call_count, 1);
}

} // namespace kustest
