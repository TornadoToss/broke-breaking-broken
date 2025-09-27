#pragma once
#include "Framework/GameObject.h"
#include "Framework/VectorHelper.h"
#include "Framework/Animation.h"
#include "Player.h"
#include "Difficulty.h"
#include <cstdlib>

class GhostEnemy : public GameObject
{
public:
	GhostEnemy();
	~GhostEnemy();
	void update(float dt, Player* player, Difficulty* diff);
	int health;
	float hurtTimer;
protected:
	Animation ghostMove;
	Animation* currentAnimation;
private:
};

