#pragma once
#include "Enemy.h"
#include "Player.h"
#include <SFML/System/Clock.hpp>

using namespace std;
using namespace sf;

class Boss : public Enemy {
private:
    Clock timer;
    Clock animationTimer;

    bool diving = false;
    float diveSpeed = 4.0f;
    float originalY;
    char** level;
    int levelHeight, levelWidth;
    const int cellSize = 64;
    int hits = 0;
    Texture textures[3];   
    int currentFrame = 1;    
    float animationInterval = 0.3f;
    Clock invincibilityClock;
    bool isInvincible = false;

public:
    Boss(float startX, float startY, float patrolStartX, float patrolEndX,
        char** layout, int h, int w)
        : Enemy(startX, startY, patrolStartX, patrolEndX, 190, 100, 2.0f),
        level(layout), levelHeight(h), levelWidth(w) {

        originalY = startY;

        if (!textures[0].loadFromFile("Data/boss0.png") ||
            !textures[1].loadFromFile("Data/boss1.png") ||
            !textures[2].loadFromFile("Data/boss2.png")) {
            cerr << "Failed to load boss textures!\n";
        }

        sprite.setTexture(textures[1]);
        sprite.setScale(1.0f, 1.0f);
    }

    void update(float playerX, float playerY, char** layout = nullptr, int h = 0, int w = 0) override {
        if (diving) {
            sprite.setTexture(textures[0]); 

            if (y < playerY) {
                y += diveSpeed;
            }
            else {
                int tileX = (int)((playerX) / cellSize);
                int tileY = (int)((playerY) / cellSize);
				cout << "Boss diving at tile: " << tileX << ", " << tileY  + 2<< endl;
                if (tileY >= 0 && tileY < levelHeight && tileX  >= 0 && tileX < levelWidth) {
                    level[tileY + 2][tileX] = 's';
                }
                diving = false;
                y = originalY;
                timer.restart();
                animationTimer.restart();
            }
        }
        else {
            x += speed * direction;

            if (x < patrolStart) {
                x = patrolStart;
                direction = 1;
            }
            else if (x + width > patrolEnd) {
                x = patrolEnd - width;
                direction = -1;
            }

            if (animationTimer.getElapsedTime().asSeconds() >= animationInterval) {
                currentFrame = (currentFrame == 1) ? 2 : 1;
                sprite.setTexture(textures[currentFrame]);
                animationTimer.restart();
            }

            if (timer.getElapsedTime().asSeconds() >= 20) {
                diving = true;
                x = playerX;
            }
        }

        sprite.setPosition(x, y);
    }

    void checkCollision(Player& p, int& score) override {
        if (p.getX() < x + width &&
            p.getX() + p.getWidth() > x &&
            p.getY() < y + height &&
            p.getY() + p.getHeight() > y) {

            if (p.getOnGround()) {
                p.Damage(score);
            }
            else {
                if (!isInvincible) {
                    cout << "Boss hit!" << endl;
                    hits++;
                    score += 30;
                    cout << "Hits: " << hits << endl;

                    isInvincible = true;
                    invincibilityClock.restart();
                }
            }
        }

        if (isInvincible && invincibilityClock.getElapsedTime().asSeconds() >= 1.0f) {
            isInvincible = false;
        }

        if (hits == 20) {
            cout << "Boss defeated!" << endl;
            dead = true;
        }
    }

    bool isDead() override {
        if (hits >= 20) {
            return true;
        }
        else
        {
            return false;
        }
    }
};
