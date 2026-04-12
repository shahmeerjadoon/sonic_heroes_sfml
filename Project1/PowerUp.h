#pragma once
#include "Collectable.h"

using namespace sf;
using namespace std;

class PowerUp : public Collectable {
public:
    PowerUp(float x, float y) : Collectable(x, y) {
        loadTexture("Data/PowerUp.png");
    }

    void onCollect(Player& player, int& score, int& c) override {
        player.setBoosted(true);
        player.getBoostClock().restart();
        player.setJumpStrength(-30.0f); 
        player.setaccelration(0.2f);        
        player.setMaxSpeed(12.0f);

    }
};