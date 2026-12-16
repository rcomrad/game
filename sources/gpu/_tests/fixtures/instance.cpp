#include "instance.hpp"

#include "gpu/hardware/level_matcher.hpp"

namespace kustest
{

kustest::TestInstanceParams::TestInstanceParams(CommandsFixture& a_com_fixt)
    : InstanceParams()
{
    this->mount_glfw = false;
    a_com_fixt.execCommand("vulkan msglvl __default_for_test");
}

InstanceFixture::InstanceFixture() : m_instance(TestInstanceParams(*this))
{
}

gpu::hard::Instance&
InstanceFixture::getInstance()
{
    return m_instance;
}

} // namespace kustest
