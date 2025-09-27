#pragma once
#include "Framework/GameObject.h"
#include "Framework/Animation.h"
#include "tileClass.h"
#include "Player.h"
#include <cmath>
#include <math.h>

class Coin : public GameObject
{
public:
	Coin();
	~Coin();
	void update(float dt, Player* player);
	void collisionResponse(tileClass* tile, float dt);
	float getDistanceFromPlayer(Player* player);

	int value;
	bool onFloor;
	bool fromPlayer;
	bool followingPlayer = false;
};

