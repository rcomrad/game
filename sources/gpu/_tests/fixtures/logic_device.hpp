#pragma once

#include "gpu/logic/device.hpp"

#include "hard_device.hpp"

namespace kustest
{

class LogicDeviceFixture : public HardDeviceFixture
{
protected:
    LogicDeviceFixture();

    gpu::logic::Device& getLogicDevice();

private:
    gpu::logic::Device m_device;
};

} // namespace kustest
