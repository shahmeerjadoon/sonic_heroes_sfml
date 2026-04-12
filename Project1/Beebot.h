// BeeBot.h
#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include "Enemy.h"

using namespace std;
using namespace sf;

class BeeBot : public Enemy {
private:
    static const int maxFrames = 8;
    Texture frames[maxFrames];
    int   frame = 0;
    float animationTimer = 0.f;
    float frameDelay = 0.2f;  
    float zigMinY, zigMaxY;
    int   vertDir = 1;    

public:
    BeeBot(float x, float y,
        float patrolStartX, float patrolEndX,
        float _zigMinY, float _zigMaxY)
        : Enemy(x, y, patrolStartX, patrolEndX),
        zigMinY(_zigMinY), zigMaxY(_zigMaxY)
    {
        for (int i = 0; i < maxFrames; ++i) {
            string path = "Data/beebot-" + to_string(i+1) + ".png";
            if (!frames[i].loadFromFile(path))
                cerr << "Failed to load " << path << "\n";
            frames[i].setSmooth(false);
        }
        sprite.setOrigin(0.f, 0.f);
        sprite.setTexture(frames[0]);
        sprite.setScale(2.f, 2.f);

        width = frames[0].getSize().x * 2.f;
        height = frames[0].getSize().y * 2.f;
    }

    void update(float playerX, float playerY, char** layout, int height, int width) override {
        x += speed * direction;
        if (x < patrolStart) {
            x = patrolStart; direction = 1;
        }
        else if (x + width > patrolEnd) {
            x = patrolEnd - width; direction = -1;
        }

        y += speed * vertDir;
        if (y < zigMinY) {
            y = zigMinY; vertDir = 1;
        }
        else if (y + height > zigMaxY) {
            y = zigMaxY - height; vertDir = -1;
        }

        animationTimer += 1.f / 60.f;
        if (animationTimer >= frameDelay) {
            animationTimer -= frameDelay;
            frame = (frame + 1) % maxFrames;
            sprite.setTexture(frames[frame]);
            sprite.setScale(2.f, 2.f);
            sprite.setOrigin(0.f, 0.f);
            width = frames[frame].getSize().x * 2.f;

        }

        sprite.setPosition(x, y);
    }

    ~BeeBot() override {
        cout << "BeeBot destroyed\n";
    }
};
