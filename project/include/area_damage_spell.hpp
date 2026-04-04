#ifndef AREA_DAMAGE_SPELL_HPP
#define AREA_DAMAGE_SPELL_HPP

#include "ispell.hpp"
#include <string>
#include "json.hpp"

class AreaDamageSpell : public ISpell {
private:
    int m_Damage;
    int m_Range;

public:
    AreaDamageSpell(int damage, int range)
        : m_Damage(damage), m_Range(range) {}

    bool cast(Entity& caster, GameField& field, const Position& target_pos) override;

    int getRange() const override { return m_Range; }
    std::string getName() const override { return "Area Damage"; }

    json serialize() const override;
};

#endif