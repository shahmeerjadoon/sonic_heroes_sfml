#pragma once
#include<iostream>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <SFML/Window.hpp>
#include <SFML/System/Clock.hpp>
using namespace sf;
using namespace std;

class Player {
public:
    float x, y;
    float velocityX, velocityY;
    float acceleration;
	float deceleration = 120.0f;
    float maxSpeed;
    float jumpStrength;
    float gravity;
    float terminalVelocity;
    bool onGround;
    int lastDirection;
    static int HP;
    bool boosted = false;
    Clock boostClock;
    bool dead = false;
	bool specialActive = false;
    int jumpOriginTileX;

    Sprite leftStillSprite;
    Sprite rightJogSprite;
    Sprite leftRunSprite;
    Sprite rightStillSprite;
    Sprite JumpSprite;
    Clock damageCooldown;
    Sprite HangSprite;

    float scaleX, scaleY;
    int rawImgX, rawImgY;
    int width, height;
    int hitBoxFactorX, hitBoxFactorY;


    int currentFrame;
    float frameTime;
    const float FRAME_RATE;
    const int RUN_FRAMES;
    int frameWidth, frameHeight;
    int JUMP_FRAMES;
    int jumpCurrentFrame;
    float jumpFrameTime;
    const float JUMP_FRAME_RATE;
    const float cooldownTime = 2.f;
    int JumpframeWidth, JumpframeHeight;
    int hangCurrentFrame;
    float hangFrameTime;
    int HangframeWidth, HangframeHeight;
    bool isHanging;
    Player* hangingOn;

public:
    Player() :
        x(100), y(100),
        velocityX(0), velocityY(0),
        acceleration(0.1f),
        maxSpeed(8.0f),
        jumpStrength(-20.0f),
        gravity(1.0f),
        terminalVelocity(20.0f),
        onGround(false),
        lastDirection(0),
        scaleX(2.5f), scaleY(2.5f),
        rawImgX(24), rawImgY(35),
        currentFrame(0),
        frameTime(0.0f),
        FRAME_RATE(1.0f / 12.0f),
        RUN_FRAMES(8), JUMP_FRAMES(8), jumpCurrentFrame(0.f), jumpFrameTime(0.f), JUMP_FRAME_RATE(1.f / 12.f), hangCurrentFrame(0),
        hangFrameTime(0.0f)


    {
        width = rawImgX * scaleX * 0.5;
        height = rawImgY * scaleY;

        hitBoxFactorX = onGround ? 4 * scaleX : 2 * scaleX;
        hitBoxFactorY = onGround ? 5 * scaleY : 2 * scaleY;
        damageCooldown.restart();
    }

    virtual void loadTextures() {
        Texture* leftStillTex = new Texture();
        Texture* rightJogTex = new Texture();
        Texture* leftRunTex = new Texture();
        Texture* rightStillTex = new Texture();
        Texture* jumpTex = new Texture();


        if (!leftStillTex->loadFromFile("Data/0left_still.png") ||
            !rightJogTex->loadFromFile("Data/0right_run.png") ||
            !leftRunTex->loadFromFile("Data/0left_run.png") ||
            !rightStillTex->loadFromFile("Data/0right_still.png") || !jumpTex->loadFromFile("Data/0upR.png")) {
            cerr << "Error loading player textures\n";
        }

        leftStillSprite.setTexture(*leftStillTex);
        rightJogSprite.setTexture(*rightJogTex);
        leftRunSprite.setTexture(*leftRunTex);
        rightStillSprite.setTexture(*rightStillTex);
        JumpSprite.setTexture(*jumpTex);
        leftStillSprite.setScale(scaleX, scaleY);
        rightJogSprite.setScale(scaleX, scaleY);
        leftRunSprite.setScale(scaleX, scaleY);
        rightStillSprite.setScale(scaleX, scaleY);
        JumpSprite.setScale(scaleX, scaleY);

        frameWidth = rightJogTex->getSize().x / RUN_FRAMES;
        frameHeight = rightJogTex->getSize().y;

        rightJogSprite.setTextureRect({ 0, 0, frameWidth, frameHeight });
        leftRunSprite.setTextureRect({ 0, 0, frameWidth, frameHeight });
        JumpframeWidth = (*jumpTex).getSize().x / JUMP_FRAMES;
        JumpframeHeight = (*jumpTex).getSize().y;
        JumpSprite.setTextureRect({ 0, 0, JumpframeWidth, JumpframeHeight });
        leftStillSprite.setOrigin(frameWidth / 2.f, 0);
        rightJogSprite.setOrigin(frameWidth / 2.f, 0);
        leftRunSprite.setOrigin(frameWidth / 2.f, 0);
        rightStillSprite.setOrigin(frameWidth / 2.f, 0);
        JumpSprite.setOrigin(JumpframeWidth / 2.f, 0);
    }

    virtual void update(char** level, const int cellSize) {
        move(level, cellSize);
        jump();
        applyGravity(level, cellSize);
        if (isHanging && hangingOn) {
            x = hangingOn->x;
            y = hangingOn->y + hangingOn->height;
            velocityX = hangingOn->velocityX;
            velocityY = 0;
            onGround = false;

            static Clock animClock;
            hangFrameTime += animClock.restart().asSeconds();
            if (hangFrameTime >= JUMP_FRAME_RATE) {
                hangFrameTime -= JUMP_FRAME_RATE;
                hangCurrentFrame = (hangCurrentFrame + 1) % JUMP_FRAMES;
                HangSprite.setTextureRect({
                    hangCurrentFrame * HangframeWidth, 0,
                    HangframeWidth, HangframeHeight
                    });
            }
            return;
        }

        bool running = fabs(velocityX) > 0.1f;
        if (!onGround) {
            static Clock jumpClock;

            jumpFrameTime += jumpClock.restart().asSeconds();
            if (jumpFrameTime >= JUMP_FRAME_RATE) {
                jumpFrameTime -= JUMP_FRAME_RATE;
                jumpCurrentFrame = (currentFrame + 1) % JUMP_FRAMES;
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

        if (isBoosted() && getBoostClock().getElapsedTime().asSeconds() >= 10.0f) {
            setBoosted(false);
            setMaxSpeed(8.0f);
			setaccelration(0.1f);
            setJumpStrength(-20.0f);
        }
        if (int(y + height) / 64  == 13) {
            setY(700);
            setX(100);
            dead = true;
        }
    }

    virtual void draw(RenderWindow& window, float offsetX) {
        if (isHanging && hangingOn) {
            HangSprite.setPosition(x - offsetX, y);
            window.draw(HangSprite);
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



    virtual void move(char** level, const int cellSize) {
        if (Keyboard::isKeyPressed(Keyboard::Left)) {
            if (lastDirection == 1)
                velocityX = 0;
            velocityX -= acceleration;
            if (velocityX < -maxSpeed) velocityX = -maxSpeed;
        }
        else if (Keyboard::isKeyPressed(Keyboard::Right)) {
            velocityX += acceleration;
            if (velocityX > maxSpeed) velocityX = maxSpeed;
        }
        else {
            if (velocityX > 0) {
                velocityX -= deceleration;
                if (velocityX < 0) velocityX = 0;
            }
            else if (velocityX < 0) {
                velocityX += deceleration;
                if (velocityX > 0) velocityX = 0;
            }
        }

        float newX = x + velocityX;

        int tileLeft = (x + hitBoxFactorX) / cellSize;
        int tileRight = (x + hitBoxFactorX + width - 1) / cellSize;
        int tileTop = (y + hitBoxFactorY) / cellSize;
        int tileBottom = (y + hitBoxFactorY + height - 1) / cellSize;

        bool isInsideWall = false;

        for (int ty = tileTop; ty <= tileBottom; ++ty) {
            for (int tx = tileLeft; tx <= tileRight; ++tx) {
                if (level[ty][tx] == 'w' || level[ty][tx] == 'p') {
                    isInsideWall = true;
                    break;
                }
            }
            if (isInsideWall) break;
        }

        if (isInsideWall && !onGround) {
            velocityX = 0;
        }
        else if (velocityX > 0) {
            int rightTileX = (newX + hitBoxFactorX + width) / cellSize;
            int topTileY = (y + hitBoxFactorY) / cellSize;
            int bottomTileY = (y + hitBoxFactorY + height - 1) / cellSize;
            int midTileY = (y + hitBoxFactorY + height / 2) / cellSize;

            bool collision = false;
            bool tileIsBlocking = (level[topTileY][rightTileX] == 'w' ||
                level[midTileY][rightTileX] == 'w' ||
                level[bottomTileY][rightTileX] == 'w' ||
                level[topTileY][rightTileX] == 'p' ||
                level[midTileY][rightTileX] == 'p' ||
                level[bottomTileY][rightTileX] == 'p');

            if (tileIsBlocking) {
                if (onGround || rightTileX == jumpOriginTileX) {
                    collision = true;
                }
            }


            if (collision) {
                x = rightTileX * cellSize - hitBoxFactorX - width - 1;
                velocityX = 0;
            }
            else {
                x = newX;
            }
        }
        else if (velocityX < 0) {
            int leftTileX = (newX + hitBoxFactorX - 32) / cellSize;
            int topTileY = (y + hitBoxFactorY) / cellSize;
            int midTileY = (y + hitBoxFactorY + height / 2) / cellSize;
            int bottomTileY = (y + hitBoxFactorY + height - 1) / cellSize;

            bool collision = false;
            bool tileIsBlocking =
                level[topTileY][leftTileX] == 'w' ||
                level[midTileY][leftTileX] == 'w' ||
                level[bottomTileY][leftTileX] == 'w' ||
                level[topTileY][leftTileX] == 'p' ||
                level[midTileY][leftTileX] == 'p' ||
                level[bottomTileY][leftTileX] == 'p';

            if (tileIsBlocking) {
                if (onGround || leftTileX == jumpOriginTileX) {
                    collision = true;
                }
            }

            if (collision) {
                x = (leftTileX + 1) * cellSize - hitBoxFactorX + 32;
                velocityX = 0;
            }
            else {
                x = newX;
            }
        }
    }



    virtual void jump() {
        if (Keyboard::isKeyPressed(Keyboard::Up) && onGround) {
            velocityY = jumpStrength;
            onGround = false;

            jumpOriginTileX = x / 64;
        }
    }

    virtual void applyGravity(char** level, const int cellSize) {
        
        bool border = false;
        if (onGround) {
            hitBoxFactorX = 4 * scaleX;
            hitBoxFactorY = 5 * scaleY;
        }
        else {
            hitBoxFactorX = 2 * scaleX;
            hitBoxFactorY = 2 * scaleY;
        }

        float newY = y + velocityY;

        if (velocityY < 0) {
            int topTileY = (newY + hitBoxFactorY) / cellSize;
            int leftTileX = (x + hitBoxFactorX) / cellSize;
            int rightTileX = (x + hitBoxFactorX + width) / cellSize;
            int midTileX = (x + hitBoxFactorX + width / 2) / cellSize;

            bool collision = false;
            if (level[topTileY][leftTileX] == 'w' ||
                level[topTileY][midTileX] == 'w' ||
                level[topTileY][rightTileX] == 'w') {
                collision = false;

            }
            if (level[topTileY][leftTileX] == 'p' ||
                level[topTileY][midTileX] == 'p' ||
                level[topTileY][rightTileX] == 'p') {
                collision = true;
            }


            if (collision) {
                y = (topTileY + 1) * cellSize - hitBoxFactorY;
                velocityY = 0;
            }
            else {
                y = newY;
            }
        }
        else {
            int bottomTileY = (newY + hitBoxFactorY + height) / cellSize;
            int leftTileX = (x + hitBoxFactorX) / cellSize;
            int rightTileX = (x + hitBoxFactorX + width) / cellSize;
            int midTileX = (x + hitBoxFactorX + width / 2) / cellSize;

            bool groundCollision = false;
            if (level[bottomTileY][leftTileX] == 'w' ||
                level[bottomTileY][midTileX] == 'w' ||
                level[bottomTileY][rightTileX] == 'w') {
                groundCollision = true;
            }

            if (level[bottomTileY][leftTileX] == 'p' ||
                level[bottomTileY][midTileX] == 'p' ||
                level[bottomTileY][rightTileX] == 'p') {
                groundCollision = true;
            }

            if (groundCollision) {
                y = bottomTileY * cellSize - hitBoxFactorY - height;
                onGround = true;
                velocityY = 0;
            }
            else {
                y = newY;
                onGround = false;
            }
        }

        if (!onGround) {
            velocityY += gravity;
            if (velocityY >= terminalVelocity) velocityY = terminalVelocity;
        }
    }



    bool isMovingLeft() {
        return Keyboard::isKeyPressed(Keyboard::Left);
    }

    bool isMovingRight() {
        return Keyboard::isKeyPressed(Keyboard::Right);
    }

    virtual void Specialability(char** lvl, int cell_size)
    {
    }

    virtual float getX() const { return x; }
    virtual float getY() const { return y; }
    virtual int getWidth() const { return width; }
    virtual void SetX(float f) {
        x = f;
    }
    virtual void SetY(float f) {
        y = f;
    }
    virtual float getHeight() const { return height; }
    virtual float getOnGround() const { return onGround; }

    void HPincrease() {
        HP += 3;
    }

    bool Damage(int& score) {
        if (damageCooldown.getElapsedTime().asSeconds() >= cooldownTime) {
            damageCooldown.restart();

            cout << "Player Damaged!" << endl;
       
            if (HP > 0) {
                HP--;
                score -= 50;
                cout << "Score: " << score << endl;
                cout << "Player HP: " << HP << endl;
                if (HP <= 0) {
                    cout << "Player is dead!" << endl;
                    dead = true;
                }
			}
            return true;
        }
        else {
            cout << "Player is in damage cooldown!" << endl;
            return false;
        }
    }

	int getHP() const {
		return HP;
	}

	bool isOnGround() const {
		return onGround;
	}

	float getvelocityX() const {
		return velocityX;
	}

    float getvelocityY() const {
        return velocityX;
    }

    float getJumpStrength() const {
        return jumpStrength;
    }

    void setY(float num) {
		y = num;
    }

	void setX(float num) {
		x = num;
	}

    bool isCurrentlyHanging() const {
        return isHanging && hangingOn != nullptr;
    }

	void setvelocityX(float num) {
		velocityX = num;
	}

	void setvelocityY(float num) {
		velocityY = num;
	}

	void setaccelration(float num) {
		acceleration = num;
		cout << "acceleration: " << acceleration << endl;
	}
	float getaccelration() {
		return acceleration;
	}
	void setGravity(float num) {
		gravity = num;
	}
	void setMaxSpeed(float num) {
		maxSpeed = num;
		cout << "maxSpeed: " << maxSpeed << endl;
	}
	void setdeceleration(float num) {
		deceleration = num;
		cout << "deceleration: " << deceleration << endl;
	}

    void setBoosted(bool temp) {
		boosted = temp;

    }
	bool isBoosted() {
		return boosted;
	}
	void setJumpStrength(float num) {
		jumpStrength = num;
	}
	Clock getBoostClock() {
		return boostClock;
	}
	bool getDead() {
		return dead;
	}
	bool isSpecialActive() {
		return specialActive;
	}
 };

int Player::HP = 100;