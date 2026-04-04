#ifndef ENTITY_HPP
#define ENTITY_HPP

#include "position.hpp"
#include "iserializable.hpp"

class Entity : public ISerializable {
protected:
    int m_Health;
    int m_Damage;
    Position m_Position;

public:
    Entity(int health, int damage, const Position& position);
    virtual ~Entity() = default;

    const Position& getPosition() const;
    int getDamage() const;
    int getHealth() const;

    bool isAlive() const;

    void setPosition(const Position& new_position);
    void takeDamage(int amount);
};

#endif