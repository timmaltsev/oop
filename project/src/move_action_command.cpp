#include "../include/move_action_command.hpp"
#include "../include/logic.hpp"

void MoveActionCommand::operator()(GameLogic& logic) {
    logic.movePlayer(m_Delta);
}