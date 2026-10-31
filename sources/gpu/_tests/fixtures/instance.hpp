#pragma once

#include "kernel/tester/fixture.hpp"
#include <vulkan/vulkan.hpp>

#include <vector>

#include "gpu/hardware/instance.hpp"

namespace kustest
{

class InstanceFixture : public Fixture
{
protected:
    InstanceFixture();

    gpu::hard::Instance& getInstance();

private:
    std::vector<gpu::hard::DebugCallback::MessageLevelRule> m_message_levels{
        // Tests bind exactly the amount of memory reported by Vulkan on
        // purpose: padding the allocation would make the tests pass while
        // silently using more memory than the code under test really needs.
        // Keep the performance warning for the production code.
        {"BestPractices-vkBindBufferMemory-small-dedicated-allocation",
         core::LogLevel::INFO},
        {"BestPractices-vkBindImageMemory-small-dedicated-allocation",
         core::LogLevel::INFO},

        // Third-party implicit layers installed on the machine (screen
        // capture tools, overlays, ...) may be older than the requested
        // Vulkan version. They are not part of the project and cannot be
        // fixed here. Errors with the same id name keep their level.
        {"Loader Message", core::LogLevel::INFO},
    };

    // Constructed after m_message_levels, so the rules are already active
    // while vkCreateInstance() emits its messages.
    gpu::hard::Instance m_instance;
};

} // namespace kustest
