#pragma once
#include <SFML/Graphics.hpp>
#include "Enemy.h"

using namespace std;
using namespace sf;


class EnemyManager {
private:
    int maxEnemies;
    Enemy** enemies;
    int enemyCount;

public:
    EnemyManager(int mE = 4) :maxEnemies(mE), enemies(new Enemy* [maxEnemies]), enemyCount(0) {
        for (int i = 0; i < maxEnemies; ++i) {
            enemies[i] = nullptr;
        }
    }

    ~EnemyManager() {
        for (int i = 0; i < enemyCount; ++i) {
            delete enemies[i];
        }

    }

    void addEnemy(Enemy* enemy) {
        if (enemyCount < maxEnemies) {
            enemies[enemyCount++] = enemy;
        }
        else {
            int newSize = maxEnemies + 1;
            Enemy** newArray = new Enemy * [newSize];

            for (int i = 0; i < newSize; ++i) {
                newArray[i] = nullptr;
            }

            for (int i = 0; i < enemyCount; ++i) {
                newArray[i] = enemies[i];
            }

            delete[] enemies;

            enemies = newArray;
            maxEnemies = newSize;

            enemies[enemyCount] = enemy;
            enemyCount++;
        }
    }

    void drawEnemies(RenderWindow& window, float offsetX) {
        for (int i = 0; i < enemyCount; ++i) {
            enemies[i]->draw(window, offsetX);
        }
    }

    void updateEnemies(float playerX, float playerY, char** layout, int height, int width) {
        for (int i = 0; i < enemyCount; ++i) {
            BatBrain* bc = dynamic_cast<BatBrain*>(enemies[i]);
            if (bc) bc->update(playerX, playerY);
            else {
                MotoBug* mb = dynamic_cast<MotoBug*>(enemies[i]);
                if (mb) mb->update(playerX, playerY, layout, height, width);
                else enemies[i]->update(playerX, playerY, layout ,height, width);
            }
        }
    }

    void checkEnemyCollision(Player& player, int& score) {
        for (int i = 0; i < enemyCount; ++i) {
            enemies[i]->checkCollision(player, score);
        }

        for (int i = 0; i < enemyCount; ) {
            if (enemies[i]->shouldBeDestroyed()) {
                delete enemies[i];
                for (int j = i; j < enemyCount - 1; ++j)
                    enemies[j] = enemies[j + 1];
                enemyCount--;
            }
            else {
                ++i;
            }
        }
    }

    int getEnemyCount() const { return enemyCount; }

	Enemy* getEnemy(int index) const {
		if (index >= 0 && index < enemyCount) {
			return enemies[index];
		}
		return nullptr;
	}
};