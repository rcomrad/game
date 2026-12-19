#include <vulkan/vulkan.hpp>

#include "fixtures/logic.hpp"
#include "gpu/pipeline/render_pass.hpp"

namespace kustest
{

TEST_F(LogicFixture, CreatesRenderPassForColorFormat)
{
    EXPECT_NO_THROW(gpu::pipeline::RenderPass render_pass(
        getLogicDevice(), vk::Format::eB8G8R8A8Srgb, false));
}

} // namespace kustest
