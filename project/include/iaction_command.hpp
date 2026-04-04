#ifndef IACTION_COMMAND_HPP
#define IACTION_COMMAND_HPP

class GameLogic;

class IActionCommand {
public:
    virtual ~IActionCommand() = default;
    virtual void operator()(GameLogic& logic) = 0;
};

#endif