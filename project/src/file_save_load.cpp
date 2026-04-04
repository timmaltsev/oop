#include "../include/file_save_load.hpp"
#include "../include/game.hpp"
#include "../include/spell_factory.hpp"
#include "../include/imove_strategy.hpp"
#include "../include/chase_strategy.hpp"
#include "../include/ispawner.hpp"
#include "../include/single_spawner.hpp"
#include "../include/direct_damage_spell.hpp"
#include "../include/area_damage_spell.hpp"

#include <fstream>
#include <stdexcept>
#include <iostream>

using json = nlohmann::json;

FileSaveLoad::FileSaveLoad(const std::string& filename)
    : m_Filename(filename) {}

std::string FileSaveLoad::computeChecksum(const json& j) const {
    std::string data = j.dump();

    unsigned int hash = 0;
    for (char c : data) {
        hash = hash * 31 + c;
    }

    return std::to_string(hash);
}


void FileSaveLoad::save(const Game& game) {
    json j;

    j["field"] = {
        {"width", game.getField().getWidth()},
        {"height", game.getField().getHeight()}
    };

    j["player"] = game.getPlayer().serialize();

    j["enemies"] = json::array();
    for (const auto& e : game.getField().getEnemies()) {
        j["enemies"].push_back(e->serialize());
    }

    j["spawner"] = game.getLogic().getSpawner().serialize();

    std::string checksum = computeChecksum(j);
    j["checksum"] = checksum;

    std::ofstream file(m_Filename);
    
    if (!file) {
        throw std::runtime_error("Cannot open file for saving");
    }

    file << j.dump(4);
    file.close();
    std::cout << "Game Saved!\n";
}

void FileSaveLoad::load(Game& game) {
    std::ifstream file("../save.json");
    if (!file) {
        throw std::runtime_error("Cannot open save file");
    }

    json j;
    file >> j;

    if (!j.contains("checksum")) {
        throw std::runtime_error("Invalid save: no checksum");
    }

    std::string savedChecksum = j["checksum"];
    j.erase("checksum");

    if (computeChecksum(j) != savedChecksum) {
        throw std::runtime_error("Corrupted save (checksum mismatch)");
    }
    
    auto field = loadField(j);
    
    auto player = loadPlayer(j);
    
    auto spawner = loadSpawner(j);
    std::cerr << "+\n";
    auto logic = buildLogic(*field, *player, std::move(spawner));

    loadEnemies(j, *field);

    game.initializeLoaded(
        std::move(field),
        std::move(player),
        std::move(logic)
    );
}

std::unique_ptr<GameField> FileSaveLoad::loadField(const json& j) {
    int w = j["field"]["width"];
    int h = j["field"]["height"];

    return std::make_unique<GameField>(w, h);
}

std::unique_ptr<Player> FileSaveLoad::loadPlayer(const json& j) {
    const auto& jp = j["player"];

    auto hand = std::make_unique<Hand>(jp["hand"]["max_size"]);

    for (const auto& s : jp["hand"]["spells"]) {
        std::string type = s["type"];

        if (type == "direct_damage") {
            hand->addSpell(std::make_unique<DirectDamageSpell>(s["damage"], s["range"]));
        } else if (type == "area_damage") {
            hand->addSpell(std::make_unique<AreaDamageSpell>(s["damage"], s["range"]));
        }
    }

    auto player = std::make_unique<Player>(
        jp["hp"],
        jp["dmg"],
        Position{jp["x"], jp["y"]},
        std::move(hand)
    );

    return player;
}

std::unique_ptr<IEnemySpawner> FileSaveLoad::loadSpawner(const json& j) {
    const auto& js = j["spawner"];

    std::shared_ptr<IMoveStrategy> strategy;

    std::string strat_type = js["strategy"]["type"];
    if (strat_type == "chase") {
        strategy = std::make_shared<ChaseStrategy>();
    } else {
        throw std::runtime_error("Unknown strategy");
    }

    std::string type = js["type"];
    if (type == "single") {
        return std::make_unique<SingleEnemySpawner>(strategy);
    }

    throw std::runtime_error("Unknown spawner");
}

void FileSaveLoad::loadEnemies(const json& j, GameField& field) {
    for (const auto& e : j["enemies"]) {
        std::shared_ptr<IMoveStrategy> strategy;
        
        if (e["strategy"].is_string()) {
            std::string stratType = e["strategy"];
            if (stratType == "chase" || stratType == "Chase") {
                strategy = std::make_shared<ChaseStrategy>();
            }
        } 
        else if (e["strategy"].is_object()) {
            std::string stratType = e["strategy"]["type"];
            if (stratType == "Chase" || stratType == "chase") {
                strategy = std::make_shared<ChaseStrategy>();
            }
        }
        
        auto enemy = std::make_unique<Enemy>(
            e["hp"],
            e["dmg"],
            Position{e["x"], e["y"]},
            strategy
        );
        
        field.addEnemy(std::move(enemy));
    }
}

std::unique_ptr<GameLogic> FileSaveLoad::buildLogic(
    GameField& field,
    Player& player,
    std::unique_ptr<IEnemySpawner> spawner
) {
    return std::make_unique<GameLogic>(
        field,
        player,
        std::move(spawner)
    );
}