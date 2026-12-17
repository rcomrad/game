#include "manager.hpp"

#include "kernel/framework/command/registrate_command.hpp"
#include "kernel/framework/include_me.hpp"

#include "instance_params.hpp"

gpu::hard::Manager::Manager(InstanceParams&& a_params)
    : m_instance(std::move(a_params))
{
    SCOPED_TRACE_INIT("hardware devices");

    REGISTRATE_COMMAND(printDeviceInfo, "eng hard listdev",
                       "Prints available graphical devices.");
    REGISTRATE_COMMAND(setDevice, "eng hard selectdev",
                       "Sets physical device for commands to use.",
                       "device_id");

    auto vk_devices = m_instance.getPhysicalDevices();
    for (auto& device : vk_devices)
    {
        m_devices.emplace_back(device);
    }

    if (m_devices.empty())
    {
        THROW("No harsware device found!");
    }
    m_devices.front().registrateCommand();
    m_selected_device = 0;
}

gpu::hard::Instance&
gpu::hard::Manager::getInstance()
{
    return m_instance;
}

gpu::hard::Device&
gpu::hard::Manager::getDevice()
{
    return m_devices.at(0);
}

void
gpu::hard::Manager::printDeviceInfo(core::Command& a_command)
{
    a_command.noVars().noArgs();

    std::string result;
    for (auto& device : m_devices)
    {
        result += device.getName();
        result.push_back('\n');
    }

    LOG_CMD("%s", result);
}

void
gpu::hard::Manager::setDevice(core::Command& a_command)
{
    a_command.noVars().argCount(1);

    int num = a_command.getArgumentAsNumber(0);
    if (num < 0 || num >= m_devices.size())
    {
        LOG_ERROR("Bad device id: %d", num);
        return;
    }

    KERNEL.rebindCommandUnsafe(&m_devices[m_selected_device], &m_devices[num]);
    m_selected_device = num;
    LOG_CMD("Successfully selected device #%d for command usage", num);
}
