#pragma once
#include"Player.h"
class Tails :public Player {
    bool flying;
    Clock flyClock;
    Sprite FlySprite;
    int flyCurrentFrame;
    float flyFrameTime;
    int FlyframeWidth, FlyframeHeight;
public:
    Tails() :Player(), flying(false), flyCurrentFrame(0), flyFrameTime(0.0f) {
        x = 250; y = 700;
        maxSpeed = 18.0f;
    }
    void loadTextures() {
        Texture* leftStillTex = new Texture();
        Texture* rightJogTex = new Texture();
        Texture* leftRunTex = new Texture();
        Texture* rightStillTex = new Texture();
        Texture* jumpTex = new Texture();
        Texture* flyTex = new Texture();

        if (!leftStillTex->loadFromFile("Data/TestTailsL.png") ||
            !rightJogTex->loadFromFile("Data/TailsRRunning.png") ||
            !leftRunTex->loadFromFile("Data/TailsLRunning.png") ||
            !rightStillTex->loadFromFile("Data/TestTails.png") ||
            !jumpTex->loadFromFile("Data/TailsJumpR.png") ||
            !flyTex->loadFromFile("Data/TailsFlying.png")) {
            cerr << "Error loading player textures\n";
        }

        leftStillSprite.setTexture(*leftStillTex);
        rightJogSprite.setTexture(*rightJogTex);
        leftRunSprite.setTexture(*leftRunTex);
        rightStillSprite.setTexture(*rightStillTex);
        JumpSprite.setTexture(*jumpTex);
        FlySprite.setTexture(*flyTex);

        leftStillSprite.setScale(scaleX, scaleY);
        rightJogSprite.setScale(scaleX, scaleY);
        leftRunSprite.setScale(scaleX, scaleY);
        rightStillSprite.setScale(scaleX, scaleY);
        JumpSprite.setScale(scaleX, scaleY);
        FlySprite.setScale(scaleX, scaleY);

        frameWidth = rightJogTex->getSize().x / RUN_FRAMES;
        frameHeight = rightJogTex->getSize().y;

        rightJogSprite.setTextureRect({ 0, 0, frameWidth, frameHeight });
        leftRunSprite.setTextureRect({ 0, 0, frameWidth, frameHeight });
        JumpframeWidth = jumpTex->getSize().x / JUMP_FRAMES;
        JumpframeHeight = jumpTex->getSize().y;
        JumpSprite.setTextureRect({ 0, 0, JumpframeWidth, JumpframeHeight });
        FlyframeWidth = flyTex->getSize().x / JUMP_FRAMES;
        FlyframeHeight = flyTex->getSize().y;
        FlySprite.setTextureRect({ 0, 0, FlyframeWidth, FlyframeHeight });

        leftStillSprite.setOrigin(frameWidth / 2.f, 0);
        rightJogSprite.setOrigin(frameWidth / 2.f, 0);
        leftRunSprite.setOrigin(frameWidth / 2.f, 0);
        rightStillSprite.setOrigin(frameWidth / 2.f, 0);
        JumpSprite.setOrigin(JumpframeWidth / 2.f, 0);
        FlySprite.setOrigin(FlyframeWidth / 2.f, 0);
    }

    void update(char** level, const int cellSize) {
        move(level, cellSize);
        jump();
        applyGravity(level, cellSize);
        if (flying) {
            Specialability(level, cellSize);
        }

        bool running = fabs(velocityX) > 0.1f;
        if (flying) {
            static Clock animClock;
            flyFrameTime += animClock.restart().asSeconds();
            if (flyFrameTime >= JUMP_FRAME_RATE) {
                flyFrameTime -= JUMP_FRAME_RATE;
                flyCurrentFrame = (flyCurrentFrame + 1) % JUMP_FRAMES;
                FlySprite.setTextureRect({
                    flyCurrentFrame * FlyframeWidth, 0,
                    FlyframeWidth, FlyframeHeight
                    });
            }
        }
        else if (!onGround) {
            static Clock animClock;
            jumpFrameTime += animClock.restart().asSeconds();
            if (jumpFrameTime >= JUMP_FRAME_RATE) {
                jumpFrameTime -= JUMP_FRAME_RATE;
                jumpCurrentFrame = (jumpCurrentFrame + 1) % JUMP_FRAMES;
                JumpSprite.setTextureRect({
                    jumpCurrentFrame * JumpframeWidth, 0,
                    JumpframeWidth, JumpframeHeight
                    });
            }
        }
        else if (running) {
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
        else {
            currentFrame = 0;
            frameTime = 0.f;
            rightJogSprite.setTextureRect({ 0, 0, frameWidth, frameHeight });
            leftRunSprite.setTextureRect({ 0, 0, frameWidth, frameHeight });
        }
    }
    void draw(RenderWindow& window, float offsetX) {
        if (flying) {
            FlySprite.setPosition(x - offsetX, y);
            window.draw(FlySprite);
        }
        else if (!onGround) {
            JumpSprite.setPosition(x - offsetX, y);
            window.draw(JumpSprite);
        }
        else if (velocityX > 0) {
            rightJogSprite.setPosition(x - offsetX, y);
            window.draw(rightJogSprite);
            lastDirection = 1;
        }
        else if (velocityX < 0) {
            leftRunSprite.setPosition(x - offsetX, y);
            window.draw(leftRunSprite);
            lastDirection = -1;
        }
        else {
            if (lastDirection == -1) {
                leftStillSprite.setPosition(x - offsetX, y);
                window.draw(leftStillSprite);
            }
            else if (lastDirection == 1) {
                rightStillSprite.setPosition(x - offsetX, y);
                window.draw(rightStillSprite);
            }
            else {
                rightStillSprite.setPosition(x - offsetX, y);
                window.draw(rightStillSprite);
            }
        }
    }
    void Specialability(char** lvl, int cellSize) {
        const float FLY_DURATION = 7.0f; 
        const float ASCEND_SPEED = -10.0f; 
        const float HOVER_SPEED = 0.0f;  
        const float FLY_HORIZONTAL_SPEED = 5.0f; 

        if (Keyboard::isKeyPressed(Keyboard::Space) && !flying) {
            flying = true;
            flyClock.restart();
            cout << "Tails starts flying!" << endl;
        }

        if (flying) {
            velocityY = 0;

            if (flyClock.getElapsedTime().asSeconds() <= FLY_DURATION) {
                if (Keyboard::isKeyPressed(Keyboard::Space)) {
                    velocityY = ASCEND_SPEED;
                }

                if (Keyboard::isKeyPressed(Keyboard::Left)) {
                    velocityX = -FLY_HORIZONTAL_SPEED;
                    lastDirection = -1;
                }
                else if (Keyboard::isKeyPressed(Keyboard::Right)) {
                    velocityX = FLY_HORIZONTAL_SPEED;
                    lastDirection = 1;
                }
                else {
                    velocityX = 0; 
                }

                float remainingTime = FLY_DURATION - flyClock.getElapsedTime().asSeconds();
                if (remainingTime > 0 && static_cast<int>(remainingTime) % 1 == 0) {
                    cout << "Flying time left: " << static_cast<int>(remainingTime) << " seconds" << endl;
                }
            }
            else {
                flying = false;
                cout << "Tails' flying ability ended!" << endl;
            }
        }
    }

    bool isFlying() const {
        return flying;
    }

};