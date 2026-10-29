#pragma once

#include "gpu/hardware/device.hpp"

#include "instance.hpp"

namespace kustest
{

class HardDeviceFixture : public InstanceFixture
{
protected:
    HardDeviceFixture();

    gpu::hard::Device& getHardDevice();
    gpu::type::FamilyIndex getGraphicFamilyIndex();

private:
    gpu::hard::Device m_device;
};

} // namespace kustest
