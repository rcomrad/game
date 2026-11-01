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
    gpu::hard::Instance m_instance;
};

} // namespace kustest
