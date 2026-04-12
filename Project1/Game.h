#pragma once

#include <iostream>
#include <fstream>
#include <cmath>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <SFML/Window.hpp>
#include "Menu.h"
#include "Player.h"
#include "Level.h"
#include "PlayerManager.h"
#include "Sonic.h"
#include "Knuckles.h"
#include "Tails.h"
#include "SoundManager.h"

using namespace std;
using namespace sf;

class Game {
private:

    RenderWindow window;
    int screen_x;
    int screen_y;


    int score;
    int currentLevelIndex;
    int controlledPlayer;
    string playerName;

    static const int STATE_MENU = 0;
    static const int STATE_NAME_IN = 1;
    static const int STATE_PLAYING = 2;
    static const int STATE_LVL_COMPLETE = 3;
    static const int STATE_GAME_OVER = 4;
    int currentState;

    SoundManager soundmanage;
    Menu menu;
    PlayerManager manager;

    static const int NUM_LEVELS = 4;
    const int levelHeights[NUM_LEVELS] = { 15, 15, 15, 15 };
    const int levelWidths[NUM_LEVELS] = { 200, 250, 300, 200 };
    const int cell_size = 64;
    Level** levels;
    Level* currentLevel;

    Font font;
    Text namePromptText;
    Text nameInputText;
    Text levelCompleteText;
    Text scoreText;
    Text pressEnterText;
    Text hudScoreText;
    Text hudHPText;
    Text hudPlayerNameText;


    Texture layoutTex;
    Sprite layoutSprite;

    void initWindow();
    void initPlayers();
    void initLevels();
    void initText();
    void initBackground();

    void processEvents();
    void update();
    void render();
    void changeLevel(int newLevelIndex);

    void handleMenuState(Event& event);
    void handleNameInputState(Event& event);
    void handlePlayingState(Event& event);
    void handleLevelCompleteState(Event& event);
    void handleGameOverState();

    void updateMenuState();
    void updateNameInputState();
    void updatePlayingState();
    void updateLevelCompleteState();
    void updateGameOverState();

    void renderMenuState();
    void renderNameInputState();
    void renderPlayingState();
    void renderLevelCompleteState();
    void renderGameOverState();

public:
    Game();
    ~Game();

    void runGame();
};
Game::Game() :
    screen_x(1300),
    screen_y(876),
    score(0),
    currentLevelIndex(0),
    controlledPlayer(0),
    currentState(STATE_MENU),
    menu(screen_x, screen_y, &(soundmanage.lvlMus), &(soundmanage.jumpSound),
        &(soundmanage.spikeSound), &(soundmanage.coinSound), &(soundmanage.flySound),
        &(soundmanage.dashSound), &(soundmanage.breakWallSound))
{
    initWindow();
    initPlayers();
    initLevels();
    initText();
    initBackground();
}

Game::~Game() {
    for (int i = 0; i < NUM_LEVELS; ++i) {
        delete levels[i];
    }
    delete[] levels;
}

void Game::initWindow() {
    window.create(VideoMode(screen_x, screen_y), "Sonic the Hedgehog-OOP", Style::Close);
    window.setVerticalSyncEnabled(true);
    window.setFramerateLimit(60);
}

void Game::initPlayers() {
    manager.addPlayer(new Sonic);
    manager.addPlayer(new Knuckles);
    manager.addPlayer(new Tails);
    manager.Loadtextures();
}

void Game::initLevels() {
    levels = new Level * [NUM_LEVELS];

    for (int i = 0; i < NUM_LEVELS; ++i) {
        levels[i] = new Level(levelWidths[i], levelHeights[i], cell_size);
        levels[i]->loadLayoutFromFile("Data/levels.txt", i);
    }

    currentLevel = levels[currentLevelIndex];
}

void Game::initText() {
    if (!font.loadFromFile("Data/arial.ttf")) {
        cerr << "Error loading font" << endl;
    }

    namePromptText.setFont(font);
    namePromptText.setCharacterSize(30);
    namePromptText.setString("Enter Your Name:");
    namePromptText.setPosition(400, 250);
    namePromptText.setFillColor(Color::White);

    nameInputText.setFont(font);
    nameInputText.setCharacterSize(30);
    nameInputText.setPosition(400, 300);
    nameInputText.setFillColor(Color::Yellow);
    nameInputText.setString("");

    levelCompleteText.setFont(font);
    levelCompleteText.setCharacterSize(50);
    levelCompleteText.setString("Level Complete!");
    levelCompleteText.setPosition(400, 250);
    levelCompleteText.setFillColor(Color::Yellow);

    scoreText.setFont(font);
    scoreText.setCharacterSize(30);
    scoreText.setPosition(400, 350);
    scoreText.setFillColor(Color::White);

    pressEnterText.setFont(font);
    pressEnterText.setCharacterSize(30);
    pressEnterText.setString("Press Enter to continue...");
    pressEnterText.setPosition(400, 450);
    pressEnterText.setFillColor(Color::Green);

    hudScoreText.setFont(font);
    hudScoreText.setCharacterSize(24);
    hudScoreText.setFillColor(Color::White);
    hudScoreText.setOutlineColor(Color::Black);
    hudScoreText.setOutlineThickness(1.5f);

    hudHPText.setFont(font);
    hudHPText.setCharacterSize(24);
    hudHPText.setFillColor(Color::White);
    hudHPText.setOutlineColor(Color::Black);
    hudHPText.setOutlineThickness(1.5f);

    hudPlayerNameText.setFont(font);
    hudPlayerNameText.setCharacterSize(24);
    hudPlayerNameText.setFillColor(Color::Yellow);
    hudPlayerNameText.setOutlineColor(Color::Black);
    hudPlayerNameText.setOutlineThickness(1.5f);
}

void Game::initBackground() {
    if (!layoutTex.loadFromFile("Data/bg1.png")) {
        cerr << "Error: failed to load bg1.png\n";
    }
    layoutTex.setRepeated(true);
    layoutSprite.setTexture(layoutTex);
    layoutSprite.setTextureRect(IntRect(0, 0, 200 * 64, screen_x));
}

void Game::runGame() {
    while (window.isOpen()) {
        processEvents();
        update();
        render();
    }
}

void Game::processEvents() {
    Event event;
    while (window.pollEvent(event)) {
        if (event.type == Event::Closed)
            window.close();

        if (currentState == STATE_MENU) {
            handleMenuState(event);
        }
        else if (currentState == STATE_NAME_IN) {
            handleNameInputState(event);
        }
        else if (currentState == STATE_PLAYING) {
            handlePlayingState(event);
        }
        else if (currentState == STATE_LVL_COMPLETE) {
            handleLevelCompleteState(event);
        }
        else if (currentState == STATE_GAME_OVER) {
        }
    }
}

void Game::update() {
    if (currentState == STATE_MENU) {
        updateMenuState();
    }
    else if (currentState == STATE_NAME_IN) {
        updateNameInputState();
    }
    else if (currentState == STATE_PLAYING) {
        updatePlayingState();
    }
    else if (currentState == STATE_LVL_COMPLETE) {
        updateLevelCompleteState();
    }
    else if (currentState == STATE_GAME_OVER) {
        updateGameOverState();
    }
}

void Game::render() {
    window.clear();

    if (currentState == STATE_MENU) {
        renderMenuState();
    }
    else if (currentState == STATE_NAME_IN) {
        renderNameInputState();
    }
    else if (currentState == STATE_PLAYING) {
        renderPlayingState();
    }
    else if (currentState == STATE_LVL_COMPLETE) {
        renderLevelCompleteState();
    }
    else if (currentState == STATE_GAME_OVER) {
        renderGameOverState();
    }

    window.display();
}

void Game::handleMenuState(Event& event) {
    if (event.type == Event::KeyPressed) {
        if (event.key.code == Keyboard::Up)
            menu.moveUp();
        if (event.key.code == Keyboard::Down)
            menu.moveDown();
        if (event.key.code == Keyboard::Enter) {
            if (menu.isInOptionsMenu()) {
                int selectedOption = menu.getSelectedItemIndex();
                if (selectedOption == 0) { 
                    soundmanage.musicOn = !soundmanage.musicOn;
                    menu.setMusicState(soundmanage.musicOn);
                    if (soundmanage.musicOn) {
                        soundmanage.playMusic();
                    }
                    else {
                        soundmanage.pauseMusic();
                    }
                }
                else if (selectedOption == 1) { 
                    soundmanage.soundEffectsOn = !soundmanage.soundEffectsOn;
                    menu.setSoundEffectsState(soundmanage.soundEffectsOn);
                }
                else if (selectedOption == 2) {
                    menu.increaseVolume();
                }
                else if (selectedOption == 3) { 
                    menu.exitOptionsMenu();
                }
            }
            else {
                int selectedItem = menu.getSelectedItemIndex();
                if (selectedItem == 0) {
                    currentState = STATE_NAME_IN;
                    playerName = "";
                    nameInputText.setString("");
                    window.setKeyRepeatEnabled(true);
                }
                else if (menu.getSelectedItemIndex() == 1) {
                    menu.enterOptionsMenu();
                }
            }
        }
    }
}

void Game::handleNameInputState(Event& event) {
    if (event.type == Event::KeyPressed && event.key.code == Keyboard::Escape) {
        currentState = STATE_MENU;
    }
    else if (event.type == Event::KeyPressed && event.key.code == Keyboard::Enter && !playerName.empty()) {
        currentState = STATE_PLAYING;
    }
    else if (event.type == Event::TextEntered) {
        if (event.text.unicode == '\b' && !playerName.empty()) {
            playerName.pop_back();
        }
        else if (event.text.unicode < 128 && isprint(event.text.unicode) && playerName.size() < 15) {
            playerName += static_cast<char>(event.text.unicode);
        }
        nameInputText.setString(playerName);
    }
}

void Game::handlePlayingState(Event& event) {
    if (event.type == Event::KeyPressed) {
        if (event.key.code == Keyboard::Escape)
            window.close();
        else if (event.key.code == Keyboard::Tab) {
            controlledPlayer = (controlledPlayer + 1) % 3;
        }
        else if (event.key.code == Keyboard::Space) {
            manager.getPlayer(controlledPlayer)->Specialability(currentLevel->getLayout(), cell_size);
            cout << "Space key pressed for player" << controlledPlayer << endl;
        }
    }
}

void Game::handleLevelCompleteState(Event& event) {
    if (event.type == Event::KeyPressed && event.key.code == Keyboard::Enter) {
        currentLevelIndex++;
        if (currentLevelIndex >= NUM_LEVELS - 1) {
            currentState = STATE_GAME_OVER;
        }
        else {
            changeLevel(currentLevelIndex);
            currentState = STATE_PLAYING;
        }
    }
}

void Game::updateMenuState() {
}

void Game::updateNameInputState() {
}

void Game::updatePlayingState() {
    if (currentLevelIndex >= 0 && currentLevelIndex < NUM_LEVELS - 1) {
        if (levels[currentLevelIndex]->levelfinished(*manager.getPlayer(controlledPlayer), currentLevelIndex)) {
            currentState = STATE_LVL_COMPLETE;
            scoreText.setString("Score: " + to_string(score));
            manager.setPlayerPositions(100, 700);
        }
    }

    if (manager.getPlayer(controlledPlayer)->getDead()) {
        cout << "Game Over!" << endl;
        currentState = STATE_GAME_OVER;
        return;
    }

    manager.updateAll(currentLevel->getLayout(), cell_size, controlledPlayer);

    float levelWidthPx = currentLevel->getWidth() * cell_size;
    float spriteWidth = manager.getPlayer(controlledPlayer)->getWidth();
    if ((manager.getPlayer(controlledPlayer)->getX()) < 0.f)
        manager.getPlayer(controlledPlayer)->SetX(0.f);
    if (manager.getPlayer(controlledPlayer)->getX() > levelWidthPx - spriteWidth)
        manager.getPlayer(controlledPlayer)->SetX(levelWidthPx - spriteWidth);

    float halfWindow = screen_x / 2.f;
    float offsetX = 0.f;
    if (manager.getPlayer(controlledPlayer)->getX() > halfWindow) {
        offsetX = manager.getPlayer(controlledPlayer)->getX() - halfWindow;
        float maxOffset = levelWidthPx - screen_x;
        if (offsetX > maxOffset) offsetX = maxOffset;
    }

    // Handle game mechanics
    currentLevel->checkItemCollection(*manager.getPlayer(controlledPlayer), score);
    Player* player = manager.getPlayer(controlledPlayer);
    if (player) {
        currentLevel->checkObstacleCollision(*player, score);
    }
    currentLevel->updateEnemies(manager.getPlayer(controlledPlayer)->getX(),
        manager.getPlayer(controlledPlayer)->getY());
    currentLevel->checkEnemyCollision(*manager.getPlayer(controlledPlayer), score);

    // Update HUD text
    hudScoreText.setString("Score: " + to_string(score));
    hudHPText.setString("HP: " + to_string(manager.getPlayer(controlledPlayer)->getHP()));
    hudPlayerNameText.setString("Player: " + playerName);
}

void Game::updateLevelCompleteState() {
}

void Game::updateGameOverState() {
    if (Keyboard::isKeyPressed(Keyboard::Enter)) {
        window.close();
    }
}

void Game::renderMenuState() {
    menu.draw(window);
}

void Game::renderNameInputState() {
    window.draw(namePromptText);
    window.draw(nameInputText);
}

void Game::renderPlayingState() {
    float halfWindow = screen_x / 2.f;
    float levelWidthPx = currentLevel->getWidth() * cell_size;
    float offsetX = 0.f;
    if (manager.getPlayer(controlledPlayer)->getX() > halfWindow) {
        offsetX = manager.getPlayer(controlledPlayer)->getX() - halfWindow;
        float maxOffset = levelWidthPx - screen_x;
        if (offsetX > maxOffset) offsetX = maxOffset;
    }

    layoutSprite.setPosition(-offsetX, 0);
    window.draw(layoutSprite);

    currentLevel->draw(window, offsetX);
    manager.drawAll(window, offsetX);

    // Draw HUD
    float hudX = window.getSize().x - 220;

    RectangleShape hudBackground(Vector2f(220, 120));
    hudBackground.setPosition(hudX, 10);
    hudBackground.setFillColor(Color(0, 0, 0, 150)); 

    hudScoreText.setPosition(hudX + 20, 20);
    hudHPText.setPosition(hudX + 20, 50);
    hudPlayerNameText.setPosition(hudX + 20, 80);

    window.draw(hudBackground);
    window.draw(hudScoreText);
    window.draw(hudHPText);
    window.draw(hudPlayerNameText);
}

void Game::renderLevelCompleteState() {
    window.draw(levelCompleteText);
    window.draw(scoreText);
    window.draw(pressEnterText);
}

void Game::renderGameOverState() {
    Text gameOverText;
    gameOverText.setFont(font);
    gameOverText.setCharacterSize(48);
    gameOverText.setFillColor(Color::White);
    gameOverText.setString("Game Over");
    gameOverText.setPosition(300, 200);

    Text finalScoreText;
    finalScoreText.setFont(font);
    finalScoreText.setCharacterSize(32);
    finalScoreText.setFillColor(Color::White);
    finalScoreText.setString("Final Score: " + to_string(score));
    finalScoreText.setPosition(300, 300);

    Text promptText;
    promptText.setFont(font);
    promptText.setCharacterSize(24);
    promptText.setFillColor(Color::White);
    promptText.setString("Press Enter to Exit");
    promptText.setPosition(300, 400);

    window.draw(gameOverText);
    window.draw(finalScoreText);
    window.draw(promptText);
}

void Game::changeLevel(int newLevelIndex) {
    currentLevel = levels[newLevelIndex];

    if (newLevelIndex == 1) {
        if (!layoutTex.loadFromFile("Data/bg2.png")) {
            cerr << "Error: failed to load bg2.png\n";
        }
        layoutSprite.setTexture(layoutTex);
        layoutSprite.setTextureRect(IntRect(0, 0, 250 * 64, screen_x));
        manager.setaccelration(0.4f);
        manager.setMaxSpeed(16.0f);
        manager.setdeceleration(0.6f);
    }
    else if (newLevelIndex == 2) {
        if (!layoutTex.loadFromFile("Data/bg3.png")) {
            cerr << "Error: failed to load bg3.png\n";
        }
        layoutSprite.setTexture(layoutTex);
        layoutSprite.setTextureRect(IntRect(0, 0, 300 * 64, screen_x));
        manager.setaccelration(0.1f);
        manager.setMaxSpeed(8.0f);
        manager.setGravity(0.4f);
    }
}