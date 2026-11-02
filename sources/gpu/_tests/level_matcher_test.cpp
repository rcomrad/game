#include "kernel/tester/commands_fixture.hpp"
#include <gtest/gtest.h>
#include <vulkan/vulkan.hpp>

#include "gpu/hardware/level_matcher.hpp"

namespace kustest
{
namespace
{

VkDebugUtilsMessengerCallbackDataEXT
makeCallbackData(char const* a_message_id)
{
    VkDebugUtilsMessengerCallbackDataEXT data{};
    data.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CALLBACK_DATA_EXT;
    data.pMessageIdName = a_message_id;
    data.pMessage       = "test message";
    return data;
}

} // namespace

class LevelMatcherTest : public CommandsFixture
{
protected:
    LevelMatcherTest() : m_matcher(gpu::hard::LevelMatcher::testRules())
    {
    }

    gpu::hard::LevelMatcher& getMatcher()
    {
        return m_matcher;
    }

    static core::LogLevel levelFor(
        gpu::hard::LevelMatcher& a_matcher,
        vk::DebugUtilsMessageSeverityFlagBitsEXT a_severity,
        char const* a_message_id)
    {
        auto data = makeCallbackData(a_message_id);
        return a_matcher.getLevel(a_severity, &data);
    }

private:
    gpu::hard::LevelMatcher m_matcher;
};

TEST_F(LevelMatcherTest, TestRulesDemoteKnownWarnings)
{
    auto const warning = vk::DebugUtilsMessageSeverityFlagBitsEXT::eWarning;

    EXPECT_EQ(levelFor(getMatcher(), warning, "VALIDATION-SETTINGS"),
              core::LogLevel::INFO);
    EXPECT_EQ(
        levelFor(getMatcher(), warning, "BestPractices-specialuse-extension"),
        core::LogLevel::INFO);
    EXPECT_EQ(
        levelFor(getMatcher(), warning, "WARNING-GPU-Assisted-Validation"),
        core::LogLevel::INFO);
    EXPECT_EQ(levelFor(getMatcher(), warning,
                       "BestPractices-vkBindBufferMemory-"
                       "small-dedicated-allocation"),
              core::LogLevel::INFO);
    EXPECT_EQ(levelFor(getMatcher(), warning,
                       "BestPractices-vkBindImageMemory-"
                       "small-dedicated-allocation"),
              core::LogLevel::INFO);
    EXPECT_EQ(levelFor(getMatcher(), warning, "Loader Message"),
              core::LogLevel::INFO);
}

TEST_F(LevelMatcherTest, RulesDoNotHideErrorsOrRemapInfo)
{
    EXPECT_EQ(levelFor(getMatcher(),
                       vk::DebugUtilsMessageSeverityFlagBitsEXT::eError,
                       "Loader Message"),
              core::LogLevel::ERROR);
    EXPECT_EQ(levelFor(getMatcher(),
                       vk::DebugUtilsMessageSeverityFlagBitsEXT::eError,
                       "VALIDATION-SETTINGS"),
              core::LogLevel::ERROR);
    EXPECT_EQ(levelFor(getMatcher(),
                       vk::DebugUtilsMessageSeverityFlagBitsEXT::eInfo,
                       "Loader Message"),
              core::LogLevel::SPAM);
}

TEST_F(LevelMatcherTest, UnknownOrMissingMessageIdUsesSeverity)
{
    auto const warning = vk::DebugUtilsMessageSeverityFlagBitsEXT::eWarning;

    EXPECT_EQ(levelFor(getMatcher(), warning, "unknown-message"),
              core::LogLevel::WARN);
    EXPECT_EQ(levelFor(getMatcher(), warning, nullptr), core::LogLevel::WARN);
    EXPECT_EQ(getMatcher().getLevel(warning, nullptr), core::LogLevel::WARN);
}

TEST_F(LevelMatcherTest, ClearAndDefaultCommandsChangeRules)
{
    auto const warning = vk::DebugUtilsMessageSeverityFlagBitsEXT::eWarning;

    execCommand("vulkan msglvl clear");
    EXPECT_EQ(levelFor(getMatcher(), warning, "Loader Message"),
              core::LogLevel::WARN);

    execCommand("vulkan msglvl default");
    EXPECT_EQ(levelFor(getMatcher(), warning, "Loader Message"),
              core::LogLevel::WARN);
    EXPECT_EQ(levelFor(getMatcher(), warning, "VALIDATION-SETTINGS"),
              core::LogLevel::WARN);
    EXPECT_EQ(levelFor(getMatcher(), warning,
                       "BestPractices-vkBindBufferMemory-"
                       "small-dedicated-allocation"),
              core::LogLevel::INFO);
}

} // namespace kustest
