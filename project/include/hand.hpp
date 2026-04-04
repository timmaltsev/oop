#ifndef HAND_HPP
#define HAND_HPP

#include <vector>
#include <memory>
#include "ispell.hpp"
#include "spell_factory.hpp"

class GameField;

class Hand {
private:
    std::vector<std::unique_ptr<ISpell>> m_Spells;
    size_t m_MaxSize;

public:
    explicit Hand(size_t maxSize);
    
    bool addSpell(std::unique_ptr<ISpell> spell);

    bool castSpell(int index, Entity& caster, GameField& field, const Position& target);

    const std::vector<std::unique_ptr<ISpell>>& getSpells() const;

    json serialize() const;
};

#endif