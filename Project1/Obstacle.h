#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>

using namespace sf;
using namespace std;

class Obstacle {
protected:
    float x, y, width, height;
    Texture texture;
    Sprite sprite;

public:
    Obstacle(float x, float y, float width, float height)
        : x(x), y(y), width(width), height(height) {
    }

    virtual ~Obstacle() {}

    virtual void draw(RenderWindow& window, float offsetX) {
        sprite.setPosition(x - offsetX, y);
        window.draw(sprite);
    }

    virtual bool checkCollision(Player& player, int& score) = 0;
};
