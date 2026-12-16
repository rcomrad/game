#pragma once

#include <memory>

#include "debug_callback.hpp"

namespace gpu::hard
{

struct InstanceParams
{
    bool mount_glfw;
    std::unique_ptr<DebugCallback> debug_callback;

    InstanceParams(bool a_mount_glfw = true,
                   std::unique_ptr<DebugCallback>&& a_debug_callback =
                       std::make_unique<DebugCallback>());
};

} // namespace gpu::hard
