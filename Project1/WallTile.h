#pragma once
#pragma once

#include <SFML/Graphics.hpp>

using namespace std;
using namespace sf;

class WallTile {
private:
    int x, y;
    bool breakable;
    Sprite sprite;

public:
    WallTile(int gridX, int gridY, bool isBreakable, const Texture& texture)
        : x(gridX), y(gridY), breakable(isBreakable), sprite(texture) {
    }

    void draw(RenderWindow& window, int cellSize, float offsetX) {
        sprite.setPosition(x * cellSize - offsetX, y * cellSize);
        window.draw(sprite);
    }

    bool isBreakable() const { return breakable; }
    void setTexture(const Texture& texture) { sprite.setTexture(texture); }
};