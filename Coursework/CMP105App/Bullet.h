#pragma once
#include "Framework/GameObject.h"
#include <iostream>
class Bullet : public GameObject
{
public:
	Bullet();
	~Bullet();
	void update(float dt) override;
	int damage; //damage dealt to enemy
	int pierce; //number of enemies a bullet can hit before it dies
};

