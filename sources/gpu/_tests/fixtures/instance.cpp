#include "instance.hpp"

#include "gpu/hardware/level_matcher.hpp"

namespace kustest
{

InstanceFixture::InstanceFixture() : m_instance(false)
{
    execCommand("vulkan msglvl __default_for_test");
}

gpu::hard::Instance&
InstanceFixture::getInstance()
{
    return m_instance;
}

} // namespace kustest
