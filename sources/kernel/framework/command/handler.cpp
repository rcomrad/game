#include "handler.hpp"

//--------------------------------------------------------------------------------

#include "kernel/framework/core/kernel.hpp"
#include "kernel/framework/logger/include_me.hpp"
#include "kernel/utility/string/slicer.hpp"

#include <memory>
#include <utility>

#include "state_storage.hpp"

//--------------------------------------------------------------------------------

core::CommandHandler::CommandInfo::CommandInfo(const char* a_desc,
                                               const char* a_args,
                                               void* a_instance,
                                               CommandFunc a_func)
    : desc(a_desc), args(a_args), instance(a_instance), func(std::move(a_func))
{
}

void
core::CommandHandler::CommandInfo::print() const
{
    auto& arg_cell =
        addCell(args).alignmentLeft().addPrefix("Args: ").setDefault(
            "/* no args */");
    addSubline();
    addCell(arg_cell, desc).alignmentLeft();
    addSubline();
    noHead();
}

//--------------------------------------------------------------------------------

core::CommandHandler::CommandHandler()
{
}

core::CommandHandler&
core::CommandHandler::getGlobal() noexcept
{
    return KERNEL;
}

void
core::CommandHandler::init()
{
    registrateCommand(
        "help", "Displays a list of all available commands.", "", this,
        [](Command& a_command, void* a_instance)
        { static_cast<CommandHandler*>(a_instance)->help(a_command); });
    registrateCommand(
        "___internal_test",
        "This command is used in unit tests. Don't use it. It's meaningless.",
        "", this, [](Command& a_command, void* a_instance)
        { static_cast<CommandHandler*>(a_instance)->test(a_command); });
}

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

bool
core::CommandHandler::registrateCommand(const char* a_name,
                                        const char* a_description,
                                        const char* a_args,
                                        void* a_instance,
                                        CommandFunc a_func)
{
    auto [it, inserted] = m_command_info.try_emplace(
        a_name, a_description, a_args, a_instance, std::move(a_func));
    if (inserted)
    {
        addPartialCommands(it->first);
    }
    return inserted;
}

void
core::CommandHandler::unregistrateCommand(std::string_view a_name)
{
    for (auto it = m_command_info.begin(); it != m_command_info.end(); ++it)
    {
        if (std::string_view(it->first) != a_name)
        {
            continue;
        }

        m_command_info.erase(it);
        rebuildPartialCommands();
        return;
    }
}

bool
core::CommandHandler::updateCommandInstance(std::string_view a_name,
                                            void* a_instance) noexcept
{
    for (auto& [name, info] : m_command_info)
    {
        if (std::string_view(name) != a_name)
        {
            continue;
        }

        info.instance = a_instance;
        return true;
    }

    return false;
}

//--------------------------------------------------------------------------------

void
core::CommandHandler::addPartialCommands(std::string_view a_name)
{
    auto parts = utils::Slicer::copy(a_name, " \n\t");

    std::string prefix;
    std::size_t i = 0;
    while (i + 1 < parts.size())
    {
        if (!prefix.empty())
        {
            prefix.push_back(' ');
        }
        prefix += parts[i++];
        m_partial_commands.insert(prefix);
    }
}

void
core::CommandHandler::rebuildPartialCommands()
{
    m_partial_commands.clear();
    for (auto const& entry : m_command_info)
    {
        addPartialCommands(entry.first);
    }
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
    processCommand(*cmd_opt.value());
    return true;
}

void
core::CommandHandler::processCommand(Command& a_command) const
{
    TeeLogger tee(a_command.m_result_buffer);

    auto it = m_command_info.find(a_command.value);

    if (it != m_command_info.end())
    {
        LOG_INFO("Apply command '%s'", a_command.value);

        auto& com_info = it->second;
        if (!com_info.func || com_info.instance == nullptr)
        {
            LOG_ERROR("Unable to apply command '%s': there is no handler "
                      "associated with the command",
                      a_command.value);
        }
        else
        {
            com_info.func(a_command, com_info.instance);

            if (!a_command.execResultIsError())
            {
                KERNEL.storeCommand(a_command);
                LOG_INFO("      command '%s' applied successfully",
                         a_command.value);
            }
        }
    }
    else if (m_partial_commands.count(a_command.value) &&
             !a_command.arguments.empty())
    {
        a_command.addArgToCommand();
        processCommand(a_command);
        return;
    }
    else
    {
        LOG_ERROR("Unable to apply command '%s': no suitable command handler",
                  a_command.value);
    }

    a_command.callResultFunc();
}

//--------------------------------------------------------------------------------
// Help command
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

//--------------------------------------------------------------------------------
// Test command
//--------------------------------------------------------------------------------

void
core::CommandHandler::test(core::Command& a_command)
{
    LOG_CMD("Test successful!");
}

//--------------------------------------------------------------------------------
