#include "../include/end_game_command.hpp"
#include "../include/logic.hpp"

void EndGameActionCommand::operator()(GameLogic& logic){
    logic.stop();
}