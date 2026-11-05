#pragma once

#include "kernel/framework/command/include_me.hpp"

#include <cstddef>
#include <deque>

#include "device.hpp"
#include "instance.hpp"

namespace gpu::hard
{

class Manager : public core::CommandCaller<Manager>
{
public:
    Manager();
    Manager(Manager&& a_other) noexcept;
    Manager& operator=(Manager&& a_other) noexcept;

    Manager(const Manager&)            = delete;
    Manager& operator=(const Manager&) = delete;

    Instance& getInstance();
    Device& getDevice();

private:
    Instance m_instance;
    std::deque<Device> m_devices;
    std::size_t m_selected_device = 0;

    void registrateCommands();
    void updateSelectedDeviceCommand();

    void printDeviceInfo(core::Command& a_command);
    void setDevice(core::Command& a_command);
};

} // namespace gpu::hard
