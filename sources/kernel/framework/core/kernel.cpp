#include "kernel.hpp"

//--------------------------------------------------------------------------------

utils::LifecycleManager<core::Kernel> core::Kernel::m_self_ptr;

void
core::Kernel::create()
{
    m_self_ptr.create();
}

void
core::Kernel::destroy() noexcept
{
    m_self_ptr.destroy();
}

bool
core::Kernel::isCreated() noexcept
{
    return m_self_ptr.hasValue();
}

core::Kernel&
core::Kernel::getInstance() noexcept
{
    return m_self_ptr.obj;
}

//--------------------------------------------------------------------------------
