#include "command_caller.hpp"

#include "kernel/framework/include_me.hpp"

core::CommandCallerManager::CommandCallerManager(CommandCaller&& a_other)
{
    KERNEL.rebindCommand(&a_other, this);
}

core::CommandCallerManager&
core::CommandCallerManager::operator=(CommandCaller&& a_other);
{
    KERNEL.rebindCommand(&a_other, this);
    return this;
}

core::CommandCallerManager::~CommandCallerManager()
{
    KERNEL.unregistrateCommands(this);
}
