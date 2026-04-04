#include "../include/player.hpp"

Player::Player(int health, int damage, const Position& position, std::unique_ptr<Hand> hand)
    : Entity(health, damage, position), m_Score(0), m_Hand(std::move(hand)) {}

void Player::addScore(int value) {
    m_Score += value;
}

int Player::getScore() const {
    return m_Score;
}

Hand& Player::getHand() { return *m_Hand; }
const Hand& Player::getHand() const { return *m_Hand; }

json Player::serialize() const {
    return {
        {"x", m_Position.x},
        {"y", m_Position.y},
        {"hp", m_Health},
        {"dmg", m_Damage},
        {"score", m_Score},
        {"hand", m_Hand->serialize()}
    };
}