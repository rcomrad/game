#pragma once

#include "kernel/tester/commands_fixture.hpp"
#include <vulkan/vulkan.hpp>

#include "gpu/hardware/instance.hpp"


namespace kustest
{

class InstanceFixture : public CommandsFixture
{
protected:
    InstanceFixture();

    gpu::hard::Instance& getInstance();

private:
    gpu::hard::Instance m_instance;
};

} // namespace kustest
