
#pragma once

#include <atomic>
#include <concepts>
#include <cstdint>
#include <thread>

template <std::unsigned_integral Counter = std::uint8_t>
    requires(!std::same_as<Counter, bool>)
class RWLock
{
    std::atomic<Counter> readers_{0};
    std::atomic<bool> writing_{false};

public:
    void lock_shared() noexcept
    {
        while (true)
        {
            readers_.fetch_add(1);

            if (!writing_.load()) [[likely]]
            {
                return;
            }

            readers_.fetch_sub(1, std::memory_order_release);
            writing_.wait(true, std::memory_order_acquire);
        }
    }

    void unlock_shared() noexcept
    {
        readers_.fetch_sub(1, std::memory_order_release);
    }

    void lock() noexcept
    {
        while (writing_.exchange(true))
        {
            writing_.wait(true, std::memory_order_acquire);
        }

        while (readers_.load())
        {
            std::this_thread::yield();
        }
    }

    void unlock() noexcept
    {
        writing_.store(false, std::memory_order_release);
        writing_.notify_all();
    }
};

using RWLockBase = RWLock<>;
