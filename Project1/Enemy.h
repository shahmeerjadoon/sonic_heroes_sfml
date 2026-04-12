#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>

using namespace std;
using namespace sf;

class Enemy {
protected:
    float x, y;
    float width, height;
    float speed;
    int direction;
    float patrolStart, patrolEnd;
    Sprite sprite;
    Texture texture;
    bool dead = false;

public:
    Enemy(float startX, float startY, float patrolStartX, float patrolEndX, float w = 34 * 2, float h = 49 * 2, float spd = 1.0f) : x(startX), y(startY), patrolStart(patrolStartX), patrolEnd(patrolEndX), width(w), height(h), speed(spd), direction(1) {
    }

    virtual void update(float playerX, float playerY, char** layout = nullptr, int height = 0, int width = 0) {
        x += speed * direction;

        if (x < patrolStart) {
            x = patrolStart;
            direction = 1;
        }
        else if (x + width > patrolEnd) {
            x = patrolEnd - width;
            direction = -1;
        }

        sprite.setPosition(x, y);
    }

    virtual void draw(RenderWindow& window, float offsetX) {
        sprite.setPosition(x - offsetX, y);
        window.draw(sprite);
    }

    virtual void checkCollision(Player& p,int& score) {
        if (p.getX() < x + width &&
            p.getX() + p.getWidth() > x &&
            p.getY() < y + height &&
            p.getY() + p.getHeight() > y) {
            if (p.getOnGround() == false) {
                cout << "Enemy killed!" << endl;
                cout << "Score: " << score << endl;
				score += 100;
                dead = true;

            }
            else {
                if (p.Damage(score)) { 
                    if (p.getX() < x && !p.isSpecialActive()) {
                        cout << p.isSpecialActive() << endl;
                        p.setvelocityX(-120.0f);
                    }
                    else if (p.getX() > x && !p.isSpecialActive()) {
                        cout << p.isSpecialActive() << endl;
                        p.setvelocityX(120.0f);
                    } 
                }
            }
        }
    }

    bool shouldBeDestroyed() const { return dead; }

    virtual ~Enemy() {}

    virtual bool isDead() {
        return false;
    }
};
