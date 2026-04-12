#pragma once
#include "Obstacle.h"

using namespace std;
using namespace sf;

class Spike : public Obstacle {
public:
    Spike(float x, float y)
        : Obstacle(x, y, 64, 64){
        texture.loadFromFile("Data/spike.png");
        sprite.setTexture(texture);
        cout << "Spike created at: " << x << ", " << y << "\n";
    }

    bool checkCollision(Player& p, int& score) override {
        if (p.getX() + p.getWidth() < x || p.getX() > x + width || p.getY() + p.getHeight() < y || p.getY() > y + height) {
            return false;
        }
        p.onGround = false;
        p.velocityY = p.jumpStrength;
        p.velocityX = (p.lastDirection == 1) ? -8.0f : 8.0f;
        cout << "Player hit a spike!\n";
        p.Damage(score);
        return true;
    }

};