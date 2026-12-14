#include "commands_fixture.hpp"

#include "kernel/framework/core/kernel.hpp"

#include <string>
#include <string_view>

kustest::CommandsFixture::CommandsFixture() : m_is_running(false)
{
    m_exec_thread = std::thread(&CommandsFixture::run, this);
    m_is_running  = true;
}

kustest::CommandsFixture::~CommandsFixture()
{
    terminateKernel();
}

std::string
kustest::CommandsFixture::execCommand(const std::string& a_command)
{
    auto ptr_result = m_input_buffer.execCommand(a_command.data());
    EXPECT_NE(ptr_result.get(), nullptr);
    if (ptr_result.get() == nullptr)
    {
        throw std::runtime_error("nullptr command result");
    }

    std::string result(ptr_result.get());
    while (result.size() && std::isspace(result.back()))
    {
        result.pop_back();
    }
    return result;
}

void
kustest::CommandsFixture::run() const noexcept
{
    EXPECT_NO_THROW(KERNEL.run());
}

void
kustest::CommandsFixture::terminateKernel()
{
    if (m_is_running)
    {
        KERNEL.stop();
        m_is_running = false;
        m_exec_thread.join();
    }
}
