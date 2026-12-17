#pragma once

//--------------------------------------------------------------------------------

#include "kernel/framework/logger/include_me.hpp"
#include "kernel/framework/logger/table/table_printer.hpp"
#include "kernel/utility/synchronization/rw_lock.hpp"

#include <functional>
#include <map>
#include <mutex>
#include <string>
#include <string_view>
#include <unordered_set>

#include "command.hpp"
#include "command_info.hpp"
#include "input_buffer.hpp"

//--------------------------------------------------------------------------------

namespace core
{

class CommandHandler : protected TablePrinter
{
public:
    CommandHandler();

    std::mutex& listenCommandBuffer(InputBuffer* a_buffer);
    void unlistenCommandBuffer(InputBuffer* a_buffer);

    void registrateCommand(CommandInfo&& a_info);
    void unregistrateCommands(void* a_instance);
    void rebindCommand(void* a_from, void* a_to);
    void rebindCommandUnsafe(void* a_from, void* a_to);

protected:
    // void init();
    bool execIfAvailable() const;

private:
    mutable std::mutex m_info_mutex; // TODO: fast mutex

    mutable std::mutex m_buffers_mutex;
    std::unordered_set<InputBuffer*> m_inp_buffers;

    std::map<std::string, CommandInfo> m_command_info;
    std::unordered_map<std::string, int> m_partial_commands;

    void processPartialCommand(Command& a_command) const;
    void processCommand(Command& a_command) const;

    void partialCommandsHandler(std::string_view a_name,
                                bool a_insert_or_erase);

    void print() const final;

    void help(Command& a_command);
    void test(Command& a_command);
};

} // namespace core

//--------------------------------------------------------------------------------
