#pragma once
#include <SFML/Audio.hpp>
#include <SFML/Window.hpp>
#include <SFML/Graphics.hpp>
#include <iostream>

using namespace sf;
using namespace std;

class Collectable {
protected:
    float x, y;
    bool collected;
    Texture texture;
    Sprite sprite;
    int width = 64, height = 64;

public:
    Collectable(float xPos, float yPos) : x(xPos), y(yPos), collected(false) {}

    virtual ~Collectable() {}

    virtual void loadTexture(const string& path) {
        if (!texture.loadFromFile(path)) {
            cerr << "Failed to load texture: " << path << endl;
        }
        else {
            Vector2u texSize = texture.getSize();
            cout << "Texture loaded: " << path << " (" << texSize.x << "x" << texSize.y << ")\n";

            sprite.setTexture(texture);
            sprite.setPosition(x, y);

            sprite.setScale(
                static_cast<float>(width) / texSize.x,
                static_cast<float>(height) / texSize.y
            );
        }
    }

    virtual void draw(RenderWindow& window, float offsetX) {
        if (!collected) {
            sprite.setPosition(x - offsetX, y); 
            window.draw(sprite);
        }
    }

    virtual void checkCollision(Player& p, int& score, int& collectedRings) {
        if (!collected &&
            x < p.getX() + p.getWidth() &&
            x + width > p.getX() &&
            y < p.getY() + p.getHeight() &&
            y + height > p.getY()) {
            collected = true;
            onCollect(p, score, collectedRings);
        }
    }

    virtual void onCollect(Player& player, int& score, int& collectedRings) = 0; 
};
