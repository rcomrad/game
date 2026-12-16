#include "instance_params.hpp"

gpu::hard::InstanceParams::InstanceParams(
    bool a_mount_glfw,
    std::unique_ptr<DebugCallback>&& a_debug_callback)
    : mount_glfw(true), debug_callback(std::move(a_debug_callback))
{
}
