#include "../include/position.hpp"

Position::Position(int x, int y) : x(x), y(y) {}

Position Position::operator+(const Position& other) const {
    return Position(x + other.x, y + other.y);
}

bool Position::operator==(const Position& other) const {
    return x == other.x && y == other.y;
}