#ifndef MOVE_ACTION_COMMAND_HPP
#define MOVE_ACTION_COMMAND_HPP

#include "iaction_command.hpp"
#include "Position.hpp"

class MoveActionCommand : public IActionCommand {
private:
    Position m_Delta;

public:
    MoveActionCommand(const Position& delta) : m_Delta(delta) {}

    void operator()(GameLogic& logic) override;
};

#endif