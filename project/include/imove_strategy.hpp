#ifndef IMOVE_HPP
#define IMOVE_HPP

#include "position.hpp"
#include "iserializable.hpp"

class Entity;

class IMoveStrategy : public ISerializable {
public:
    virtual ~IMoveStrategy() = default;

    virtual Position getNextMove(
        const Entity& self,
        const Entity& target
    ) const = 0;
};

#endif