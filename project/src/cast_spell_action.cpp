#include "../include/cast_spell_action.hpp"
#include "../include/position.hpp"
#include "../include/logic.hpp"

CastSpellActionCommand::CastSpellActionCommand(int index, Position target)
    : m_Index(index), m_Target(target) {}

void CastSpellActionCommand::operator()(GameLogic& logic) {
    logic.useSpell(m_Index, m_Target);
}