#include "instance.hpp"

#include "gpu/hardware/level_matcher.hpp"

#include "instance_params.hpp"

namespace kustest
{

InstanceFixture::InstanceFixture() : m_instance(TestInstanceParams(*this))
{
}

gpu::hard::Instance&
InstanceFixture::getInstance()
{
    return m_instance;
}

} // namespace kustest
