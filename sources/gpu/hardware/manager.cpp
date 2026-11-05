#include "manager.hpp"

#include "kernel/framework/include_me.hpp"

gpu::hard::Manager::Manager()
{
    SCOPED_TRACE_INIT("hardware devices");

    m_instance.create();
    auto vk_devices = m_instance.getPhysicalDevices();
    for (auto& device : vk_devices)
    {
        m_devices.emplace_back(device);
    }

    registrateCommands();
}

gpu::hard::Manager::Manager(Manager&& a_other) noexcept
    : CommandCaller<Manager>(std::move(a_other)),
      m_instance(std::move(a_other.m_instance)),
      m_devices(std::move(a_other.m_devices)),
      m_selected_device(a_other.m_selected_device)
{
    updateSelectedDeviceCommand();
}

gpu::hard::Manager&
gpu::hard::Manager::operator=(Manager&& a_other) noexcept
{
    if (this == &a_other)
    {
        return *this;
    }

    CommandCaller<Manager>::operator=(std::move(a_other));

    m_instance        = std::move(a_other.m_instance);
    m_devices         = std::move(a_other.m_devices);
    m_selected_device = a_other.m_selected_device;

    updateSelectedDeviceCommand();
    return *this;
}

void
gpu::hard::Manager::registrateCommands()
{
    registrateBaseCommand("eng.hard.show_dev",
                          "Prints available graphical devices.", "",
                          [](core::Command& a_command, Manager& a_self)
                          { a_self.printDeviceInfo(a_command); });

    registrateBaseCommand(
        "eng.hard.set_dev", "Sets physical device for commands to use.",
        "device_id", [](core::Command& a_command, Manager& a_self)
        { a_self.setDevice(a_command); });

    if (!m_devices.empty())
    {
        registrateBaseCommand(Device::CMD_DEV_PROPERTY_NAME,
                              "Prints properties of selected graphics device.",
                              "", &m_devices.at(m_selected_device),
                              [](core::Command& a_command, Device& a_self)
                              { a_self.printFamilyProperty(a_command); });
    }
}

void
gpu::hard::Manager::updateSelectedDeviceCommand()
{
    if (!m_devices.empty())
    {
        updateCommandInstance(Device::CMD_DEV_PROPERTY_NAME,
                              &m_devices.at(m_selected_device));
    }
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
    if (!a_command.noVars().noArgs())
    {
        return;
    }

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
    if (!a_command.noVars().argCount(1))
    {
        return;
    }

    int num = a_command.getArgumentAsNumber(0);
    if (num < 0 || num >= static_cast<int>(m_devices.size()))
    {
        LOG_ERROR("Bad device id: %d", num);
        return;
    }

    m_selected_device = static_cast<std::size_t>(num);
    updateSelectedDeviceCommand();

    LOG_CMD("Successfully selected device #%d for command usage", num);
}
