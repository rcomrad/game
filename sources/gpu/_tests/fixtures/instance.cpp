#include "instance.hpp"

#include "gpu/hardware/level_matcher.hpp"

namespace kustest
{

InstanceFixture::InstanceFixture()
    : m_instance(gpu::hard::LevelMatcher::testRules())
{
}

gpu::hard::Instance&
InstanceFixture::getInstance()
{
    return m_instance;
}

} // namespace kustest
