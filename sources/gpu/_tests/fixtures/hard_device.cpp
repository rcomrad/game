#include "hard_device.hpp"

namespace kustest
{

HardDeviceFixture::HardDeviceFixture()
    : m_device(getInstance().getPhysicalDevices().front())
{
}

gpu::hard::Device&
HardDeviceFixture::getHardDevice()
{
    return m_device;
}

gpu::type::FamilyIndex
HardDeviceFixture::getGraphicFamilyIndex()
{
    auto families = m_device.getQueueFamilyProperties();
    for (uint32_t i = 0; i < families.size(); ++i)
    {
        if (families[i].queueCount > 0 &&
            (families[i].queueFlags & vk::QueueFlagBits::eGraphics))
        {
            return i;
        }
    }
    THROW("No graphic family index found");
}

} // namespace kustest
