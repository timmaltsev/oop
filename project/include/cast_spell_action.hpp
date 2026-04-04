#ifndef CAST_SPELL_ACTION_COMMAND_HPP
#define CAST_SPELL_ACTION_COMMAND_HPP

#include "iaction_command.hpp"
#include "Position.hpp"

class CastSpellActionCommand : public IActionCommand {
private:
    Position m_Target;
    int m_Index;

public:
    CastSpellActionCommand(int index, Position target);

    void operator()(GameLogic& logic) override; 
};

#endif