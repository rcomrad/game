#include "instance.hpp"

namespace kustest
{

InstanceFixture::InstanceFixture() : m_instance(m_message_levels)
{
}

gpu::hard::Instance&
InstanceFixture::getInstance()
{
    return m_instance;
}

} // namespace kustest
