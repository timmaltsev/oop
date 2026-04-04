#ifndef GAME_HPP
#define GAME_HPP

#pragma once

#include <memory>
#include "field.hpp"
#include "logic.hpp"
#include "iinput_handler.hpp"
#include "irenderer.hpp"
#include "player.hpp"
#include "file_save_load.hpp"

class Game {
private:
    std::unique_ptr<GameField> m_Field;
    std::unique_ptr<Player> m_Player;
    std::unique_ptr<GameLogic> m_Logic;

    std::shared_ptr<IInputHandler> m_Input;
    std::shared_ptr<IRenderer> m_Renderer;
    std::shared_ptr<FileSaveLoad> m_SaveLoad;

    bool m_Running = false;

public:
    Game(std::shared_ptr<IInputHandler> input,
         std::shared_ptr<IRenderer> renderer,
         std::shared_ptr<FileSaveLoad> saveload);

    void initializeNew(int width, int height);

    void initializeLoaded(std::unique_ptr<GameField> field,
                          std::unique_ptr<Player> player,
                          std::unique_ptr<GameLogic> logic);

    void run();

    GameField& getField() const { return *m_Field; }
    Player& getPlayer() const { return *m_Player; }
    GameLogic& getLogic() const { return *m_Logic; }

    void resetField(int w, int h);

    void saveGame();

private:
    bool handleGameOver();
    bool handleLevelComplete();
};

#endif