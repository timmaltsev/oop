#include "../include/game_start.hpp"
#include <iostream>
#include <stdexcept>


GameStart::GameStart(std::shared_ptr<IInputHandler> input,
          std::shared_ptr<IRenderer> renderer,
          std::shared_ptr<FileSaveLoad> saveload)
        : m_Input(input), m_Renderer(renderer), m_SaveLoad(saveload) {}

std::unique_ptr<Game> GameStart::createGame() {
    int choice = showMenu();

    if (choice == 1) {
        return createNewGame();
    } else if (choice == 2) {
        return loadGame();
    }

    throw std::runtime_error("Invalid menu choice");
}

std::unique_ptr<Game> GameStart::loadGame() {
    auto game = std::make_unique<Game>(
        m_Input,
        m_Renderer,
        m_SaveLoad
    );

    try {
        m_SaveLoad->load(*game);
        std::cout << "Game loaded successfully\n";
    }
    catch (const std::exception& e) {
        std::cout << "Load failed: " << e.what() << "\n";
        std::cout << "Starting new game...\n";

        game->initializeNew(10, 10);
    }

    return game;
}

std::unique_ptr<Game> GameStart::createNewGame() {
    auto game = std::make_unique<Game>(
        m_Input,
        m_Renderer,
        m_SaveLoad
    );

    game->initializeNew(10, 10);

    return game;
}

int GameStart::showMenu() {
    std::cout << "1 - New Game\n";
    std::cout << "2 - Load Game\n";

    int choice;
    std::cin >> choice;

    return choice;
}