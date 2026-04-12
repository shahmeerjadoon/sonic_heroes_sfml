#pragma once
#include"Player.h"
class Knuckles : public Player {
    Clock abilityCooldown;
    const float COOLDOWN_DURATION = 1.0f;
    bool canUseAbility;
public:
    Knuckles() : Player(), canUseAbility(true) { 
        x = 170;
        y = 700;
        maxSpeed = 18.0f;
    }

    void loadTextures() {
        Texture* leftStillTex = new Texture();
        Texture* rightJogTex = new Texture();
        Texture* leftRunTex = new Texture();
        Texture* rightStillTex = new Texture();
        Texture* jumpTex = new Texture();
        Texture* hangTex = new Texture();

        if (!leftStillTex->loadFromFile("Data/IdleKnucL.png") ||
            !rightJogTex->loadFromFile("Data/KnucrunR.png") ||
            !leftRunTex->loadFromFile("Data/KnucRunL.png") ||
            !rightStillTex->loadFromFile("Data/IdleKnucR.png") ||
            !jumpTex->loadFromFile("Data/KnucJumpR.png") ||
            !hangTex->loadFromFile("Data/KnucklesHang.png")) {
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
        HangframeWidth = hangTex->getSize().x / JUMP_FRAMES;
        HangframeHeight = hangTex->getSize().y;
        HangSprite.setTextureRect({ 0, 0, HangframeWidth, HangframeHeight });


        rightJogSprite.setTextureRect({ 0, 0, frameWidth, frameHeight });
        leftRunSprite.setTextureRect({ 0, 0, frameWidth, frameHeight });
        JumpframeWidth = jumpTex->getSize().x / JUMP_FRAMES;
        JumpframeHeight = jumpTex->getSize().y;
        JumpSprite.setTextureRect({ 0, 0, JumpframeWidth, JumpframeHeight });

        leftStillSprite.setOrigin(frameWidth / 2.f, 0);
        rightJogSprite.setOrigin(frameWidth / 2.f, 0);
        leftRunSprite.setOrigin(frameWidth / 2.f, 0);
        rightStillSprite.setOrigin(frameWidth / 2.f, 0);
        JumpSprite.setOrigin(JumpframeWidth / 2.f, 0);
        HangSprite.setOrigin(HangframeWidth / 2.f, 0);
    }
    void update(char** level, const int cellSize) {
        Player::update(level, cellSize);

        if (!canUseAbility && abilityCooldown.getElapsedTime().asSeconds() >= COOLDOWN_DURATION) {
            canUseAbility = true;
        }

        if (Keyboard::isKeyPressed(Keyboard::Space) && canUseAbility) {
            Specialability(level, cellSize);
        }
    }
    void Specialability(char** level, int cellSize) {
        if (!canUseAbility) return;

        cout << "Knuckles uses Break Wall!" << endl;

        canUseAbility = false;
        abilityCooldown.restart();

        if (lastDirection == 1) { 
            int rightTileX = (x + hitBoxFactorX + width + 5) / cellSize; 
            int topTileY = (y + hitBoxFactorY) / cellSize;
            int midTileY = (y + hitBoxFactorY + height / 2) / cellSize;
            int bottomTileY = (y + hitBoxFactorY + height - 1) / cellSize;

            if (level[topTileY][rightTileX] == 'w')
                level[topTileY][rightTileX] = ' ';
            if (level[midTileY][rightTileX] == 'w')
                level[midTileY][rightTileX] = ' ';
            if (level[bottomTileY][rightTileX] == 'w')
                level[bottomTileY][rightTileX] = ' ';
        }
        else if (lastDirection == -1) { 
            int leftTileX = (x + hitBoxFactorX - 37) / cellSize;
            int topTileY = (y + hitBoxFactorY) / cellSize;
            int midTileY = (y + hitBoxFactorY + height / 2) / cellSize;
            int bottomTileY = (y + hitBoxFactorY + height - 1) / cellSize;

            if (level[topTileY][leftTileX] == 'w')
                level[topTileY][leftTileX] = ' ';
            if (level[midTileY][leftTileX] == 'w')
                level[midTileY][leftTileX] = ' ';
            if (level[bottomTileY][leftTileX] == 'w')
                level[bottomTileY][leftTileX] = ' ';
        }
    }
};
