#ifndef SPELL_FACTORY_HPP
#define SPELL_FACTORY_HPP

#include <memory>
#include <random>
#include "ispell.hpp"
#include "direct_damage_spell.hpp"
#include "area_damage_spell.hpp"
#include "json.hpp"

class SpellFactory {
private:
    std::mt19937 m_Gen;

public:
    SpellFactory();

    std::unique_ptr<ISpell> createRandomSpell();

    std::unique_ptr<ISpell> createFromJson(const json& j);
};

#endif