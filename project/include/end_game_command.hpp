#ifndef END_GAME_ACTION_COMMAND_HPP
#define END_GAME_ACTION_COMMAND_HPP

#include "iaction_command.hpp"

class EndGameActionCommand : public IActionCommand {
public:
    void operator()(GameLogic& logic) override; 
};

#endif