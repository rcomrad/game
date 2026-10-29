#include "fixtures/logic.hpp"

namespace kustest
{

class EngineTest : public LogicFixture
{
};

TEST_F(EngineTest, smoke)
{
    EXPECT_FALSE(getInstance().getPhysicalDevices().empty());
    EXPECT_FALSE(getHardDevice().getName().empty());
}

} // namespace kustest
