#pragma once
#include "Player.h"
#include "GuiManager.h"
#include "GhostEnemy.h"
#include "Coin.h"
#include "LevelMap.h"
#include "Framework/Collision.h"
#include <cstdlib>
#include <math.h>
#include <iostream>
#include <vector>
class CoinManager
{
public:
	CoinManager();
	~CoinManager();
	void spawn(GameObject* spawnEntity, int val, bool isFromPlayer);
	void update(float dt, sf::RenderWindow* window, Player* player, GuiManager* guiMan);
	void deathCheck(sf::RenderWindow* window);
	void render(sf::RenderWindow* window);
	void kill(int);
	void collisionCheck(LevelMap, Player*, float);
	void setAudioManager(AudioManager* audioManager);
	std::vector<Coin> getCoinList();
private:
	AudioManager* audioMan;
	std::vector<Coin> coins;
	sf::Texture texture;
};
