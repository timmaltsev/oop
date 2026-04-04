#include "../include/game.hpp"
#include "../include/single_spawner.hpp"
#include "../include/chase_strategy.hpp"
#include <memory>
#include <iostream>

Game::Game(std::shared_ptr<IInputHandler> input,
           std::shared_ptr<IRenderer> renderer,
           std::shared_ptr<FileSaveLoad> saveload)
    : m_Input(input),
      m_Renderer(renderer),
      m_SaveLoad(saveload),
      m_Running(true) {}

void Game::initializeNew(int width, int height) {
    m_Field = std::make_unique<GameField>(width, height);

    m_Player = std::make_unique<Player>(
        100, 10,
        Position(0, 0),
        std::make_unique<Hand>(5)
    );

    auto spawner = std::make_unique<SingleEnemySpawner>(
        std::make_shared<ChaseStrategy>()
    );

    m_Logic = std::make_unique<GameLogic>(
        *m_Field,
        *m_Player,
        std::move(spawner)
    );

    m_Logic->initializeSpawner();
    m_Logic->grantSpell();

    m_Running = true;
}

void Game::initializeLoaded(std::unique_ptr<GameField> field,
                      std::unique_ptr<Player> player, 
                      std::unique_ptr<GameLogic> logic) {
    m_Field = std::move(field);                    
    m_Player = std::move(player);
    m_Logic = std::move(logic);
    m_Running = true;
}

void Game::run() {
    while (m_Running) {
        m_Renderer->render(*m_Field, *m_Player);

        auto player_action = m_Input->getAction();

        if (player_action) {
            (*player_action)(*m_Logic);
        }
        m_Logic->moveEnemies();
        m_Logic->removeDeadEnemies();
        m_Logic->updateSpawner();

        if (!m_Logic->isRunning()) {
            if (m_Logic->isToSave()) {
                saveGame();
                m_Running = false;
            }
            if (m_Logic->isComplete()) {
                m_Running = handleLevelComplete();
            }
            else m_Running = handleGameOver();
        }
    }
}

bool Game::handleGameOver() {
    std::cout << "Game Over!\n";
    std::cout << "1 - Restart\n2 - Exit\n";

    int choice;
    std::cin >> choice;

    if (choice == 1) {
        initializeNew(m_Field->getWidth(), m_Field->getHeight());
        return true;
    }

    return false;
}

bool Game::handleLevelComplete() {
    std::cout << "Level complete!\n";
    std::cout << "Would you like to start a new game?\n1 - Yes, 2 - No\n";

    int choice;
    std::cin >> choice;

    if (choice == 1) {
        initializeNew(m_Field->getWidth(), m_Field->getHeight());
        return true;
    }

    return false;
}

void Game::resetField(int w, int h) {
    m_Field = std::make_unique<GameField>(w, h);
}

void Game::saveGame() {
    try{
        m_SaveLoad->save(*this);
    }
    catch(const std::exception& e){
        std::cout << e.what() << '\n';
    }
}