#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include "Enemy.h"

using namespace std;
using namespace sf;

class MotoBug : public Enemy {
private:
    static const int maxFrames = 6;
    Texture frames[maxFrames];
    int frame = 0;
    float animationTimer = 0.f;
    float frameDelay = 0.15f;

    float detectRadius;
    float homeX;
    float state = 0;            // 0 will Patrol, 1 will Chase, 2 will Return
    const float homeEpsilon = 2.f;

public:
    MotoBug(float x, float y, float patrolStartX, float patrolEndX,float _detectRadius = 400.f) : Enemy(x, y, patrolStartX, patrolEndX),
        detectRadius(_detectRadius),
        homeX(x)
    {
        for (int i = 0; i < maxFrames; ++i) {
            string path = "Data/motobug-" + to_string(i) + ".png";
            if (!frames[i].loadFromFile(path))
                cerr << "Failed to load " << path << "\n";
            frames[i].setSmooth(false);
        }

        sprite.setTexture(frames[0]);
        sprite.setScale(2.f, 2.f);
        width = frames[0].getSize().x * 2.f;
        height = frames[0].getSize().y * 2.f;
        direction = 1;
    }

    void update(float playerX, float playerY, char** layout, int height, int width) {
        float cx = x + width * 0.5f;
        float dx = playerX - cx;
        float distSq = dx * dx;
        int gridX = (int)x / 64;
        int gridY = (int)y / 64;

        bool reverseDirection = false;
        if (direction == 1) {
            int checkX = gridX + 1; 
            int checkY = gridY;    
            int ledgeY = gridY + 1;
            if (checkX >= 0 && checkX < width && checkY >= 0 && checkY < height) {
                if (layout[checkY][checkX] == 'w' || (ledgeY < height && layout[ledgeY][checkX] == 's')) {
                    state = 2;
                }
            }
        }
        else if (direction == -1) { 
            int checkX = gridX - 1; 
            int checkY = gridY;    
            int ledgeY = gridY + 1;
            if (checkX >= 0 && checkX < width && checkY >= 0 && checkY < height) {
                if (layout[checkY][checkX] == 'w' || (ledgeY < height && layout[ledgeY][checkX] == 's')) {
                    state = 2;
                }
            }
        }
        if (1) {
            if (state == 0) {             
                if (distSq <= detectRadius * detectRadius) {
                    state = 1;          
                }
                else {
                    x += speed * direction;
                    if (x < patrolStart) { x = patrolStart;  direction = 1; }
                    else if (x + width > patrolEnd) { x = patrolEnd - width; direction = -1; }
                }
            }
            else if (state == 1) {        
                if (distSq > detectRadius * detectRadius) {
                    state = 2;           
                }
                else {
                    direction = (dx > 0) ? 1 : -1;
                    x += speed * direction;
                }
            }
            else{ 
                float homeDx = homeX - x;
                direction = (homeDx > 0) ? 1 : -1;
                x += speed * direction;

                if (abs(homeDx) < homeEpsilon) {
                    x = homeX;
                    state = 0;         
                    direction = 1;
                }
            }
        }

        animationTimer += 1.f / 60.f;
        if (animationTimer >= frameDelay) {
            animationTimer -= frameDelay;
            frame = (frame + 1) % maxFrames;
            sprite.setTexture(frames[frame]);
            sprite.setScale(2.f, 2.f);
        }

        sprite.setPosition(x, y);
    }

    bool checkObstacles(char** layout, int layoutWidth, int layoutHeight) {
        int tileX = static_cast<int>((x + width / 2) / 64); 
        int tileY = static_cast<int>((y + height) / 64);    
        if (tileX < 0 || tileX >= layoutWidth || tileY < 0 || tileY >= layoutHeight)
            return true;

        if (direction == 1) { 
            if (tileX + 1 >= layoutWidth || layout[tileY][tileX + 1] == 'w' || layout[tileY + 1][tileX + 1] != 's')
                return true;
        }
        else {
            if (tileX - 1 < 0 || layout[tileY][tileX - 1] == 'w' || layout[tileY + 1][tileX - 1] != 's')
                return true;
        }

        return false;
    }

    ~MotoBug() override {
        cout << "MotoBug destroyed\n";
    }
};
