#include "kernel/tester/commands_fixture.hpp"

#include <memory>
#include <string>

#include "gpu/hardware/manager.hpp"

namespace kustest
{

class ManagerTest : public CommandsFixture
{
protected:
    gpu::hard::Manager& getManager()
    {
        return *m_manager;
    }

    std::unique_ptr<gpu::hard::Manager> m_manager =
        std::make_unique<gpu::hard::Manager>();
};

TEST_F(ManagerTest, DeviceCommandIsRegistered)
{
    auto result = execCommand(gpu::hard::Device::CMD_DEV_PROPERTY_NAME);

    EXPECT_FALSE(result.empty());
    EXPECT_NE(result.find("Queue count:"), std::string::npos);
}

TEST_F(ManagerTest, SetDeviceRetargetsDeviceCommand)
{
    auto device_count = getManager().getInstance().getPhysicalDevices().size();
    ASSERT_GE(device_count, 1u);

    EXPECT_EQ(execCommand("eng.hard.set_dev 0"),
              "Successfully selected device #0 for command usage");
    EXPECT_FALSE(execCommand(gpu::hard::Device::CMD_DEV_PROPERTY_NAME).empty());

    if (device_count > 1)
    {
        EXPECT_EQ(execCommand("eng.hard.set_dev 1"),
                  "Successfully selected device #1 for command usage");
        EXPECT_FALSE(
            execCommand(gpu::hard::Device::CMD_DEV_PROPERTY_NAME).empty());
    }
}

TEST_F(ManagerTest, MoveRebindsManagerCommands)
{
    auto moved = std::make_unique<gpu::hard::Manager>(std::move(*m_manager));
    m_manager.reset();

    EXPECT_EQ(execCommand("eng.hard.set_dev 0"),
              "Successfully selected device #0 for command usage");
    EXPECT_FALSE(execCommand("eng.hard.show_dev").empty());
    EXPECT_FALSE(execCommand(gpu::hard::Device::CMD_DEV_PROPERTY_NAME).empty());
}

} // namespace kustest
