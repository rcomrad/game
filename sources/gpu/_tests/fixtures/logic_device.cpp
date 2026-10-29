#include "logic_device.hpp"

namespace kustest
{

LogicDeviceFixture::LogicDeviceFixture() : m_device(getHardDevice(), getGraphicFamilyIndex())
{
}

gpu::logic::Device&
LogicDeviceFixture::getLogicDevice()
{
    return m_device;
}

} // namespace kustest
