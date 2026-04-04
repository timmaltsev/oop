#ifndef CHASE_STRATEGY_HPP
#define CHASE_STRATEGY_HPP

#include "imove_strategy.hpp"

class ChaseStrategy : public IMoveStrategy {
public:
    Position getNextMove(
        const Entity& self,
        const Entity& target
    ) const override;

    json serialize() const override;
};

#endif