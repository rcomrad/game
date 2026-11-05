#pragma once

#include "kernel/framework/command/command_caller.hpp"
#include "kernel/framework/module/include_me.hpp"

#include <unordered_map>

#include "connection_pool.hpp"

namespace database
{

class DBModule : public core::Module, public core::CommandCaller<DBModule>
{
public:
    DBModule();

    ConnectionPool& getConnectionPool(const std::string& a_name);

protected:
    void initialize() override;

private:
    std::unordered_map<std::string, ConnectionPool> m_con_pools;

    void dbAddCred(core::Command& a_command);
    void dbDump(core::Command& a_command);
};

} // namespace database
