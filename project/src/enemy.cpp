#include "../include/enemy.hpp"

Enemy::Enemy(int health, int damage, const Position& position,
             std::shared_ptr<IMoveStrategy> strategy)
    : Entity(health, damage, position),
      m_MoveStrategy(std::move(strategy)) {}

Position Enemy::decideMove(const Entity& target) const {
    return m_MoveStrategy->getNextMove(*this, target);
}

json Enemy::serialize() const {
    return {
        {"x", m_Position.x},
        {"y", m_Position.y},
        {"hp", m_Health},
        {"dmg", m_Damage},
        {"strategy", m_MoveStrategy->serialize()}
    };
}