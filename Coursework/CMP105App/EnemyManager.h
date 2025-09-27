#pragma once
#include "Player.h"
#include "GhostEnemy.h"
#include "BulletManager.h"
#include "CoinManager.h"
#include "GuiManager.h"
#include "Difficulty.h"
#include <math.h>
#include <iostream>
#include <vector>
class EnemyManager
{
public:
	EnemyManager();
	~EnemyManager();

	void setDifficulty(Difficulty* difficulty);

	void spawn(sf::RenderWindow* window, Player* player, Input* input, GuiManager* guiMan);
	void update(float dt, sf::RenderWindow* window, Player* player, CoinManager* coinMan, GuiManager* guiMan, Input* input);
	void deathCheck(sf::RenderWindow* window);
	void render(sf::RenderWindow* window);
	void kill(int);
	void collisionCheck(BulletManager* bulletMan, Player* player, CoinManager* coinMan, float dt);
	void reset();
	void setAudioManager(AudioManager* audioManager);
	std::vector<GhostEnemy> getEnemyList();
private:
	AudioManager* audioMan;
	Difficulty* diff;
	float spawnTimer;
	std::vector<GhostEnemy> enemies;
	sf::Texture enemyTexture;
};
