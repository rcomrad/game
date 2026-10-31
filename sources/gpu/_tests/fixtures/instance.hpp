#pragma once

#include "kernel/tester/fixture.hpp"
#include <vulkan/vulkan.hpp>

#include "gpu/hardware/instance.hpp"

namespace kustest
{

class InstanceFixture : public Fixture
{
protected:
    gpu::hard::Instance& getInstance();

private:
    // Constructed before m_instance, so the rules are already active while
    // vkCreateInstance() emits its messages.
    struct MessageLevels
    {
        MessageLevels();
    };

    MessageLevels m_message_levels;
    gpu::hard::Instance m_instance;
};

} // namespace kustest
