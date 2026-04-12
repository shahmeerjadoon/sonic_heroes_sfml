#include <SFML/Graphics.hpp>

using namespace std;
using namespace sf;

class Projectile {
private:
    Sprite sprite;
    Texture texture;
    float x, y;
    float dx, dy;
    float speed = 8.0f;
    float maxDistance = 300.0f;
    float traveled = 0.0f;
    bool active = false;

public:
    Projectile() {
        if (!texture.loadFromFile("Data/bullet.png")) {
            cerr << "Failed to load bullet texture\n";
        }
        sprite.setTexture(texture);
        sprite.setScale(1.f, 1.f);
        sprite.setOrigin(texture.getSize().x / 2.f, texture.getSize().y / 2.f);
        cout << "Bullet texture size: " << texture.getSize().x << "x" << texture.getSize().y << "\n";
    }

    void fire(float startX, float startY, float targetX, float targetY) {
        x = startX;
        y = startY;
        float angle = atan2(targetY - startY, targetX - startX);
        dx = cos(angle);
        dy = sin(angle);
        traveled = 0.0f;
        active = true;
        sprite.setPosition(x, y);
    }

    void update(float deltaTime) {
        if (!active) return;
        float distanceThisFrame = speed * 60.0f * deltaTime;
        x += dx * distanceThisFrame;
        y += dy * distanceThisFrame;
        traveled += distanceThisFrame;
        cout << "Bullet traveled: " << traveled << " / " << maxDistance << "\n";
        if (traveled >= maxDistance) {
            active = false;
            cout << "Bullet deactivated (reached max distance)\n";
        }
        sprite.setPosition(x, y);
    }

    bool checkCollision(float playerX, float playerY, float playerWidth, float playerHeight) {
        if (!active) return false;

        float bulletWidth = texture.getSize().x * sprite.getScale().x;
        float bulletHeight = texture.getSize().y * sprite.getScale().y;

        float bulletLeft = x - bulletWidth / 2;
        float bulletRight = x + bulletWidth / 2;
        float bulletTop = y - bulletHeight / 2;
        float bulletBottom = y + bulletHeight / 2;

        float playerLeft = playerX;
        float playerRight = playerX + playerWidth;
        float playerTop = playerY;
        float playerBottom = playerY + playerHeight;

        bool collision = !(bulletRight < playerLeft || 
                          bulletLeft > playerRight || 
                          bulletBottom < playerTop || 
                          bulletTop > playerBottom);

        if (collision) {
            active = false; 
            cout << "Player hit\n";
        }

        return collision;
    }

    void draw(RenderWindow& window, float offsetX) {
        if (active) {
            sprite.setPosition(x - offsetX, y);
            window.draw(sprite);
        }
    }

    bool isActive() const {
        return active;
    }

    void deactivate() {
        active = false;
    }

    float getX() const {
        return x;
    }

    float getY() const {
        return y;
    }
};