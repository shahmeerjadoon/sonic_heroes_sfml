#pragma once
#include "Collectable.h"
using namespace sf;
using namespace std;

class ExtraLife : public Collectable {
public:
    ExtraLife(float x, float y) : Collectable(x, y) {
        loadTexture("Data/life.png");
    }

    void onCollect(Player& player, int& score, int& c) override {
		cout << "Extra Life collected!\n";
		player.HPincrease();
    }
};