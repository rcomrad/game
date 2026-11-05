#include "manager.hpp"

#include "kernel/framework/include_me.hpp"

gpu::hard::Manager::Manager()
    : m_command_context(std::make_unique<CommandContext>(this))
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
    : m_command_context(std::move(a_other.m_command_context)),
      m_instance(std::move(a_other.m_instance)),
      m_devices(std::move(a_other.m_devices))
{
    if (m_command_context)
    {
        m_command_context->self = this;
    }
}

gpu::hard::Manager&
gpu::hard::Manager::operator=(Manager&& a_other) noexcept
{
    if (this == &a_other)
    {
        return *this;
    }

    unregistrateCommands();

    m_command_context = std::move(a_other.m_command_context);
    m_instance        = std::move(a_other.m_instance);
    m_devices         = std::move(a_other.m_devices);

    if (m_command_context)
    {
        m_command_context->self = this;
    }

    return *this;
}

gpu::hard::Manager::~Manager()
{
    unregistrateCommands();
}

void
gpu::hard::Manager::registrateCommands()
{
    auto* context = m_command_context.get();

    KERNEL.registrateCommand("eng.hard.show_dev",
                             "Prints available graphical devices.", "",
                             [context](core::Command& a_command)
                             { context->self->printDeviceInfo(a_command); });

    KERNEL.registrateCommand("eng.hard.set_dev",
                             "Sets physical device for commands to use.",
                             "device_id", [context](core::Command& a_command)
                             { context->self->setDevice(a_command); });
}

void
gpu::hard::Manager::unregistrateCommands()
{
    if (!m_command_context)
    {
        return;
    }

    KERNEL.unregistrateCommand("eng.hard.show_dev");
    KERNEL.unregistrateCommand("eng.hard.set_dev");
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

    LOG_CMD("Successfully selected device #%d for command usage", num);
}
