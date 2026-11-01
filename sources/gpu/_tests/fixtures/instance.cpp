#include "instance.hpp"

namespace kustest
{

InstanceFixture::InstanceFixture()
{
}

gpu::hard::Instance&
InstanceFixture::getInstance()
{
    return m_instance;
}

} // namespace kustest
