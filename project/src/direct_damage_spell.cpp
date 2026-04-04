#include "../include/direct_damage_spell.hpp"
#include "../include/field.hpp"
#include <cstdlib>

bool DirectDamageSpell::cast(Entity& caster, GameField& field, const Position& target_pos) {
    Position caster_pos = caster.getPosition();
    int dx = caster_pos.x - target_pos.x;
    int dy = caster_pos.y - target_pos.y;


    if (std::abs(static_cast<long>(dx)) > m_Range ||
     std::abs(static_cast<long>(dy)) > m_Range) return false;

    for (auto& enemy : field.getEnemies()) {
        if (enemy->getPosition() == target_pos && enemy->isAlive()) {
            enemy->takeDamage(m_Damage);
            return true;
        }
    }
    return false;
}

json DirectDamageSpell::serialize() const {
    return {
        {"type", "direct_damage"},
        {"damage", m_Damage},
        {"range", m_Range}
    };
}