#include "../include/save_command.hpp"
#include "../include/logic.hpp"

void SaveActionCommand::operator()(GameLogic& logic) {
    logic.setToSave();
    logic.stop();
}