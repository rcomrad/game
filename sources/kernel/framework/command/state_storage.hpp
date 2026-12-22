#pragma once

//--------------------------------------------------------------------------------

#include "kernel/framework/command/command_data.hpp"

#include <string>
#include <unordered_map>

//--------------------------------------------------------------------------------

namespace core
{
class StateStorage
{
public:
    enum StateType
    {
        MERGE_ARGS = 1,
        RESET_ARGS = 2,
        MERGE_VARS = 4,
        RESET_VARS = 8
    };

    StateStorage(bool a_restore_state);

    void listenCommand(const std::string& a_comm, int a_type);
    void storeCommand(const CommandData& a_command);
    void applyCommands();

private:
    bool m_state_restore_flag;

    struct CommandDataExt : public CommandData
    {
        CommandDataExt(const std::string& a_comm_str, int a_type)
            : CommandData(std::string(a_comm_str)), type(a_type)
        {
        }
        int type;
    };

    std::unordered_map<std::string, CommandDataExt> m_storage;

    void dumpState();
};
} // namespace core

//--------------------------------------------------------------------------------
