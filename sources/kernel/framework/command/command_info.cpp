#pragma once

//--------------------------------------------------------------------------------

#include "column_info.hpp"

//--------------------------------------------------------------------------------

core::CommandInfo::CommandInfo(std::string_view a_name,
                               std::string_view a_desc,
                               std::string_view a_args,
                               void* a_instance,
                               CommandFunc&& a_func)
    : name(a_name),
      desc(a_desc),
      args(a_args),
      instance(a_instance),
      func(std::move(a_func))
{
}

void
core::CommandHandler::CommandInfo::print() const
{
    auto& arg_cell =
        addCell(args).alignmentLeft().addPrefix("Args: ").setDefault(
            "/* no args */");
    addSubline();
    addCell(arg_cell, desc).alignmentLeft();
    addSubline();
    noHead();
}

//--------------------------------------------------------------------------------
