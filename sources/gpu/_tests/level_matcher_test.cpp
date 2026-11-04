#include "kernel/tester/commands_fixture.hpp"
#include <gtest/gtest.h>
#include <vulkan/vulkan.hpp>

#include "gpu/hardware/level_matcher.hpp"

namespace kustest
{

class LevelMatcherTest : public CommandsFixture
{
    using Severity = vk::DebugUtilsMessageSeverityFlagBitsEXT;

protected:
    void check(bool a_turn_on_redefinition)
    {
        for (auto [s, n] : std::initializer_list<std::pair<Severity, char>>{
                 {Severity::eVerbose, 's'},
                 {Severity::eInfo,    's'},
                 {Severity::eWarning, 'w'},
                 {Severity::eError,   'e'}
        })
        {

            expect("test_stable_msg", s, n);
            expect("test_msg_s", s, a_turn_on_redefinition ? ' ' : n);
            expect("test_msg_t", s, a_turn_on_redefinition ? ' ' : n);
            expect("test_msg_i", s, a_turn_on_redefinition ? ' ' : n);
            expect("test_msg_w", s, a_turn_on_redefinition ? ' ' : n);
            expect("test_msg_e", s, a_turn_on_redefinition ? ' ' : n);
        }
    }

private:
    gpu::hard::LevelMatcher m_matcher;

    void expect(std::string const& a_message_id_name,
                Severity const a_severity,
                char a_flag)
    {
        core::LogLevel output_level;
        if (' ' == a_flag)
        {
            a_flag = a_message_id_name.back();
        }
        switch (a_flag)
        {
            case 's':
                output_level = core::LogLevel::SPAM;
                break;
            case 't':
                output_level = core::LogLevel::TRACE;
                break;
            case 'i':
                output_level = core::LogLevel::INFO;
                break;
            case 'w':
                output_level = core::LogLevel::WARN;
                break;
            case 'e':
                output_level = core::LogLevel::ERROR;
                break;
        }

        VkDebugUtilsMessengerCallbackDataEXT data{};
        data.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CALLBACK_DATA_EXT;
        data.pMessageIdName = a_message_id_name.data();
        data.pMessage       = "test message";

        EXPECT_EQ(m_matcher.getLevel(a_severity, &data), output_level)
            << a_message_id_name;
    }
};

TEST_F(LevelMatcherTest, TestRulesDemoteKnownWarnings)
{
    execCommand("vulkan msglvl clear");
    check(false);

    execCommand("vulkan msglvl __special_test_case");
    check(true);

    execCommand("vulkan msglvl clear");
    check(false);
}

} // namespace kustest
