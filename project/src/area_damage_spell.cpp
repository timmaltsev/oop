// AreaDamageSpell.cpp
#include "area_damage_spell.hpp"
#include "field.hpp"

bool AreaDamageSpell::cast(Entity& caster, GameField& field, const Position& target_pos) {
    Position caster_pos = caster.getPosition();
    int dx = caster_pos.x - target_pos.x;
    int dy = caster_pos.y - target_pos.y;


    if (std::abs(static_cast<long>(dx)) > m_Range ||
     std::abs(static_cast<long>(dy)) > m_Range) return false;

    for (int dx = 0; dx < 2; ++dx) {
        for (int dy = 0; dy < 2; ++dy) {
            Position pos = {target_pos.x + dx, target_pos.y + dy};
            if (!field.isInside(pos)) continue;

            for (auto& enemy : field.getEnemies()) {
                if (enemy->getPosition() == pos && enemy->isAlive()) {
                    enemy->takeDamage(m_Damage);
                }
            }
        }
    }
    return true;
}

json AreaDamageSpell::serialize() const {
    return {
        {"type", "area_damage"},
        {"damage", m_Damage},
        {"range", m_Range}
    };
}