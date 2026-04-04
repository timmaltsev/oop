#ifndef ENEMY_HPP
#define ENEMY_HPP

#include <memory>
#include "entity.hpp"
#include "imove_strategy.hpp"
#include "json.hpp"

class Enemy : public Entity {
private:
    std::shared_ptr<IMoveStrategy> m_MoveStrategy;

public:
    Enemy(int health, int damage, const Position& position,
          std::shared_ptr<IMoveStrategy> strategy);

    Position decideMove(const Entity& target) const;

    json serialize() const override;
};

#endif