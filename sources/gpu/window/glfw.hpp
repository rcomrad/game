#pragma once

#include <string>
#include <vector>

namespace gpu::window
{

class GLFW
{
public:
    GLFW() = delete;

    static void init();
    static std::vector<char const*> getExtensions();

private:
    static std::string getError();
};

}; // namespace gpu::window
