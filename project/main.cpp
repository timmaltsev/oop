#include "include/game.hpp"
#include "include/console_input_handler.hpp"
#include "include/console_renderer.hpp"
#include "include/game_start.hpp"
#include "include/file_save_load.hpp"
#include <iostream>
#include <fstream>
#include <string>

int main() {
    auto input = std::make_shared<ConsoleInputHandler>();
    auto renderer = std::make_shared<ConsoleRenderer>();
    std::string filename = "../save.json";
    auto saveload = std::make_shared<FileSaveLoad>(filename);

    GameStart start(input, renderer, saveload);

    auto game = start.createGame();

    game->run();

    return 0;
}