#pragma once

//------------------------------------------------------------------------------

#include <set>

#include "command_functor.hpp"

//------------------------------------------------------------------------------

namespace core
{
class Command : public CommandFunctor
{
public:
    template <typename... Args>
    Command(Args... args) noexcept
        : CommandFunctor(std::forward<Args&&>(args)...)
    {
    }

    Command& noArgs();
    Command& noVars();

    Command& hasArgs();
    Command& hasVars();

    Command& argMinCount(int a_size);
    Command& varMinCount(int a_size);

    Command& argCount(int a_size);
    Command& varCount(int a_size);

    Command& argCount(const std::set<int>& a_sizes);

    int getArgumentAsNumber(int a_arg_num);
    int getArgumentAsNumber(int a_arg_num, int a_max_val);

private:
    int getArgumentAsNumberBase(int a_arg_num,
                                int a_max_val,
                                bool a_max_check_flag);
};

} // namespace core

//------------------------------------------------------------------------------
