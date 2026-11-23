#pragma once

namespace core
{

class Command;

class CommandCallerManager
{
public:
    CommandCallerManager() = default;
    ~CommandCallerManager();

    CommandCallerManager(CommandCallerManager const&)            = delete;
    CommandCallerManager& operator=(CommandCallerManager const&) = delete;

    CommandCallerManager(CommandCallerManager&& a_other);
    CommandCallerManager& operator=(CommandCallerManager&& a_other);
};

} // namespace core

//--------------------------------------------------------------------------------
