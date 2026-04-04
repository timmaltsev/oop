#ifndef IENEMY_SPAWNER_HPP
#define IENEMY_SPAWNER_HPP

#include "iserializable.hpp"

class GameField;
class Player;

class IEnemySpawner : public ISerializable{
public:
    virtual ~IEnemySpawner() = default;

    virtual void update(GameField& field, const Player& player) = 0;
    virtual void initialize(GameField& field, const Player& player) = 0;
};

#endif