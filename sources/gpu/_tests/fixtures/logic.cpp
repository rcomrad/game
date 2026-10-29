#include "logic.hpp"

namespace kustest
{

LogicFixture::LogicFixture()
    : m_queue(getLogicDevice(), getGraphicFamilyIndex(), 0),
      m_command_pool(getLogicDevice(), getGraphicFamilyIndex())
{
}

gpu::logic::Queue&
LogicFixture::getQueue()
{
    return m_queue;
}

gpu::command::CommandPool&
LogicFixture::getCommandPool()
{
    return m_command_pool;
}

} // namespace kustest
