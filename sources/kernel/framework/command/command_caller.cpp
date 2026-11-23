#include "command_caller.hpp"

#include "kernel/framework/include_me.hpp"

core::CommandCallerManager::~CommandCallerManager()
{
    KERNEL.unregistrateCommands(this);
}

core::CommandCallerManager::CommandCallerManager(CommandCallerManager&& a_other)
{
    KERNEL.rebindCommand(&a_other, this);
}

core::CommandCallerManager&
core::CommandCallerManager::operator=(CommandCallerManager&& a_other)
{
    KERNEL.rebindCommand(&a_other, this);
    return *this;
}
