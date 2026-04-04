#ifndef DIRECT_DAMAGE_SPELL_HPP
#define DIRECT_DAMAGE_SPELL_HPP

#include "ispell.hpp"
#include "enemy.hpp"
#include "entity.hpp"
#include <string>
#include "json.hpp"

class DirectDamageSpell : public ISpell {
private:
    int m_Damage;
    int m_Range;

public:
    DirectDamageSpell(int damage, int range)
        : m_Damage(damage), m_Range(range) {}

    bool cast(Entity& Caster, GameField& field, const Position& target_pos) override;

    int getRange() const override { return m_Range; }
    std::string getName() const override { return "Direct Damage"; }

    json serialize() const override;
};

#endif