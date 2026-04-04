#ifndef CONSOLE_RENDERER_HPP
#define CONSOLE_RENDERER_HPP

#include "irenderer.hpp"

class ConsoleRenderer : public IRenderer {
public:
    void render(const GameField& field, const Player& player) const override;
private:
    void renderHand(const Player& player) const;
};

#endif