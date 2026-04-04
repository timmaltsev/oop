#include "../include/field.hpp"
#include <stdexcept>
#include <algorithm>

GameField::GameField(int width, int height)
    : m_Width(width), m_Height(height),
      m_Grid(height, std::vector<Cell>(width)
    ) {

    if (width < 10 || width > 25 || height < 10 || height > 25) {
        throw std::invalid_argument("Invalid field size");
    }
}

GameField::GameField(const GameField& other)
    : m_Width(other.m_Width),
      m_Height(other.m_Height),
      m_Grid(other.m_Grid) {

    for (const auto& enemy : other.m_Enemies) {
        m_Enemies.push_back(
            std::make_unique<Enemy>(*enemy)
        );
    }
}

GameField::GameField(GameField&& other) noexcept {
    swap(other);
}

GameField& GameField::operator=(const GameField& other) {
    if (this == &other) return *this;

    GameField temp(other);
    swap(temp);

    return *this;
}

GameField& GameField::operator=(GameField&& other) noexcept {
    if (this == &other) return *this;

    swap(other);
    return *this;
}

void GameField::swap(GameField& other) noexcept {
    std::swap(m_Width, other.m_Width);
    std::swap(m_Height, other.m_Height);
    std::swap(m_Grid, other.m_Grid);
    std::swap(m_Enemies, other.m_Enemies);
}

int GameField::getWidth() const { return m_Width; }

int GameField::getHeight() const { return m_Height; }

const std::vector<std::unique_ptr<Enemy>>& GameField::getEnemies() const {
    return m_Enemies;
}

std::vector<std::unique_ptr<Enemy>>& GameField::getEnemies() {
    return m_Enemies;
}

void GameField::addEnemy(std::unique_ptr<Enemy> enemy) {
    m_Enemies.push_back(std::move(enemy));
}

bool GameField::isInside(const Position& pos) const {
    return pos.x >= 0 && pos.x < m_Width &&
           pos.y >= 0 && pos.y < m_Height;
}

void GameField::clear() {
    m_Enemies.clear();
}