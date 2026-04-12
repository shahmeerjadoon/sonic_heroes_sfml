#pragma once
#include"Player.h"
#include"Tails.h"
#include<iostream>


struct PositionRecord {
    float x;
    float y;
    bool isJumping;
    int direction;
};

class PlayerManager {
public:
    int size;
    Player** p;
    int current;
    int followDelay;
    bool gameOver;

    static const int MAX_HISTORY = 60; 
    PositionRecord positionHistory[MAX_HISTORY];
    int historyCount; 
    int controlledIndex;
    const float HANG_DISTANCE = 100.0f;
    const float GROUND_DETECTION_THRESHOLD = 100.0f;
    const int MAX_LEVEL_SIZE = 100;

public:
    PlayerManager(int s = 3) :
        size(s),
        p(new Player* [size]),
        current(0),
        followDelay(15),
        historyCount(0),
        controlledIndex(0),
        gameOver(false) {

        for (int i = 0; i < MAX_HISTORY; i++) {
            positionHistory[i].x = 0;
            positionHistory[i].y = 0;
            positionHistory[i].isJumping = false;
            positionHistory[i].direction = 0;
        }
    }

    void addPlayer(Player* ply) {
        if (current < size) {
            p[current++] = ply;
        }
        else {
            int newSize = size + 1;
            Player** newArray = new Player * [newSize];

            for (int i = 0; i < newSize; ++i) {
                newArray[i] = nullptr;
            }

            for (int i = 0; i < current; ++i) {
                newArray[i] = p[i];
            }

            delete[] p;

            p = newArray;
            size = newSize;

            p[current] = ply;
            current++;
        }
    }

    void Loadtextures() {
        for (int i = 0; i < current; ++i)
            p[i]->loadTextures();
    }

    void drawAll(RenderWindow& window, float offsetX) {
        for (int i = 0; i < current; ++i)
            p[i]->draw(window, offsetX);
    }

    void updateAll(char** level, const int cellSize, int controlledPlayer = 0) {
        controlledIndex = controlledPlayer;
        p[controlledPlayer]->update(level, cellSize);
		for (int i = 0; i < current; ++i) {
			if (i != controlledPlayer) {
                if ((int)p[i]->getY() / 64 == 12) {
                    p[i]->SetX(p[controlledIndex]->getX() - 128);
                    p[i]->SetY(p[controlledIndex]->getY());
                }
			}
		}

        recordPosition(controlledPlayer);

        resolveHangingChains();

        for (int i = 0; i < current; ++i) {
            if (p[i]->isCurrentlyHanging()) {
                updateHangingPosition(i);
            }
        }

        for (int i = 0; i < current; ++i) {
            if (i != controlledPlayer) {
                updateFollower(i, level, cellSize);
            }
        }
    }

    void resolveHangingChains() {
        bool visited[10] = { false };

        for (int i = 0; i < current; ++i) {
            for (int j = 0; j < 10; ++j) {
                visited[j] = false;
            }

            Player* currentPlayer = p[i];
            int currentIndex = i;
            visited[i] = true;

            while (currentPlayer && currentPlayer->isCurrentlyHanging() && currentPlayer->hangingOn) {
                int hangingOnIndex = -1;
                for (int j = 0; j < current; ++j) {
                    if (p[j] == currentPlayer->hangingOn) {
                        hangingOnIndex = j;
                        break;
                    }
                }

                if (hangingOnIndex == -1 || visited[hangingOnIndex]) {
                    cout << "Breaking hanging chain at player " << currentIndex << endl;
                    stopHanging(currentIndex);
                    break;
                }

                visited[hangingOnIndex] = true;
                currentPlayer = currentPlayer->hangingOn;
                currentIndex = hangingOnIndex;
            }
        }
    }

    void updateHangingPosition(int playerIndex) {
        if (playerIndex < 0 || playerIndex >= current) return;
        if (!p[playerIndex]->isCurrentlyHanging()) return;

        Player* hangTarget = p[playerIndex]->hangingOn;
        if (hangTarget) {
            p[playerIndex]->SetX(hangTarget->getX());
            p[playerIndex]->SetY(hangTarget->getY() + hangTarget->getHeight());
            p[playerIndex]->velocityX = hangTarget->velocityX;
            p[playerIndex]->velocityY = 0;
        }
    }

    void recordPosition(int playerIndex) {
        for (int i = MAX_HISTORY - 1; i > 0; i--) {
            positionHistory[i] = positionHistory[i - 1];
        }

        positionHistory[0].x = p[playerIndex]->getX();
        positionHistory[0].y = p[playerIndex]->getY();
        positionHistory[0].isJumping = !p[playerIndex]->onGround;


        if (p[playerIndex]->velocityX > 0) {
            positionHistory[0].direction = 1;
        }
        else if (p[playerIndex]->velocityX < 0) {
            positionHistory[0].direction = -1;
        }
        else {
            positionHistory[0].direction = p[playerIndex]->lastDirection; 
        }

        if (historyCount < MAX_HISTORY) {
            historyCount++;
        }
    }

    int findTailsIndex() {
        for (int i = 0; i < current; ++i) {
            if (dynamic_cast<Tails*>(p[i])) {
                return i;
            }
        }
        return -1;
    }

    void updateFollower(int followerIndex, char** level, const int cellSize) {
        if (followerIndex == controlledIndex) return;

        bool tailsFlying = isTailsFlying();
        int tailsIndex = findTailsIndex(); 

        if (tailsFlying && tailsIndex != -1) {
            if (shouldStartHanging(followerIndex, tailsIndex, level, cellSize)) {
                startHanging(followerIndex, tailsIndex);
                return;
            }
        }

        if (p[followerIndex]->isCurrentlyHanging()) {
            if (!tailsFlying || shouldStopHanging(followerIndex, level, cellSize)) {
                stopHanging(followerIndex);
            }
            else {
                return;
            }
        }

        int delayIndex = followDelay + followerIndex * 5;
        if (historyCount <= delayIndex) {
            p[followerIndex]->update(level, cellSize);
            return;
        }

        if (delayIndex >= historyCount) {
            delayIndex = historyCount - 1;
        }

        float distX = positionHistory[delayIndex].x - p[followerIndex]->getX();
        moveFollowerToward(followerIndex, distX, positionHistory[delayIndex]);

        if (positionHistory[delayIndex].isJumping && p[followerIndex]->onGround) {
            p[followerIndex]->velocityY = p[followerIndex]->jumpStrength;
            p[followerIndex]->onGround = false;
        }

        p[followerIndex]->applyGravity(level, cellSize);
    }


    void moveFollowerToward(int followerIndex, float distX, const PositionRecord& target) {
        Player* follower = p[followerIndex];

        const float minDistance = 50.0f;

        if (distX > minDistance) {
            follower->velocityX += follower->acceleration;
            if (follower->velocityX > follower->maxSpeed * 0.8f) {
                follower->velocityX = follower->maxSpeed * 0.8f;
            }
            follower->lastDirection = 1;
        }
        else if (distX < -minDistance) {
            follower->velocityX -= follower->acceleration;
            if (follower->velocityX < -follower->maxSpeed * 0.8f) {
                follower->velocityX = -follower->maxSpeed * 0.8f;
            }
            follower->lastDirection = -1;
        }
        else {
            follower->velocityX *= 0.8f;
            if (follower->velocityX > -0.1f && follower->velocityX < 0.1f) {
                follower->velocityX = 0;
            }
        }

        follower->x += follower->velocityX;
    }

    bool isTailsFlying() {
        int tailsIndex = findTailsIndex();
        if (tailsIndex >= 0 && tailsIndex < current) {
            Tails* tails = dynamic_cast<Tails*>(p[tailsIndex]);
            if (tails) {
                return tails->isFlying();
            }
        }
        return false;
    }


    bool shouldStartHanging(int playerIndex, int tailsIndex, char** level, const int cellSize) {
        if (tailsIndex == -1 || tailsIndex >= current) return false;
        if (playerIndex == tailsIndex) return false;
        if (p[playerIndex]->isCurrentlyHanging()) return false;

        if (p[tailsIndex]->isCurrentlyHanging() && p[tailsIndex]->hangingOn == p[playerIndex]) {
            return false;
        }

        float dx = p[playerIndex]->getX() - p[tailsIndex]->getX();
        float dy = p[playerIndex]->getY() - p[tailsIndex]->getY();
        float distance = sqrt(dx * dx + dy * dy);

        const float MIN_HEIGHT_FOR_HANGING = 250.0f;

        int tailsTileX = static_cast<int>(p[tailsIndex]->getX()) / cellSize;
        int groundLevel = -1;

        for (int y = static_cast<int>(p[tailsIndex]->getY()) / cellSize; y < MAX_LEVEL_SIZE; y++) {
            if (y >= 0 && y < MAX_LEVEL_SIZE && tailsTileX >= 0 && tailsTileX < MAX_LEVEL_SIZE &&
                level[y][tailsTileX] == 'w') {
                groundLevel = y * cellSize;
                break;
            }
        }

        bool heightCheck = false;
        if (groundLevel != -1) {
            heightCheck = (groundLevel - p[tailsIndex]->getY()) >= MIN_HEIGHT_FOR_HANGING;
        }
        else {
            heightCheck = p[tailsIndex]->getY() <= 300;
        }

        return (distance < HANG_DISTANCE) && heightCheck;
    }

    bool shouldStopHanging(int playerIndex, char** level, const int cellSize) {
        if (!p[playerIndex]->isCurrentlyHanging()) return false;

        if (!isTailsFlying()) return true;

        int tailsIndex = findTailsIndex();
        if (tailsIndex == -1 || p[playerIndex]->hangingOn != p[tailsIndex]) {
            return true;
        }

        Player* player = p[playerIndex];
        int bottomTileY = (player->getY() + player->getHeight() + 50.0f) / cellSize;
        int leftTileX = (player->getX()) / cellSize;
        int rightTileX = (player->getX() + player->getWidth()) / cellSize;

        if (bottomTileY < 0) bottomTileY = 0;
        if (bottomTileY >= MAX_LEVEL_SIZE) bottomTileY = MAX_LEVEL_SIZE - 1;

        if (leftTileX < 0) leftTileX = 0;
        if (leftTileX >= MAX_LEVEL_SIZE) leftTileX = MAX_LEVEL_SIZE - 1;

        if (rightTileX < 0) rightTileX = 0;
        if (rightTileX >= MAX_LEVEL_SIZE) rightTileX = MAX_LEVEL_SIZE - 1;

        for (int x = leftTileX; x <= rightTileX; x++) {
            if (level[bottomTileY][x] == 'w') {
                return true;
            }
        }

        return false;
    }

    void startHanging(int playerIndex, int targetIndex) {
        if (playerIndex >= 0 && playerIndex < current &&
            targetIndex >= 0 && targetIndex < current) {

            if (wouldCreateHangingCycle(playerIndex, targetIndex)) {
                cout << "Refusing to create hanging cycle with player " << playerIndex
                    << " and " << targetIndex << endl;
                return;
            }

            cout << "Player " << playerIndex << " starts hanging from player " << targetIndex << endl;

            p[playerIndex]->isHanging = true;
            p[playerIndex]->hangingOn = p[targetIndex];

            p[playerIndex]->SetX(p[targetIndex]->getX());
            p[playerIndex]->SetY(p[targetIndex]->getY() + p[targetIndex]->getHeight());

            p[playerIndex]->velocityX = p[targetIndex]->velocityX;
            p[playerIndex]->velocityY = 0;
            p[playerIndex]->onGround = false;
        }
    }

    bool wouldCreateHangingCycle(int hangingPlayer, int targetPlayer) {
        Player* currentPlayer = p[targetPlayer];
        while (currentPlayer && currentPlayer->isCurrentlyHanging() && currentPlayer->hangingOn) {
            if (currentPlayer->hangingOn == p[hangingPlayer]) {
                return true; 
            }
            currentPlayer = currentPlayer->hangingOn;
        }
        return false;
    }

    void stopHanging(int playerIndex) {
        if (playerIndex >= 0 && playerIndex < current && p[playerIndex]->isCurrentlyHanging()) {
            cout << "Player " << playerIndex << " stops hanging" << endl;
            if (p[playerIndex]->hangingOn) {
                p[playerIndex]->velocityX = p[playerIndex]->hangingOn->velocityX;
                p[playerIndex]->velocityY = 1.0f; 
            }

            p[playerIndex]->isHanging = false;
            p[playerIndex]->hangingOn = nullptr;
        }
    }

    void switchControlledPlayer(int newIndex) {
        if (newIndex >= 0 && newIndex < current) {
            stopHanging(controlledIndex);
            controlledIndex = newIndex;
        }
    }



    Player* getPlayer(int index) {
        if (index >= 0 && index < current) {
            return p[index];
        }
        return nullptr;
    }

    Player& getPlayerRef(int index) {
        if (index >= 0 && index < current && p[index] != nullptr) {
            return *(p[index]);
        }
    }

    void setPlayerPositions(float x, float y) {
        for (int i = 0; i < size; i++) {
            if (p[i]) {
                p[i]->setX(x);
                p[i]->setY(y);
            }
        }
        for (int i = 0; i < size; i++) {
            if (p[i]) { 
                p[i]->setvelocityX(0);
                p[i]->setvelocityY(0);
            }
        }
    }

	void setaccelration(float num) {
		for (int i = 0; i < size; i++) {
			if (p[i]) { 
				p[i]->setaccelration(num);
			}
		}
	}
	void setGravity(float num) {
		for (int i = 0; i < size; i++) {
			if (p[i]) { 
				p[i]->setGravity(num);
			}
		}
	}
	void setMaxSpeed(float num) {
		for (int i = 0; i < size; i++) {
			if (p[i]) {
				p[i]->setMaxSpeed(num);
			}
		}
	}
	void setdeceleration(float num) {
		for (int i = 0; i < size; i++) {
			if (p[i]) { 
				p[i]->setdeceleration(num);
			}
		}
	}

	void setBoosted(bool temp) {
		for (int i = 0; i < size; i++) {
			if (p[i]) { 
				p[i]->setBoosted(temp);
			}
		}
	}
    

    ~PlayerManager() {
        for (int i = 0; i < current; ++i) {
            delete p[i];
        }
        delete[] p;
    }
};