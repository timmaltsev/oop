#ifndef IINPUT_HANDLER_HPP
#define IINPUT_HANDLER_HPP

#include "iaction_command.hpp"
#include <memory>

class IInputHandler {
public:
    virtual ~IInputHandler() = default;

    virtual std::unique_ptr<IActionCommand> getAction() = 0;
};

#endif