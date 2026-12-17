#include "handler.hpp"

//--------------------------------------------------------------------------------

#include "kernel/framework/command/registrate_command.hpp"
#include "kernel/framework/core/kernel.hpp"
#include "kernel/framework/logger/include_me.hpp"
#include "kernel/utility/string/slicer.hpp"

#include <algorithm>
#include <memory>
#include <utility>

#include "state_storage.hpp"

//--------------------------------------------------------------------------------

core::CommandHandler::CommandHandler()
{
    REGISTRATE_COMMAND(help, "help",
                       "Displays a list of all available commands.");
    REGISTRATE_COMMAND(
        test, "___internal_test",
        "This command is used in unit tests. Don't use it. It's meaningless.");
}

// void
// core::CommandHandler::init()
// {
//     REGISTRATE_COMMAND(help, "help",
//                        "Displays a list of all available commands.");
//     REGISTRATE_COMMAND(
//         test, "___internal_test",
//         "This command is used in unit tests. Don't use it. It's
//         meaningless.");
// }

//--------------------------------------------------------------------------------

std::mutex&
core::CommandHandler::listenCommandBuffer(InputBuffer* a_buffer)
{
    const std::lock_guard lock(m_buffers_mutex);
    m_inp_buffers.insert(a_buffer);
    return m_buffers_mutex;
}

void
core::CommandHandler::unlistenCommandBuffer(InputBuffer* a_buffer)
{
    m_inp_buffers.erase(a_buffer);
}

//--------------------------------------------------------------------------------

void
core::CommandHandler::registrateCommand(CommandInfo&& a_info)
{
    std::unique_lock const lock(m_info_mutex);

    std::string name(a_info.name);
    if (m_command_info.count(name))
    {
        THROW("Command %s already exist", name);
    }

    partialCommandsHandler(name, true);
    m_command_info.emplace(std::move(name), std::move(a_info));
}

void
core::CommandHandler::unregistrateCommands(void* a_instance)
{
    std::unique_lock const lock(m_info_mutex);

    for (auto it = m_command_info.begin(); it != m_command_info.end();)
    {
        if (it->second.instance == a_instance)
        {
            partialCommandsHandler(it->first, false);
            it = m_command_info.erase(it);
        }
        else
        {
            ++it;
        }
    }
}

void
core::CommandHandler::rebindCommand(void* a_from, void* a_to)
{
    std::unique_lock const lock(m_info_mutex);
    rebindCommandUnsafe(a_from, a_to);
}

void
core::CommandHandler::rebindCommandUnsafe(void* a_from, void* a_to)
{
    for (auto& [name, info] : m_command_info)
    {
        if (info.instance == a_from)
        {
            info.instance = a_to;
        }
    }
}

void
core::CommandHandler::partialCommandsHandler(std::string_view a_name,
                                             bool a_insert_or_erase)
{
    auto parts = utils::Slicer::copy(a_name, " \n\t");
    parts.pop_back();
    if (parts.empty())
    {
        return;
    }

    std::ranges::reverse(parts);
    std::string subcommand;
    do
    {
        subcommand += std::move(parts.back());
        parts.pop_back();
        if (a_insert_or_erase)
        {
            ++m_partial_commands[subcommand];
        }
        else
        {
            if (m_partial_commands.count(subcommand) == 0)
            {
                THROW("Subcommand %s can't be erased!", subcommand);
            }
            if (!(--m_partial_commands[subcommand]))
            {
                m_partial_commands.erase(subcommand);
            }
        }
        subcommand.push_back(' ');
    } while (!parts.empty());
}

//--------------------------------------------------------------------------------

bool
core::CommandHandler::execIfAvailable() const
{
    std::optional<Command*> cmd_opt;

    std::unique_lock lock(m_buffers_mutex);
    for (auto& cmd_buff : m_inp_buffers)
    {
        cmd_opt = cmd_buff->obtainCommand();
        if (cmd_opt.has_value())
        {
            break;
        }
    }
    lock.unlock();

    if (!cmd_opt.has_value())
    {
        return false;
    }

    auto& cmd = *cmd_opt.value();
    try
    {
        TeeLogger tee(cmd.m_result_buffer);
        std::unique_lock const lock(m_info_mutex);
        processPartialCommand(cmd);
    }
    catch (...)
    {
        cmd.callResultFunc();
    }

    return true;
}

void
core::CommandHandler::processPartialCommand(Command& a_command) const
{
    if (!m_partial_commands.count(a_command.value))
    {
        processCommand(a_command);
        return;
    }

    if (a_command.arguments.empty())
    {
        THROW("Unable to apply command '%s': no suitable command handler - "
              "partial command without postfix",
              a_command.value);
    }

    a_command.addArgToCommand();
    processPartialCommand(a_command);
}

void
core::CommandHandler::processCommand(Command& a_command) const
{
    auto it = m_command_info.find(a_command.value);
    if (m_command_info.end() == it)
    {
        THROW("Unable to apply command '%s': no suitable command handler "
              "associated with the command",
              a_command.value);
    }

    LOG_INFO("Apply command '%s'", a_command.value);
    auto& com_info = it->second;
    com_info.func(a_command, com_info.instance);

    if (!a_command.execResultIsError())
    {
        LOG_INFO("      command '%s' applied successfully", a_command.value);
        KERNEL.storeCommand(a_command);
    }
    a_command.callResultFunc();
}

//--------------------------------------------------------------------------------
// Commands
//--------------------------------------------------------------------------------

// TODO: rewrite

void
core::CommandHandler::help(core::Command& a_command)
{
    LOG_CMD("%s", buildTable().get());
}

void
core::CommandHandler::print() const
{
    getKeyInfo().alignmentRight().setSeparator('|');
    setDefaultSeparator(' ');
    addTableConrainer(m_command_info,
                      std::unordered_set<std::string>{"___internal_test"});
}

void
core::CommandHandler::test(core::Command& a_command)
{
    LOG_CMD("Test successful!");
}

//--------------------------------------------------------------------------------
