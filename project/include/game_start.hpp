#ifndef GAME_START_HPP
#define GAME_START_HPP

#include <memory>
#include "game.hpp"
#include "file_save_load.hpp"
#include "iinput_handler.hpp"
#include "irenderer.hpp"

class GameStart {
private:
    std::shared_ptr<IInputHandler> m_Input;
    std::shared_ptr<IRenderer> m_Renderer;
    std::shared_ptr<FileSaveLoad> m_SaveLoad;

public:
    GameStart(std::shared_ptr<IInputHandler> input,
              std::shared_ptr<IRenderer> renderer,
              std::shared_ptr<FileSaveLoad> saveLoad);

    std::unique_ptr<Game> createGame();

private:
    std::unique_ptr<Game> createNewGame();
    std::unique_ptr<Game> loadGame();
    int showMenu();
};

#endif