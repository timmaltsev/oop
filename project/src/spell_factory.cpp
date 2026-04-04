#include "../include/spell_factory.hpp"
#include "../include/direct_damage_spell.hpp"
#include "../include/area_damage_spell.hpp"
#include <string>

SpellFactory::SpellFactory()
    : m_Gen(std::random_device{}()) {}

std::unique_ptr<ISpell> SpellFactory::createRandomSpell() {
    std::uniform_int_distribution<> dist(0, 1);

    if (dist(m_Gen) == 0) {
        return std::make_unique<DirectDamageSpell>(20, 6);
    } else {
        return std::make_unique<AreaDamageSpell>(10, 6);
    }
}

std::unique_ptr<ISpell> SpellFactory::createFromJson(const json& j) {
    std::string type = j.at("type");

    if (type == "direct_damage") {
        return std::make_unique<DirectDamageSpell>(
            j.at("damage"), j.at("range")
        );
    }

    if (type == "area_damage") {
        return std::make_unique<AreaDamageSpell>(
            j.at("damage"), j.at("range")
        );
    }

    throw std::runtime_error("Unknown spell");
}