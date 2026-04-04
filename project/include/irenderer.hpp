#ifndef IRENDERER_HPP
#define IRENDERER_HPP

#include "field.hpp"
#include "player.hpp"

class IRenderer {
public:
    virtual ~IRenderer() = default;

    virtual void render(const GameField& field, const Player& player) const = 0;
};

#endif