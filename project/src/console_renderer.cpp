#include "../include/console_renderer.hpp"
#include <iostream>

void ConsoleRenderer::render(const GameField& field, const Player& player) const {
    for (int y = 0; y < field.getHeight(); ++y) {
        for (int x = 0; x < field.getWidth(); ++x) {
            Position pos(x, y);

            if (player.getPosition() == pos) {
                std::cout << "P ";
                continue;
            }

            bool enemyHere = false;
            for (const auto& e : field.getEnemies()) {
                if (e->getPosition() == pos) {
                    enemyHere = true;
                    break;
                }
            }

            if (enemyHere)
                std::cout << "E ";
            else
                std::cout << ". ";
        }
        std::cout << "\n";
    }

    std::cout << "HP: " << player.getHealth() << "\n";
    std::cout << "Score: " << player.getScore() << '\n';
    std::cout << "Enemies HP: \n";
    int i = 1;
    for (const auto& enemy : field.getEnemies()) {
        std::cout << "Enemy " << i << " HP = " << enemy->getHealth() << '\n';
    }
    renderHand(player);
}

void ConsoleRenderer::renderHand(const Player& player) const {
    const auto& spells = player.getHand().getSpells();

    std::cout << "\nSpells:\n";

    for (size_t i = 1; i <= spells.size(); ++i) {
        std::cout << i << ": " << spells[i-1]->getName() << "\n";
    }
}