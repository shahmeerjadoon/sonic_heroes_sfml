#pragma once
#include"Player.h"
class Sonic :public Player {
    bool dashActive;
    Clock dashClock;
    const float DASH_DURATION = 1.0f;
    const float DASH_COOLDOWN = 3.0f;
    bool canDash;
    float originalMaxSpeed;
    const float DASH_SPEED_MULTIPLIER = 3.0f;
    int hangCurrentFrame;
    float hangFrameTime;
    int HangframeWidth, HangframeHeight;
    Sprite HangSprite;
public:
    Sonic() :Player() {
        x = 100; y = 700;
        maxSpeed = 18.0f;

        originalMaxSpeed = maxSpeed;
    }
    void loadTextures() {
        Texture* leftStillTex = new Texture();
        Texture* rightJogTex = new Texture();
        Texture* leftRunTex = new Texture();
        Texture* rightStillTex = new Texture();
        Texture* jumpTex = new Texture();
        Texture* hangTex = new Texture();

        if (!leftStillTex->loadFromFile("Data/0left_still.png") ||
            !rightJogTex->loadFromFile("Data/0right_run.png") ||
            !leftRunTex->loadFromFile("Data/0left_run.png") ||
            !rightStillTex->loadFromFile("Data/0right_still.png") ||
            !jumpTex->loadFromFile("Data/0upR.png") ||
            !hangTex->loadFromFile("Data/sonic_hang.png")) { 
            cerr << "Error loading player textures\n";
        }

        leftStillSprite.setTexture(*leftStillTex);
        rightJogSprite.setTexture(*rightJogTex);
        leftRunSprite.setTexture(*leftRunTex);
        rightStillSprite.setTexture(*rightStillTex);
        JumpSprite.setTexture(*jumpTex);
        HangSprite.setTexture(*hangTex);

        leftStillSprite.setScale(scaleX, scaleY);
        rightJogSprite.setScale(scaleX, scaleY);
        leftRunSprite.setScale(scaleX, scaleY);
        rightStillSprite.setScale(scaleX, scaleY);
        JumpSprite.setScale(scaleX, scaleY);
        HangSprite.setScale(scaleX, scaleY);

        frameWidth = rightJogTex->getSize().x / RUN_FRAMES;
        frameHeight = rightJogTex->getSize().y;

        rightJogSprite.setTextureRect({ 0, 0, frameWidth, frameHeight });
        leftRunSprite.setTextureRect({ 0, 0, frameWidth, frameHeight });
        JumpframeWidth = jumpTex->getSize().x / JUMP_FRAMES;
        JumpframeHeight = jumpTex->getSize().y;
        JumpSprite.setTextureRect({ 0, 0, JumpframeWidth, JumpframeHeight });
        HangframeWidth = 24;  
        HangframeHeight = 32; 
        HangSprite.setTextureRect({ 0, 0, HangframeWidth, HangframeHeight });
        leftStillSprite.setOrigin(frameWidth / 2.f, 0);
        rightJogSprite.setOrigin(frameWidth / 2.f, 0);
        leftRunSprite.setOrigin(frameWidth / 2.f, 0);
        rightStillSprite.setOrigin(frameWidth / 2.f, 0);
        JumpSprite.setOrigin(JumpframeWidth / 2.f, 0);
        HangSprite.setOrigin(HangframeWidth / 2.f, 0);
    }
    void update(char** level, const int cellSize) {

        updateDash(level);

        if (dashActive) {
            if (lastDirection == 1) {
                x += velocityX;
            }
            else if (lastDirection == -1) {
                x += velocityX;
            }

            applyGravity(level, cellSize);
            updateAnimation();
        }
        else {
            Player::update(level, cellSize);
        }

        if (Keyboard::isKeyPressed(Keyboard::Space) && canDash && !dashActive) {
            Specialability(level, cellSize);
        }
    }

    void updateAnimation() {
        if (!onGround) {
            static Clock jumpClock;
            jumpFrameTime += jumpClock.restart().asSeconds();
            if (jumpFrameTime >= JUMP_FRAME_RATE) {
                jumpFrameTime -= JUMP_FRAME_RATE;
                jumpCurrentFrame = (jumpCurrentFrame + 1) % JUMP_FRAMES;
                JumpSprite.setTextureRect({
                    jumpCurrentFrame * JumpframeWidth, 0,
                    JumpframeWidth, JumpframeHeight
                    });
            }
        }
        else {
            static Clock animClock;
            float dt = animClock.restart().asSeconds();

            frameTime += dt;
            if (frameTime >= FRAME_RATE) {
                frameTime -= FRAME_RATE;
                currentFrame = (currentFrame + 1) % RUN_FRAMES;

                rightJogSprite.setTextureRect({
                    currentFrame * frameWidth, 0,
                    frameWidth, frameHeight
                    });

                leftRunSprite.setTextureRect({
                    currentFrame * frameWidth, 0,
                    frameWidth, frameHeight
                    });
            }
        }
    }

    void updateDash(char** level) {
        if (dashActive) {
            int rightTileX = (x + hitBoxFactorX + width) / 64;
            int topTileY = (y + hitBoxFactorY) / 64;
            int bottomTileY = (y + hitBoxFactorY + height - 1) / 64;
            int midTileY = (y + hitBoxFactorY + height / 2) / 64;
            if (level[topTileY][rightTileX] == 'p' ||
                level[midTileY][rightTileX] == 'p' ||
                level[bottomTileY][rightTileX] == 'p') {
				velocityX = 0;
				dashActive = false;
                specialActive = false;
                velocityX *= 0.5f;

                canDash = false;
                dashClock.restart();

            } else if (dashClock.getElapsedTime().asSeconds() >= DASH_DURATION) {
                dashActive = false;
				specialActive = false;
                maxSpeed = originalMaxSpeed;

                velocityX *= 0.5f;

                canDash = false;
                dashClock.restart();
            }
        }
        else if (!canDash) {
            if (dashClock.getElapsedTime().asSeconds() >= DASH_COOLDOWN) {
                canDash = true;
            }
        }
    }
    void Specialability(char** level, int cellSize) {
        if (!canDash || dashActive) return;

        cout << "Sonic uses Speed Dash!" << endl;

        dashActive = true;
		specialActive = true;
        dashClock.restart();

        originalMaxSpeed = maxSpeed;
        maxSpeed *= DASH_SPEED_MULTIPLIER;

        if (lastDirection == 1) { 
            velocityX = maxSpeed;
        }
        else if (lastDirection == -1) { 
            velocityX = -maxSpeed;
        }
        else {
            velocityX = maxSpeed;
            lastDirection = 1;
        }
    }
};