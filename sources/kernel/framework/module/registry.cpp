#include "registry.hpp"

//--------------------------------------------------------------------------------

#include "kernel/framework/command/command.hpp"
#include "kernel/framework/command/registrate_command.hpp"
#include "kernel/framework/command/state_storage.hpp"
#include "kernel/framework/core/kernel.hpp"
#include "kernel/framework/logger/include_me.hpp"

#include "constructor.hpp"
#include "module.hpp"
#include "thread_module.hpp"

//--------------------------------------------------------------------------------

core::ModuleRegistry::ModuleRegistry() noexcept : m_alive_count(0)
{
    REGISTRATE_COMMAND(modAdd, "mod add",
                       "Creates a module with the specified name.",
                       "[module_name]...");
    REGISTRATE_COMMAND(
        modList, "mod list",
        "Displays a list of all available modules and their current status.");
    REGISTRATE_COMMAND(modInfo, "mod info",
                       "Displays the state history for the specified module.",
                       "module_name");
    REGISTRATE_COMMAND(modAll, "mod all", "Displays all registered modules.");
    REGISTRATE_COMMAND(modActiveCount, "mod activecnt",
                       "Displays the number of currently active modules.");

    KERNEL.listenCommand("mod add", StateStorage::StateType::MERGE_ARGS);
}

// void
// core::ModuleRegistry::init()
// {
//     REGISTRATE_COMMAND(modAdd, "mod add",
//                        "Creates a module with the specified name.",
//                        "[module_name]...");
//     REGISTRATE_COMMAND(
//         modList, "mod list",
//         "Displays a list of all available modules and their current status.");
//     REGISTRATE_COMMAND(modInfo, "mod info",
//                        "Displays the state history for the specified module.",
//                        "module_name");
//     REGISTRATE_COMMAND(modAll, "mod all", "Displays all registered modules.");
//     REGISTRATE_COMMAND(modActiveCount, "mod activecnt",
//                        "Displays the number of currently active modules.");

//     KERNEL.listenCommand("mod add", StateStorage::StateType::MERGE_ARGS);
// }

//--------------------------------------------------------------------------------

void
core::ModuleRegistry::startModule(const std::string& a_name)
{
    auto module_ptr = ModuleConstructor::getInstance().construct(a_name);
    if (module_ptr == nullptr)
    {
        THROW("Unable to construct \'%s\' module", a_name);
    }
    else
    {
        m_modules.emplace_back(std::move(module_ptr));
    }
}

//--------------------------------------------------------------------------------

bool
core::ModuleRegistry::makeModulesTick()
{
    int result = 0;
    for (int i = 0; i < m_modules.size(); ++i) // m_modules can be changed
    {
        result += m_modules[i]->execute() ? 1 : 0;
        auto thread_ptr = dynamic_cast<ThreadModule*>(m_modules[i].get());
        if (thread_ptr && thread_ptr->isRunning())
        {
            result += 1;
        }
    }
    return static_cast<bool>(m_alive_count = result);
}

void
core::ModuleRegistry::terminateModules()
{
    int cnt = 1;
    while (cnt)
    {
        cnt = 0;
        for (auto& i : m_modules)
        {
            i->close();
            cnt += i->execute() ? 1 : 0;
        }
    }
}

//--------------------------------------------------------------------------------

void
core::ModuleRegistry::modAdd(core::Command& a_command)
{
    a_command.noVars();

    std::string suc_mosules;

    // TODO: empty?
    bool many = false;
    for (const auto& name : a_command.arguments)
    {
        auto module_ptr = ModuleConstructor::getInstance().construct(name);
        if (module_ptr == nullptr)
        {
            LOG_ERROR("Unable to construct \'%s\' module", name);
        }
        else
        {
            m_modules.emplace_back(std::move(module_ptr));
            if (!suc_mosules.empty())
            {
                suc_mosules += ", ";
                many = true;
            }
            suc_mosules.push_back('\'');
            suc_mosules += name;
            suc_mosules.push_back('\'');
        }
    }
    if (suc_mosules.empty())
    {
        LOG_CMD("No modules were created!");
    }
    else
    {
        LOG_CMD("Module%s %s created successfully.", many ? "s" : "",
                suc_mosules);
    }
}

void
core::ModuleRegistry::modList(core::Command& a_command)
{
    a_command.noVars().noArgs();
    LOG_CMD("%s", buildTable());
}

void
core::ModuleRegistry::modInfo(core::Command& a_command)
{
    LOG_EXEPT("NOT IMPLEMENTED");
}

void
core::ModuleRegistry::modAll(core::Command& a_command)
{
    LOG_EXEPT("NOT IMPLEMENTED");
}

void
core::ModuleRegistry::modActiveCount(core::Command& a_command)
{
    a_command.noVars().noArgs();
    LOG_CMD("%d", m_alive_count);
}

//------------------------------------------------------------------------------

void
core::ModuleRegistry::print() const
{
    getKeyInfo().alignmentRight().setSeparator('|');
    setDefaultSeparator(' ');
    addTableConrainer(m_modules);
}

//--------------------------------------------------------------------------------
