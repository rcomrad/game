#include "instance_params.hpp"

#include "kernel/tester/commands_fixture.hpp"

namespace kustest
{

kustest::TestInstanceParams::TestInstanceParams(CommandsFixture& a_com_fixt)
    : InstanceParams()
{
    this->mount_glfw = false;
}

} // namespace kustest
