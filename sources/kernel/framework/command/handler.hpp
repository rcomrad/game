#pragma once

//--------------------------------------------------------------------------------

#include "kernel/framework/logger/include_me.hpp"

#include <functional>
#include <map>
#include <mutex>
#include <string>
#include <unordered_set>

#include "command.hpp"
#include "input_buffer.hpp"

//--------------------------------------------------------------------------------

namespace core
{

class CommandHandler : protected TablePrinter
{
public:
    using CommandFunc = std::function<void(Command&)>;

    CommandHandler();

    std::mutex& listenCommandBuffer(InputBuffer* a_buffer);
    void unlistenCommandBuffer(InputBuffer* a_buffer);

    void registrateCommand(const char* a_name,
                           const char* a_description,
                           const char* a_args,
                           CommandFunc a_func);

    void unregistrateCommand(const std::string& a_name);

protected:
    void init();
    bool execIfAvailable() const;
    void processCommand(Command& a_command) const;

private:
    mutable std::mutex m_buffers_mutex;
    std::unordered_set<InputBuffer*> m_inp_buffers;

    struct CommandInfo : TablePrinter
    {
        CommandInfo(const char* a_desc, const char* a_args, CommandFunc a_func);

        const char* desc;
        const char* args;
        CommandFunc func;

        void print() const final;
    };

    std::map<std::string, CommandInfo> m_command_info;
    std::unordered_set<std::string> m_partial_commands;

    void help(Command& a_command);
    void test(Command& a_command);

    void addPartialCommands(const std::string& a_name);
    void rebuildPartialCommands();

    void print() const final;
};

} // namespace core

//--------------------------------------------------------------------------------
