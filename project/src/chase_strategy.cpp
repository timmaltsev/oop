#include "../include/chase_strategy.hpp"
#include "../include/entity.hpp"
#include <cstdlib>

Position ChaseStrategy::getNextMove(
    const Entity& self,
    const Entity& target
) const {
    Position self_pos = self.getPosition();
    Position target_pos = target.getPosition();
    int dx = target_pos.x - self_pos.x;
    int dy = target_pos.y - self_pos.y;

    Position move{0, 0};

    if (std::abs(static_cast<long>(dx)) > std::abs(static_cast<long>(dy))) {
        move.x = (dx > 0) ? 1 : -1;
    } else if (std::abs(static_cast<long>(dy)) > 0) {
        move.y = (dy > 0) ? 1 : -1;
    }

    return move;
}

json ChaseStrategy::serialize() const {
    return { {"type", "chase"} };
}