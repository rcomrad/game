#include "glfw.hpp"

#include "kernel/framework/logger/basic/exception.hpp"
#include <GLFW/glfw3.h>

#include <format>

void
gpu::window::GLFW::init()
{
    if (!glfwInit())
    {
        const char* error = nullptr;
        const int code    = glfwGetError(&error);

        THROW("Failed to init GLFW: %s", getError());
    }

    if (!glfwVulkanSupported())
    {
        const char* error = nullptr;
        const int code    = glfwGetError(&error);

        THROW("Vulkan for GLFW is unavailable: %s", getError());
    }
}

std::vector<char const*>
gpu::window::GLFW::getExtensions()
{
    uint32_t ext_count;
    const char** glfw_extensions =
        glfwGetRequiredInstanceExtensions(&ext_count);

    if (!glfw_extensions || ext_count == 0)
    {
        const char* error = nullptr;
        const int code    = glfwGetError(&error);

        THROW("Failed to get Vulkan surface extensions from GLFW: %s",
              getError());
    }

    return std::vector<const char*>(glfw_extensions,
                                    glfw_extensions + ext_count);
}

std::string
gpu::window::GLFW::getError()
{
    char const* error = nullptr;
    int const code    = glfwGetError(&error);

    return error ? std::format("{} (0x{:08X})", error,
                               static_cast<unsigned>(code))
                 : "Unknown GLFW error";
}
