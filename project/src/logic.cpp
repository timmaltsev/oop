#include "../include/logic.hpp"
#include <algorithm>

GameLogic::GameLogic(GameField& field,
                     Player& player,
                     std::unique_ptr<IEnemySpawner> spawner)
    : m_Field(field), m_Player(player), 
      m_Spawner(std::move(spawner)), m_IsRunning(true), m_ToSave(false), m_IsComplete(false)
    {}

bool GameLogic::isCellFree(const Position& pos) const {
    if (m_Player.getPosition() == pos) return false;

    for (const auto& enemy : m_Field.getEnemies()) {
        if (enemy->getPosition() == pos) return false;
    }

    return true;
}

void GameLogic::movePlayer(const Position& delta) {
    Position newPos = m_Player.getPosition() + delta;

    if (!m_Field.isInside(newPos)) return;

    for (auto& enemy : m_Field.getEnemies()) {
        if (enemy->getPosition() == newPos) {
            enemy->takeDamage(m_Player.getDamage());
            return;
        }
    }

    m_Player.setPosition(newPos);
}

void GameLogic::moveEnemies() {
    auto& enemies = m_Field.getEnemies();
    for (auto& enemy : enemies) {
        Position move = enemy->decideMove(m_Player);
        Position newPos = enemy->getPosition() + move;

        if (!m_Field.isInside(newPos)) continue;

        if (m_Player.getPosition() == newPos) {
            m_Player.takeDamage(enemy->getDamage());
        } else if (isCellFree(newPos)) {
            enemy->setPosition(newPos);
        }

        if (!m_Player.isAlive()) m_IsRunning = false;
    }
}

void GameLogic::removeDeadEnemies() {
    auto& enemies = m_Field.getEnemies();

    int deadCount = 0;

    for (const auto& enemy : enemies) {
        if (!enemy->isAlive()) {
            deadCount++;
            m_IsRunning = rewardPlayer();
        }
    }

    enemies.erase(
        std::remove_if(enemies.begin(), enemies.end(),
            [&](const std::unique_ptr<Enemy>& enemy) {

                if (!enemy->isAlive()) {
                    return true;
                }

                return false;
            }),
        enemies.end()
    );
}

bool GameLogic::rewardPlayer() {
    m_Player.addScore(10);
    if (m_Player.getScore() >= 100) {
        m_IsComplete = true;
        return false;
    }
    grantSpell();
    return true;
}

void GameLogic::grantSpell() {
    m_Player.getHand().addSpell(
        m_SpellFactory.createRandomSpell()
    );
}

bool GameLogic::useSpell(size_t index, const Position& target) {
    return m_Player.getHand().castSpell(index, m_Player, m_Field, target);
}

void GameLogic::updateSpawner() {
    m_Spawner->update(m_Field, m_Player);
}

void GameLogic::initializeSpawner() {
    m_Spawner->initialize(m_Field, m_Player);
}

bool GameLogic::isRunning() const {
    return m_IsRunning;
}

void GameLogic::stop() {
    m_IsRunning = false;
}

void GameLogic::setToSave() {
    m_ToSave = true;
}

bool GameLogic::isToSave() const {
    return m_ToSave;
}

bool GameLogic::isComplete() const {
    return m_IsComplete;
}