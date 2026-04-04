#ifndef CONSOLE_INPUT_HANDLER_HPP
#define CONSOLE_INPUT_HANDLER_HPP

#include "iinput_handler.hpp"
#include "iaction_command.hpp"
#include <memory>

class ConsoleInputHandler : public IInputHandler {
public:
    std::unique_ptr<IActionCommand> getAction() override;
};

#endif