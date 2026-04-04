#ifndef SAVE_ACTION_COMMAND_NPP
#define SAVE_ACTION_COMMAND_NPP

#include "iaction_command.hpp"
#include "logic.hpp"

class SaveActionCommand : public IActionCommand {
    void operator()(GameLogic& logic) override;
};

#endif