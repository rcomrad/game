#pragma once

#include "kernel/framework/command/include_me.hpp"

#include <deque>
#include <memory>

#include "device.hpp"
#include "instance.hpp"

namespace gpu::hard
{

class Manager
{
public:
    Manager();
    Manager(Manager&& a_other) noexcept;
    Manager& operator=(Manager&& a_other) noexcept;
    ~Manager();

    Manager(const Manager&)            = delete;
    Manager& operator=(const Manager&) = delete;

    Instance& getInstance();
    Device& getDevice();

private:
    struct CommandContext
    {
        explicit CommandContext(Manager* a_self) noexcept : self(a_self)
        {
        }

        Manager* self;
    };

    // Stable address: commands registered below capture this object, so
    // moving Manager must not invalidate their target.
    std::unique_ptr<CommandContext> m_command_context;

    Instance m_instance;
    std::deque<Device> m_devices;

    void registrateCommands();
    void unregistrateCommands();

    void printDeviceInfo(core::Command& a_command);
    void setDevice(core::Command& a_command);
};

} // namespace gpu::hard
