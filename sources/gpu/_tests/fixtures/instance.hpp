#pragma once

#include "kernel/tester/commands_fixture.hpp"
#include <vulkan/vulkan.hpp>

#include "gpu/hardware/instance.hpp"
#include "gpu/hardware/instance_params.hpp"

namespace kustest
{

struct TestInstanceParams : gpu::hard::InstanceParams
{
    TestInstanceParams(CommandsFixture& a_com_fixt);
};

class InstanceFixture : public CommandsFixture
{
protected:
    InstanceFixture();

    gpu::hard::Instance& getInstance();

private:
    gpu::hard::Instance m_instance;
};

} // namespace kustest
