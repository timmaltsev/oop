#include "../include/console_input_handler.hpp"
#include "../include/iaction_command.hpp"
#include "../include/move_action_command.hpp"
#include "../include/cast_spell_action.hpp"
#include "../include/end_game_command.hpp"
#include "../include/save_command.hpp"
#include <iostream>

std::unique_ptr<IActionCommand> ConsoleInputHandler::getAction() {
    std::cout << "\nCommand (w/a/s/d, 1-9 for spells, q for quit, k to save): ";

    char input;
    std::cin >> input;

    switch (input) {
        case 'w':
            return std::make_unique<MoveActionCommand>(Position{0, -1});
        case 's':
            return std::make_unique<MoveActionCommand>(Position{0, 1});
        case 'a':
            return std::make_unique<MoveActionCommand>(Position{-1, 0});
        case 'd':
            return std::make_unique<MoveActionCommand>(Position{1, 0});
    }

    if (input >= '1' && input <= '9') {
        size_t index = input - '1';

        int x, y;
        std::cout << "Target x y: ";

        if (!(std::cin >> x >> y)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Invalid input!\n";
            return nullptr;
        }

        return std::make_unique<CastSpellActionCommand>(
            index,
            Position{x, y}
        );
    }

    if (input == 'q') {
        return std::make_unique<EndGameActionCommand>();
    }

    if (input == 'k') {
        return std::make_unique<SaveActionCommand>();
    }

    std::cout << "Unknown command!\n";
    return nullptr;
}