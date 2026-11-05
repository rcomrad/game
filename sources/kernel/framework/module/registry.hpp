#pragma once

//--------------------------------------------------------------------------------

#include "kernel/framework/command/command_caller.hpp"
#include "kernel/framework/logger/include_me.hpp"

#include <atomic>
#include <memory>
#include <ranges>
#include <vector>

#include "module.hpp"

//--------------------------------------------------------------------------------

namespace core
{

class ModuleRegistry : public CommandCaller<ModuleRegistry>, public TablePrinter
{
public:
    ModuleRegistry() noexcept;
    ~ModuleRegistry() = default;

    template <typename ModuleT>
    ModuleT& getModuleRef(std::string_view a_name)
    {
        auto it = std::ranges::find_if(m_modules,
                                       [&a_name](std::unique_ptr<Module>& a_ptr)
                                       { return a_ptr->getName() == a_name; });
        if (it == m_modules.end())
        {
            THROW("No such module");
        }
        return *static_cast<ModuleT*>(it->get());
    }

    void startModule(const std::string& a_name);

protected:
    void init();
    bool makeModulesTick();
    void terminateModules();

private:
    std::atomic<int> m_alive_count;
    std::vector<std::unique_ptr<Module>> m_modules;

    void modAdd(core::Command& a_command);
    void modList(core::Command& a_command);
    void modInfo(core::Command& a_command);
    void modAll(core::Command& a_command);
    void modActiveCount(core::Command& a_command);

    void print() const final;
};

} // namespace core

//--------------------------------------------------------------------------------
