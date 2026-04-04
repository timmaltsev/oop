#ifndef POSITION_HPP
#define POSITION_HPP

struct Position {
    int x;
    int y;

    Position(int x = 0, int y = 0);

    Position operator+(const Position& other) const;
    bool operator==(const Position& other) const;
};

#endif