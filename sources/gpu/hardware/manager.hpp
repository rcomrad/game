#pragma once

#include "kernel/framework/command/command_caller.hpp"
#include "kernel/framework/command/include_me.hpp"
#include "kernel/utility/macroses/holy_trinity.hpp"

#include <deque>

#include "device.hpp"
#include "instance.hpp"

namespace gpu::hard
{

class Manager : public core::CommandCallerManager
{
public:
    Manager(InstanceParams&& a_params);
    HOLY_TRINITY_ONLY_MOVE(Manager);

    Instance& getInstance();
    Device& getDevice();

private:
    Instance m_instance;
    std::deque<Device> m_devices;
    int m_selected_device;

    void printDeviceInfo(core::Command& a_command);
    void setDevice(core::Command& a_command);
};

} // namespace gpu::hard
