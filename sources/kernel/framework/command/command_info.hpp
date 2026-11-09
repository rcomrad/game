#pragma once

//--------------------------------------------------------------------------------

#include <functional>
#include <string_view>

//--------------------------------------------------------------------------------

namespace core
{

struct CommandInfo : TablePrinter
{
    using CommandFunc = std::function<void(Command&, void*)>;

    std::string_view const name;
    std::string_view const desc;
    std::string_view const args;
    void* instance;
    CommandFunc const func;

    CommandInfo(std::string_view a_name,
                std::string_view a_desc,
                std::string_view a_args,
                void* a_instance,
                CommandFunc&& a_func);

    void print() const final;
};

} // namespace core

//--------------------------------------------------------------------------------
