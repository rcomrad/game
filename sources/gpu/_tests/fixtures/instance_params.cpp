#include "instance_params.hpp"

#include "kernel/tester/commands_fixture.hpp"

namespace kustest
{

kustest::TestInstanceParams::TestInstanceParams(CommandsFixture& a_com_fixt)
    : InstanceParams()
{
    this->mount_glfw = false;
    a_com_fixt.execCommand("vulkan msglvl __default_for_test");
}

} // namespace kustest
