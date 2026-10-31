#include "instance.hpp"

namespace kustest
{

InstanceFixture::MessageLevels::MessageLevels()
{
    // Tests bind exactly the amount of memory reported by Vulkan on purpose:
    // padding the allocation would make the tests pass while silently using
    // more memory than the code under test really needs. The validation
    // layer only reports this as a performance warning, so lower its level
    // for tests and keep the warning intact for the production code.
    gpu::hard::DebugCallback::setMessageLevel(
        "should be sub-allocated from larger memory blocks",
        core::LogLevel::INFO);

    // Third-party implicit layers installed on the machine (screen capture
    // tools, overlays, ...) may be older than the requested Vulkan version.
    // They are not part of the project and cannot be fixed here, so keep
    // their version notices out of the warning stream.
    gpu::hard::DebugCallback::setMessageLevel(
        "which is older than the application specified API version",
        core::LogLevel::INFO);
}

gpu::hard::Instance&
InstanceFixture::getInstance()
{
    return m_instance;
}

} // namespace kustest
