#include "logic_device.hpp"

namespace kustest
{

LogicDeviceFixture::LogicDeviceFixture()
    : m_device(getHardDevice(), getGraphicFamilyIndex(), false)
{
}

gpu::logic::Device&
LogicDeviceFixture::getLogicDevice()
{
    return m_device;
}

} // namespace kustest
