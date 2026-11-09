#pragma once

#include "kernel/framework/include_me.hpp"

#define REGISTRATE_COMMAND(func, name, desc, args)                             \
    {                                                                          \
        using CurrentClass = std::remove_cvref_t<decltype(*this)>;             \
        KERNEL.registrateCommand(CommandInfo(                                  \
            name, desc, args, this, [](core::Command& a_command, void* a_self) \
            { static_cast<CurrentClass*>(a_self)->##func(a_command); }));      \
    }
