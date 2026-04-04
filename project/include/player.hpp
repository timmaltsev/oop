#ifndef PLAYER_HPP
#define PLAYER_HPP

#include "entity.hpp"
#include "hand.hpp"

class Player : public Entity {
private:
    int m_Score;
    std::unique_ptr<Hand> m_Hand;

public:
    Player(int health, int damage, const Position& position, std::unique_ptr<Hand>);

    void addScore(int value);
    int getScore() const;

    Hand& getHand();
    const Hand& getHand() const;

    json serialize() const override;
};

#endif