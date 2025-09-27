#pragma once
#include "Bullet.h"
#include "Player.h"
#include "LevelMap.h"
#include "tileClass.h"
#include "Framework/GameObject.h"
#include <cstdlib>
#include <math.h>
#include <iostream>
#include <vector>
class BulletManager
{
public:
	BulletManager();
	~BulletManager();
	void spawn(sf::RenderWindow* window, Player* player, Input* input);
	void handleInput(sf::RenderWindow* window, Player* player, Input* input);
	void update(float dt, sf::RenderWindow* window);
	void deathCheck(sf::RenderWindow* window);
	void render(sf::RenderWindow* window);
	void collisionCheck(LevelMap);
	void kill(int);
	void pierceDecrement(int);
	void reset();
	void setAudioManager(AudioManager* audioManager);
	std::vector<Bullet> getBulletList();

	float bulletPierce = 1;
	float baseBulletDamage = 10.f;
	float baseBulletSpeed = 800.f;
	float autofireTime = 0.5f;
private:
	AudioManager* audioMan;
	float timeSinceFired = 1.f;
	std::vector<Bullet> bullets;
	sf::Texture texture;
};


