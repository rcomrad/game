#pragma once

#include "gpu/command/command_pool.hpp"
#include "gpu/logic/queue.hpp"

#include "logic_device.hpp"

namespace kustest
{

class LogicFixture : public LogicDeviceFixture
{
protected:
    LogicFixture();

    gpu::logic::Queue& getQueue();
    gpu::command::CommandPool& getCommandPool();

    vk::UniqueImage createTransferImage(uint32_t a_width, uint32_t a_height);

private:
    gpu::logic::Queue m_queue;
    gpu::command::CommandPool m_command_pool;
};

} // namespace kustest
