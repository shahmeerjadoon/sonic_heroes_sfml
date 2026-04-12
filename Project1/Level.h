#include <iostream>

#include <fstream>

#include <SFML/Graphics.hpp>

#include <SFML/Audio.hpp>

#include <SFML/Window.hpp>

#include "PowerUp.h"

#include "ExtraLife.h"

#include "Ring.h"

#include "Obstacle.h"

#include "Spike.h"

#include "Crabmeat.h"

#include "BeeBot.h"

#include "MotoBug.h"

#include "BatBrain.h"

#include "EnemyManager.h"

#include "Collectable.h"

#include "Boss.h"

using namespace std;
using namespace sf;



//#include "Platform.h"

class Level {

private:

    int width;

    int height;

    int cellSize;

    char** layout;

    Texture wallTexture;

    Sprite wallSprite;

    Texture borderTexture;

    Sprite borderSprite;

    static const int maxItems = 50;

    Collectable* items[maxItems];

    int itemCount = 0;

    static const int maxObstacles = 50;

    Obstacle* obstacles[maxObstacles];

    int obstacleCount = 0;

    EnemyManager enemyManager;

    int totalRings = 0;

    int collectedRings = 0;

    int bossIndex = -1;



public:

    Level(int width, int height, int cellSize)

        : width(width), height(height), cellSize(cellSize) {

        layout = new char* [height];

        for (int i = 0; i < height; ++i) {

            layout[i] = new char[width] {};

        }

        if (width == 200) {

            if (!wallTexture.loadFromFile("Data/brick2.png")) {

                cerr << "Error: failed to load brick2.png\n";

            }

            wallSprite.setTexture(wallTexture);

            if (!borderTexture.loadFromFile("Data/brick1.png")) {

                cerr << "Error: failed to load brick1.png\n";

            }

            borderSprite.setTexture(borderTexture);

        }

        else if (width == 250) {

            if (!wallTexture.loadFromFile("Data/brick4.jpg")) {

                cerr << "Error: failed to load brick2.png\n";

            }

            wallSprite.setTexture(wallTexture);

            if (!borderTexture.loadFromFile("Data/brick5.png")) {

                cerr << "Error: failed to load brick1.png\n";

            }

            borderSprite.setTexture(borderTexture);

        }

        else {

            if (!wallTexture.loadFromFile("Data/brick7.png")) {

                cerr << "Error: failed to load brick2.png\n";

            }

            wallSprite.setTexture(wallTexture);

            if (!borderTexture.loadFromFile("Data/brick6.png")) {

                cerr << "Error: failed to load brick1.png\n";

            }

            borderSprite.setTexture(borderTexture);

        }



    }



    ~Level() {

        for (int i = 0; i < height; ++i) {

            delete[] layout[i];

        }

        delete[] layout;



        for (int i = 0; i < itemCount; ++i) {

            delete items[i];

        }

        for (int i = 0; i < obstacleCount; ++i) {

            delete obstacles[i];

        }

    }



    void loadLayoutFromFile(const string& filename, int layoutId) {

        ifstream file(filename);

        if (!file.is_open()) {

            cerr << "Error: could not open " << filename << "\n";

            return;

        }



        string line;

        int currentLevel = 0;

        int row = 0;



        const int cellSize = 64;



        while (getline(file, line)) {

            if (line == "---") {

                currentLevel++;

                row = 0;

                continue;

            }



            if (currentLevel == layoutId) {

                if (row < height) {

                    for (int col = 0; col < width && col < (int)line.size(); ++col) {

                        char tile = line[col];

                        layout[row][col] = tile;



                        float x = col * cellSize;

                        float y = row * cellSize;



                        if (tile == 'z') {

                            obstacles[obstacleCount++] = new Spike(x, y);

                            layout[row][col] = ' ';



                        }

                        else if (tile == 'p') {

                            layout[row][col] = 'p';

                        }

                        else if (tile == 'w') {

                            layout[row][col] = 'w';

                        }

                        else if (tile == 'r') {

                            items[itemCount++] = new Ring(x, y);

                            totalRings++;

                        }

                        else if (tile == 'e') {

                            items[itemCount++] = new ExtraLife(x, y);

                        }

                        else if (tile == 'i') {

                            items[itemCount++] = new PowerUp(x, y);

                        }

                        else if (tile == 'b') {

                            enemyManager.addEnemy(new BeeBot(

                                x, y,

                                col * cellSize,

                                (col + 5) * cellSize,

                                row * cellSize,

                                (row + 3) * cellSize

                            ));

                        }

                        else if (tile == 'm') {

                            enemyManager.addEnemy(new MotoBug(

                                x, y,

                                col * cellSize,

                                (col + 3) * cellSize,

                                (row + 5) * cellSize

                            ));

                            layout[row][col] = ' ';

                        }

                        else if (tile == 'c') {

                            enemyManager.addEnemy(new CrabMeat(

                                x, y,

                                col * cellSize,

                                (col + 16) * cellSize

                            ));

                        }

                        else if (tile == 'k') {

                            enemyManager.addEnemy(new BatBrain(x, y,

                                col * cellSize,

                                (col + 5) * cellSize,

                                row * cellSize,

                                (row + 3) * cellSize

                            ));

                        }

                        else if (tile == 'x') {

                            bossIndex = enemyManager.getEnemyCount();

                            enemyManager.addEnemy(new Boss(

                                x, y,

                                col * cellSize,

                                (col + 16) * cellSize,

                                layout,

                                height,

                                width

                            ));

                        }



                        else {

                            layout[row][col] = 's';

                        }

                    }

                    row++;

                }

            }

        }



        file.close();

    }

    /*

    void loadLayout(int layoutId = 0) {

        // Clear layout

        for (int i = 0; i < height; ++i)

            for (int j = 0; j < width; ++j)

                layout[i][j] = ' ';



        if (layoutId == 0) {  // Level 1

            // Ground and walls

            for (int i = 0; i < width; ++i) layout[10][i] = 'w';  // Bottom row (ground)

            layout[9][7] = 'w';  // Wall in the middle

            layout[8][5] = 'w'; layout[8][6] = 'w'; layout[8][7] = 'w'; layout[8][8] = 'w';  // Left wall (jump section)

            layout[8][30] = 'w'; layout[8][31] = 'w'; layout[8][32] = 'w'; layout[8][33] = 'w';  // Right wall (jump section)



            // Flying section (gap with flying area)

            layout[6][10] = 'w'; layout[6][11] = 'w'; layout[6][12] = 'w';  // Left flying wall

            layout[6][20] = 'w'; layout[6][21] = 'w'; layout[6][22] = 'w';  // Right flying wall

        }

        else if (layoutId == 1) {  // Level 2

            // Ground and walls

            for (int i = 0; i < width; ++i) layout[10][i] = 'w';  // Bottom row (ground)

            layout[9][10] = 'w'; layout[9][15] = 'w'; layout[9][20] = 'w'; // Multiple vertical walls



            // Flying section (longer gap requiring flying)

            layout[6][10] = 'w'; layout[6][11] = 'w'; layout[6][12] = 'w';  // Left flying wall

            layout[6][50] = 'w'; layout[6][51] = 'w'; layout[6][52] = 'w';  // Right flying wall

            layout[6][30] = 'w'; layout[6][31] = 'w'; layout[6][32] = 'w';  // Center flying wall



            // Platforming area

            layout[8][30] = 'w'; layout[8][35] = 'w'; layout[8][40] = 'w'; // Platforms across the level

        }

        else if (layoutId == 2) {  // Level 3

            // Ground and walls

            for (int i = 0; i < width; ++i) layout[10][i] = 'w';  // Bottom row (ground)

            layout[9][5] = 'w'; layout[9][20] = 'w'; layout[9][35] = 'w'; layout[9][50] = 'w'; // Vertical walls across



            // Flying section (large gap with flying platforms)

            layout[6][10] = 'w'; layout[6][15] = 'w'; layout[6][20] = 'w'; // Left flying wall

            layout[6][30] = 'w'; layout[6][40] = 'w'; layout[6][50] = 'w'; // Right flying wall



            // Platforms for jumping and maneuvering

            layout[8][15] = 'w'; layout[8][18] = 'w'; layout[8][25] = 'w';  // Platform section in the middle

            layout[7][40] = 'w'; layout[7][45] = 'w'; // Another platform in the upper part

        }

    }





    void loadItems(int layoutId = 0) {

        // Can be max 20!!

        itemCount = 0;



        if (layoutId == 0) {  // Level 1

            // Place rings

            items[itemCount++] = new Ring(50, 500);   // Ring 1

            items[itemCount++] = new Ring(120, 450);  // Ring 2

            items[itemCount++] = new Ring(180, 400);  // Ring 3



            // PowerUp and Extra Life

            items[itemCount++] = new PowerUp(100, 300);  // Power-Up after the flying section

            items[itemCount++] = new ExtraLife(150, 200); // Extra Life above the platform

        }

        else if (layoutId == 1) {  // Level 2

            // Rings

            items[itemCount++] = new Ring(100, 500);  // Ring 1

            items[itemCount++] = new Ring(160, 450);  // Ring 2

            items[itemCount++] = new Ring(220, 380);  // Ring 3

            items[itemCount++] = new Ring(300, 320);  // Ring 4



            // PowerUp and Extra Life

            items[itemCount++] = new PowerUp(200, 300);  // Power-Up near the platforms

            items[itemCount++] = new ExtraLife(260, 200); // Extra Life in the air above the platform

        }

        else if (layoutId == 2) {  // Level 3



            // Rings

            items[itemCount++] = new Ring(50, 500);   // Ring 1

            items[itemCount++] = new Ring(120, 450);  // Ring 2

            items[itemCount++] = new Ring(180, 380);  // Ring 3

            items[itemCount++] = new Ring(250, 300);  // Ring 4

            items[itemCount++] = new Ring(300, 200);  // Ring 5



            // PowerUps

            items[itemCount++] = new PowerUp(150, 250);  // Power-Up near a platform

            items[itemCount++] = new PowerUp(220, 100);  // Power-Up near a flying section



            // Extra Life

            items[itemCount++] = new ExtraLife(320, 100);  // Extra Life above the final platform

        }

    }



    void loadObstacles(int layoutId = 0) {

        obstacleCount = 0;

        if (layoutId == 0) {

            obstacles[obstacleCount++] = new Spike(420, 580);

            //obstacles[obstacleCount++] = new Platform(400, 500, 128);

        }

        // Add more per level

    }



    void loadEnemies(int layoutId = 0) {

        enemyCount = 0;

        if (layoutId == 0) {

            enemies[enemyCount++] = new CrabMeat(600, 770, 600, 1000);

            enemies[enemyCount++] = new BeeBot(300.f, 200.f, 300.f, 800.f, 150.f, 400.f);

            enemies[enemyCount++] = new MotoBug(800.f, 778.f, 380.f, 720.f, 250.f);

            enemies[enemyCount++] = new BatBrain( 300.f, 200.f, 300.f, 800.f, 150.f, 400.f, 250.f);

        }

        // Add more as needed

    }

    */



    void drawItems(RenderWindow& window, float offsetX) {

        for (int i = 0; i < itemCount; ++i) {

            items[i]->draw(window, offsetX);

        }

    }



    void drawObstacles(RenderWindow& window, float offsetX) {

        for (int i = 0; i < obstacleCount; ++i)

            obstacles[i]->draw(window, offsetX);

    }



    void checkObstacleCollision(Player& player, int& score) {

        for (int i = 0; i < obstacleCount; ++i)

            if (obstacles[i]->checkCollision(player, score)) {

            }

    }





    void checkItemCollection(Player& p, int& score) {

        for (int i = 0; i < itemCount; ++i) {

            items[i]->checkCollision(p, score, collectedRings);

        }

    }



    void drawEnemies(RenderWindow& window, float offsetX) {

        enemyManager.drawEnemies(window, offsetX);

    }



    void updateEnemies(float playerX, float playerY) {

        enemyManager.updateEnemies(playerX, playerY, layout, height, width);

    }



    void checkEnemyCollision(Player& p, int& score) {

        enemyManager.checkEnemyCollision(p, score);

    }



    void draw(RenderWindow& window, float offsetX) {

        for (int i = 0; i < height; ++i) {

            for (int j = 0; j < width; ++j) {

                if (layout[i][j] == 'w') {

                    wallSprite.setPosition(j * cellSize - offsetX, i * cellSize);

                    window.draw(wallSprite);

                }

                else if (layout[i][j] == 'p') {

                    borderSprite.setPosition(j * cellSize - offsetX, i * cellSize);

                    window.draw(borderSprite);

                }

            }

        }

        drawItems(window, offsetX);

        drawObstacles(window, offsetX);

        drawEnemies(window, offsetX);

    }



    char** getLayout() const {

        return layout;

    }



    int getWidth() const { return width; }

    int getHeight() const { return height; }

    int getCellSize() const { return cellSize; }

    void resetRingCount() {

        totalRings = 0;

    }



    bool levelfinished(Player& p, int Index) {

        int endX = width - 2;

        int endY = height - 2;



        if (p.getX() > endX * 64 - 128 && p.getY() > endY * 64 - 128 && Index != 3) {

            if (collectedRings == totalRings) {

                return true;

            }

        }

        else if (Index = 2) {

            if (/*enemyManager.getEnemy(bossIndex)->isDead() */ 1) {

                cout << "we won" << endl;

                //return true;

            }

        }

        return false;

    }



    bool areAllRingsCollected() const {

    }

};