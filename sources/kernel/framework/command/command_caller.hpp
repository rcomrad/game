#pragma once

namespace core
{

class CommandCallerManager
{
public:
    CommandCallerManager(CommandCaller const&)            = delete;
    CommandCallerManager& operator=(CommandCaller const&) = delete;

    CommandCallerManager(CommandCaller&& a_other);
    CommandCallerManager& operator=(CommandCaller&& a_other);

    ~CommandCallerManager();

} // namespace core

} // namespace core

//--------------------------------------------------------------------------------
