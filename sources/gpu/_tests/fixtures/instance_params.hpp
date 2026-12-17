#pragma once

#include "gpu/hardware/instance_params.hpp"

namespace kustest
{

class CommandsFixture;

struct TestInstanceParams : gpu::hard::InstanceParams
{
    TestInstanceParams(CommandsFixture& a_com_fixt);
};

} // namespace kustest
