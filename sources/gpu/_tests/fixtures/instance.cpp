#include "instance.hpp"

#include "gpu/hardware/level_matcher.hpp"

namespace kustest
{

InstanceFixture::InstanceFixture()
{
    execCommand("vulkan msglvl __default_for_test");
    m_instance.create();
}

gpu::hard::Instance&
InstanceFixture::getInstance()
{
    return m_instance;
}

} // namespace kustest
