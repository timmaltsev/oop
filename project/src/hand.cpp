#include "../include/hand.hpp"
#include <algorithm>

Hand::Hand(size_t maxSize) : m_MaxSize(maxSize) {}

bool Hand::addSpell(std::unique_ptr<ISpell> spell) {
    if (m_Spells.size() >= m_MaxSize) return false;

    m_Spells.push_back(std::move(spell));
    return true;
}

bool Hand::castSpell(int index, Entity& caster, GameField& field, const Position& target) {
    if (index >= m_Spells.size()) return false;

    bool result = m_Spells[index]->cast(caster, field, target);
    if (result) {
        m_Spells.erase(m_Spells.begin() + index);
    }
    return result;
}

const std::vector<std::unique_ptr<ISpell>>& Hand::getSpells() const {
    return m_Spells;
}

json Hand::serialize() const {
    json j;
    j["max_size"] = m_MaxSize;
    
    j["spells"] = json::array();
    for (const auto& spell : m_Spells) {
        j["spells"].push_back(spell->serialize());
    }
    
    return j;
}