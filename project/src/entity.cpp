#include "../include/entity.hpp"

Entity::Entity(int health, int damage, const Position& position)
    : m_Health(health), m_Damage(damage), m_Position(position) {}

const Position& Entity::getPosition() const {
    return m_Position;
}

int Entity::getDamage() const {
    return m_Damage;
}

int Entity::getHealth() const {
    return m_Health;
}

bool Entity::isAlive() const {
    return m_Health > 0;
}

void Entity::setPosition(const Position& new_position) {
    m_Position = new_position;
}

void Entity::takeDamage(int amount) {
    m_Health -= amount;
    if (m_Health < 0) {
        m_Health = 0;
    }
}