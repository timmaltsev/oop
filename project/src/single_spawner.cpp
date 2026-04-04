#include "../include/single_spawner.hpp"
#include "../include/field.hpp"
#include "../include/position.hpp"
#include "../include/player.hpp"
#include <memory>
#include <random>

SingleEnemySpawner::SingleEnemySpawner(std::shared_ptr<IMoveStrategy> strategy)
    : m_Strategy(std::move(strategy)),
      m_Gen(std::random_device{}()) {}

void SingleEnemySpawner::update(GameField& field, const Player& player) {
    auto& enemies = field.getEnemies();

    if (!enemies.empty()) return;

    std::uniform_int_distribution<> distX(0, field.getWidth() - 1);
    std::uniform_int_distribution<> distY(0, field.getHeight() - 1);
    Position pos;
    do {
        pos = {distX(m_Gen), distY(m_Gen)};
    } while (pos == player.getPosition());

    auto enemy = std::make_unique<Enemy>(
        10, 5,
        pos,
        m_Strategy
    );

    field.addEnemy(std::move(enemy));
}

void SingleEnemySpawner::initialize(GameField& field, const Player& player) {
    update(field, player);
}

json SingleEnemySpawner::serialize() const {
    nlohmann::json j;
    j["type"] = "single";
    j["strategy"] = m_Strategy->serialize();
    return j;
}