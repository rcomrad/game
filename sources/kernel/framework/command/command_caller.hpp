#pragma once

//--------------------------------------------------------------------------------

#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "handler.hpp"

//--------------------------------------------------------------------------------

namespace core
{

// Base for objects that register commands. It owns the list of command names,
// removes them on destruction, and rebinds their stored instance pointers when
// the owner is moved.
//
// A command lambda receives both the command and the object it is executed on:
//
//   registrateBaseCommand("name", "description", "args",
//                         [](Command& a_command, Owner& a_self)
//                         { a_self.onCommand(a_command); });
//
// The instance-specific overload registers a command that is executed on
// another object (for example, the currently selected Device). Such commands
// are not rebound automatically on move; the owner updates them explicitly
// with updateCommandInstance().
template <typename Derived>
class CommandCaller
{
public:
    CommandCaller() = default;

    CommandCaller(CommandCaller&& a_other) noexcept
        : m_commands(std::move(a_other.m_commands))
    {
        a_other.m_commands.clear();
        updateOwnerInstances();
    }

    CommandCaller& operator=(CommandCaller&& a_other) noexcept
    {
        if (this == &a_other)
        {
            return *this;
        }

        // Keep registrations shared with the source: the source still owns
        // them until this assignment takes the list over.
        for (auto const& command : m_commands)
        {
            if (!a_other.hasCommand(command.name))
            {
                CommandHandler::getGlobal().unregistrateCommand(command.name);
            }
        }

        m_commands = std::move(a_other.m_commands);
        a_other.m_commands.clear();
        updateOwnerInstances();
        return *this;
    }

    CommandCaller(const CommandCaller&)            = delete;
    CommandCaller& operator=(const CommandCaller&) = delete;

    ~CommandCaller()
    {
        unregistrateCommands();
    }

protected:
    template <typename Function>
    void registrateBaseCommand(const char* a_name,
                               const char* a_description,
                               const char* a_args,
                               Function&& a_func)
    {
        auto* self = static_cast<Derived*>(this);
        if (CommandHandler::getGlobal().registrateCommand(
                a_name, a_description, a_args, self,
                [func = std::forward<Function>(a_func)](Command& a_command,
                                                        void* a_instance)
                { func(a_command, *static_cast<Derived*>(a_instance)); }))
        {
            m_commands.push_back({a_name, true});
        }
    }

    template <typename Instance, typename Function>
    void registrateBaseCommand(const char* a_name,
                               const char* a_description,
                               const char* a_args,
                               Instance* a_instance,
                               Function&& a_func)
    {
        if (CommandHandler::getGlobal().registrateCommand(
                a_name, a_description, a_args, a_instance,
                [func = std::forward<Function>(a_func)](Command& a_command,
                                                        void* a_instance_ptr)
                { func(a_command, *static_cast<Instance*>(a_instance_ptr)); }))
        {
            m_commands.push_back({a_name, false});
        }
    }

    void updateCommandInstance(std::string_view a_name, void* a_instance)
    {
        CommandHandler::getGlobal().updateCommandInstance(a_name, a_instance);
    }

private:
    struct CommandRecord
    {
        std::string name;
        bool follows_owner;
    };

    std::vector<CommandRecord> m_commands;

    bool hasCommand(std::string_view a_name) const noexcept
    {
        for (auto const& command : m_commands)
        {
            if (command.name == a_name)
            {
                return true;
            }
        }
        return false;
    }

    void updateOwnerInstances() noexcept
    {
        auto* self = static_cast<Derived*>(this);
        for (auto const& command : m_commands)
        {
            if (command.follows_owner)
            {
                CommandHandler::getGlobal().updateCommandInstance(command.name,
                                                                  self);
            }
        }
    }

    void unregistrateCommands() noexcept
    {
        for (auto const& command : m_commands)
        {
            CommandHandler::getGlobal().unregistrateCommand(command.name);
        }
        m_commands.clear();
    }
};

} // namespace core

//--------------------------------------------------------------------------------
