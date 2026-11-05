#pragma once

//--------------------------------------------------------------------------------

#include "kernel/framework/logger/include_me.hpp"

#include <functional>
#include <map>
#include <mutex>
#include <string>
#include <string_view>
#include <unordered_set>

#include "command.hpp"
#include "input_buffer.hpp"

//--------------------------------------------------------------------------------

namespace core
{

class CommandHandler : protected TablePrinter
{
public:
    using CommandFunc = std::function<void(Command&, void*)>;

    CommandHandler();

    // The global handler is the one owned by KERNEL. CommandCaller uses it so
    // that command_caller.hpp does not have to include kernel.hpp (which would
    // create an include cycle).
    static CommandHandler& getGlobal() noexcept;

    std::mutex& listenCommandBuffer(InputBuffer* a_buffer);
    void unlistenCommandBuffer(InputBuffer* a_buffer);

    bool registrateCommand(const char* a_name,
                           const char* a_description,
                           const char* a_args,
                           void* a_instance,
                           CommandFunc a_func);

    void unregistrateCommand(std::string_view a_name);

    // Rebinds an already registered command to another instance. CommandCaller
    // uses this on move, Manager uses it when the selected device changes.
    bool updateCommandInstance(std::string_view a_name,
                               void* a_instance) noexcept;

protected:
    void init();
    bool execIfAvailable() const;
    void processCommand(Command& a_command) const;

private:
    mutable std::mutex m_buffers_mutex;
    std::unordered_set<InputBuffer*> m_inp_buffers;

    struct CommandInfo : TablePrinter
    {
        CommandInfo(const char* a_desc,
                    const char* a_args,
                    void* a_instance,
                    CommandFunc a_func);

        const char* desc;
        const char* args;
        void* instance;
        CommandFunc func;

        void print() const final;
    };

    std::map<std::string, CommandInfo> m_command_info;
    std::unordered_set<std::string> m_partial_commands;

    void help(Command& a_command);
    void test(Command& a_command);

    void addPartialCommands(std::string_view a_name);
    void rebuildPartialCommands();

    void print() const final;
};

} // namespace core

//--------------------------------------------------------------------------------
