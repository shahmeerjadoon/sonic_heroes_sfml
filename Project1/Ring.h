#pragma once
#include "Collectable.h"

using namespace sf;
using namespace std;

class Ring : public Collectable {
public:
    Ring(float x, float y) : Collectable(x, y) {
        loadTexture("Data/ring.png");
		cout << "Ring created at (" << x << ", " << y << ")\n";
    }

    void onCollect(Player& p, int& score, int& collectedRings) {
        cout << "Ring collected!\n";
        score += 200;
		collectedRings++;
		cout << "Collected Rings: " << collectedRings << endl;
    }

};