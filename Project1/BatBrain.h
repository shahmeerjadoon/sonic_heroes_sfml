#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include "Enemy.h"

using namespace std;
using namespace sf;

class BatBrain : public Enemy {
private:
    static const int maxFrames = 8;
    Texture frames[maxFrames];
    int     frame = 0;
    float   animationTimer = 0.f;
    float   frameDelay = 0.2f;  

    float zigMinY, zigMaxY;
    int   vertDir = 1;         

    float detectRadius;         
    float homeX, homeY;        
    int   state = 0;            
    const float homeEpsilon = 2.f;

public:
    BatBrain(float x, float y,
        float patrolStartX, float patrolEndX,
        float _zigMinY, float _zigMaxY,
        float _detectRadius = 250.f)
        : Enemy(x, y, patrolStartX, patrolEndX),
        zigMinY(_zigMinY), zigMaxY(_zigMaxY),
        detectRadius(_detectRadius),
        homeX(x), homeY(y)
    {
        for (int i = 0; i < maxFrames; ++i) {
            string path = "Data/batbrain-" + to_string(i + 1) + ".png";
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

    // Call this each frame with player coords
    void update(float playerX, float playerY) {
        float cx = x + width * 0.5f, cy = y + height * 0.5f;
        float dx = playerX - cx;
        float dy = playerY - cy;
        float distSq = dx * dx + dy * dy;

        // state transitions
        if (state == 0) { // Patrol
            if (distSq <= detectRadius * detectRadius) {
                state = 1;  // start chase
            }
        }
        else if (state == 1) { // Chase
            if (distSq > detectRadius * detectRadius) {
                state = 2;  // lost player, return
            }
        }
        else { // Return
            float homeDx = homeX - x;
            float homeDy = homeY - y;
            if ((homeDx * homeDx + homeDy * homeDy) < homeEpsilon * homeEpsilon) {
                state = 0;
                x = homeX; y = homeY;
                direction = 1; vertDir = 1;
            }
        }

        // behavior per state
        if (state == 1) {
            // Chase: move on both axes toward player
            direction = (dx > 0 ? 1 : -1);
            x += speed * direction;
            vertDir = (dy > 0 ? 1 : -1);
            y += speed * vertDir;
        }
        else {
            // Patrol or Return
            if (state == 0) {
                // Patrol horizontal
                x += speed * direction;
                if (x < patrolStart) { x = patrolStart;  direction = 1; }
                else if (x + width > patrolEnd) { x = patrolEnd - width; direction = -1; }
            }
            else {
                // Return horizontal
                float homeDx = homeX - x;
                direction = (homeDx > 0 ? 1 : -1);
                x += speed * direction;
            }
            if (state == 0) {
                // Patrol vertical zig-zag
                y += speed * vertDir;
                if (y < zigMinY) {
                    y = zigMinY; vertDir = 1;
                }
                else if (y + height > zigMaxY) {
                    y = zigMaxY - height; vertDir = -1;
                }
            }
            else {
                // Return vertical
                float homeDy = homeY - y;
                vertDir = (homeDy > 0 ? 1 : -1);
                y += speed * vertDir;
            }
        }

        // animate
        animationTimer += 1.f / 60.f;
        if (animationTimer >= frameDelay) {
            animationTimer -= frameDelay;
            frame = (frame + 1) % maxFrames;
            sprite.setTexture(frames[frame]);
            sprite.setScale(2.f, 2.f);
        }

        sprite.setPosition(x, y);
    }

    ~BatBrain() override {
        cout << "BatBrain destroyed\n";
    }

};
