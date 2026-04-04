#ifndef FIELD_HPP
#define FIELD_HPP

#include "cell.hpp"
#include "player.hpp"
#include "enemy.hpp"
#include <vector>
#include <memory>

class GameField {
private:
    int m_Width;
    int m_Height;

    std::vector<std::vector<Cell>> m_Grid;

    std::vector<std::unique_ptr<Enemy>> m_Enemies;

public:
    GameField(int width, int height);

    GameField(const GameField& other);
    GameField(GameField&& other) noexcept;

    GameField& operator=(const GameField& other);
    GameField& operator=(GameField&& other) noexcept;

    ~GameField() = default;

    int getWidth() const;
    int getHeight() const;

    const std::vector<std::unique_ptr<Enemy>>& getEnemies() const;
    std::vector<std::unique_ptr<Enemy>>& getEnemies();

    void addEnemy(std::unique_ptr<Enemy> enemy);

    bool isInside(const Position& pos) const;

    void clear();
private:
    void swap(GameField& other) noexcept;
};

#endif