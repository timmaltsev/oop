#ifndef ISPELL_HPP
#define ISPELL_HPP

#include "iserializable.hpp"
#include "entity.hpp"
#include <memory>
#include <string>

class GameField;

class ISpell : public ISerializable {
public:
    virtual ~ISpell() = default;

    virtual bool cast(Entity& caster, GameField& field, const Position& target_pos) = 0;

    virtual int getRange() const = 0;

    virtual std::string getName() const = 0;
};

#endif