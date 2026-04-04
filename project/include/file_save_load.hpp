#ifndef FILE_SAVE_LOAD_HPP
#define FILE_SAVE_LOAD_HPP

#include "json.hpp"
#include <string>
#include <memory>
#include "field.hpp"
#include "player.hpp"
#include "ispawner.hpp"
#include "enemy.hpp"
#include "logic.hpp"

class Game;

class FileSaveLoad {
private:
    std::string m_Filename;

public:
    FileSaveLoad(const std::string& filename);

    void save(const Game& game);
    void load(Game& game);

private:
    std::unique_ptr<GameField> loadField(const json& j);
    std::unique_ptr<Player> loadPlayer(const json& j);
    std::unique_ptr<IEnemySpawner> loadSpawner(const json& j);
    void loadEnemies(const json& j, GameField& field);
    std::unique_ptr<GameLogic> buildLogic(GameField& field,
                                          Player& player,
                                          std::unique_ptr<IEnemySpawner> spawner);
    
    std::string computeChecksum(const nlohmann::json& j) const;
};

#endif