// CrabMeat.h
#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include "Enemy.h"
#include "Projectile.h"

using namespace std;
using namespace sf;

class CrabMeat : public Enemy {
private:
    static const int maxFrames = 10;
    Texture frames[maxFrames];
    int   frame = 0;
    float animationTimer = 0.f;
    float frameDelay = 0.4f;
	Projectile bullet;
    float fireCooldown = 0.f;
    const float cooldownTime = 2.f; 
    float detectRadius = 250.f;

public:
    CrabMeat(float x, float y, float patrolStartX, float patrolEndX) : Enemy(x, y, patrolStartX, patrolEndX)
    {
        for (int i = 0; i < maxFrames; ++i) {
            string path = "Data/crabmeat-" + to_string(i) + ".png";
            if (!frames[i].loadFromFile(path))
                cerr << "Failed to load " << path << "\n";
        }

        sprite.setTexture(frames[0]);
        sprite.setScale(2.f, 2.f);
        bullet = Projectile();

        width = frames[0].getSize().x * 2.f;
        height = frames[0].getSize().y * 2.f;
    }

    void update(float playerX, float playerY, char** layout, int height, int width) override {
        //cout << "CrabMeat Update Called!" << endl;
        float dx = playerX - (x + width / 2);
        float dy = playerY - (y + height / 2);
        float distSq = dx * dx + dy * dy;
        //cout << "Crab X: " << (int)x / 64 << ", Crab Y: " << (int)y / 64 << endl;

        x += speed * direction;

        int gridX = (int)x / 64;
        int gridY = (int)y / 64;

        bool reverseDirection = false;
        if (direction == 1) { 
            int checkX = gridX + 1; 
            int checkY = gridY;     
            int ledgeY = gridY + 1;
            if (checkX >= 0 && checkX < width && checkY >= 0 && checkY < height) {
                //cout << "Crab X: " << (int)x / 64 << ", Crab Y: " << (int)y / 64 << endl;
                //cout << "Ledge X: " << checkX << ", Ledge Y: " << ledgeY << endl;
                //cout << "Height: " << height << ", Width: " << width << endl;
                //cout << "Layout:" << layout[ledgeY][checkX] << endl;
                if (layout[checkY][checkX] == 'w' || (ledgeY < height && layout[ledgeY][checkX] == 's')) {
                    reverseDirection = true;
                    direction = -1;
                    //cout << "Crab X: " << (int)x / 64 << ", Crab Y: " << (int)y / 64 << endl;
                    //cout << "Reverse right: Wall or ledge at (" << checkX << ", " << ledgeY << ")" << endl;
                }
            }
        }
        else if (direction == -1) { 
            int checkX = gridX - 1; 
            int checkY = gridY;    
            int ledgeY = gridY + 1; 
            if (checkX >= 0 && checkX < width && checkY >= 0 && checkY < height) {
                if (layout[checkY][checkX] == 'w' || (ledgeY < height && layout[ledgeY][checkX] == 's')) {
                    reverseDirection = true;
                    direction = 1;
                    //cout << "Crab X: " << (int)x / 64 << ", Crab Y: " << (int)y / 64 << endl;
                    //cout << "Reverse left: Wall or ledge at (" << checkX << ", " << ledgeY << ")" << endl;
                }
            }
        }

        if (!reverseDirection) {
            if (x < patrolStart) {
                x = patrolStart;
                direction = 1;
            }
            else if (x + width > patrolEnd) {
                x = patrolEnd - width;
                direction = -1;
            }
        }

        animationTimer += 1.f / 60.f;
        if (animationTimer >= frameDelay) {
            animationTimer -= frameDelay;
            frame = (frame + 1) % maxFrames;
            sprite.setTexture(frames[frame]);
        }

        sprite.setPosition(x, y);
    }

    ~CrabMeat() override {
        cout << "CrabMeat destroyed\n";
    }

};
