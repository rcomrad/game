#include "instance.hpp"

namespace kustest
{

InstanceFixture::InstanceFixture()
{
    execCommand("vulkan msglvl default");
}

gpu::hard::Instance&
InstanceFixture::getInstance()
{
    return m_instance;
}

} // namespace kustest
