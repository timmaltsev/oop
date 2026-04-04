#ifndef SINGLE_ENEMY_SPAWNER_HPP
#define SINGLE_ENEMY_SPAWNER_HPP

#include "ispawner.hpp"
#include "imove_strategy.hpp"
#include <memory>
#include <random>
#include "json.hpp"

class SingleEnemySpawner : public IEnemySpawner {
private:
    std::shared_ptr<IMoveStrategy> m_Strategy; 
    std::mt19937 m_Gen;

public:
    explicit SingleEnemySpawner(std::shared_ptr<IMoveStrategy> strategy);

    void update(GameField& field, const Player& player) override;
    void initialize(GameField& field, const Player& player) override;

    json serialize() const override;
};

#endif