#ifndef LOGIC_HPP
#define LOGIC_HPP

#include <memory>
#include "field.hpp"
#include "ispawner.hpp"
#include "spell_factory.hpp"
#include "player.hpp"

class GameLogic {
private:
    bool m_IsRunning;
    bool m_ToSave;
    bool m_IsComplete;
    GameField& m_Field;
    Player& m_Player;
    std::unique_ptr<IEnemySpawner> m_Spawner;
    SpellFactory m_SpellFactory;

public:
    GameLogic(GameField& field, Player& player, std::unique_ptr<IEnemySpawner> spawner);

    void movePlayer(const Position& delta);
    void moveEnemies();

    bool useSpell(size_t index, const Position& target);

    void removeDeadEnemies();

    void initializeSpawner();
    void updateSpawner();

    void grantSpell();

    bool isRunning() const;
    void stop();
    void setToSave();
    bool isToSave() const;

    bool isComplete() const;

    IEnemySpawner& getSpawner() const { return *m_Spawner; }

private:
    bool isCellFree(const Position& pos) const;

    bool rewardPlayer();
};

#endif