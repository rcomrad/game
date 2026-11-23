#pragma once

#include "kernel/framework/command/command_info.hpp"
#include "kernel/framework/include_me.hpp"

#define REGISTRATE_COMMAND(func, name, desc, ...)                       \
    {                                                                   \
        using CurrentClass = std::remove_cvref_t<decltype(*this)>;      \
        KERNEL.registrateCommand(core::CommandInfo(                     \
            name, desc, __VA_ARGS__ "", this,                           \
            [](core::Command& a_command, void* a_self)                  \
            { static_cast<CurrentClass*>(a_self)->func(a_command); })); \
    }
