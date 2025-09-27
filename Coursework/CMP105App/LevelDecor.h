#pragma once
#include "Framework/GameObject.h"
#include "Player.h"
#include "GhostEnemy.h"
#include "Coin.h"
#include "LevelMap.h"
#include "Framework/Collision.h"
#include <cstdlib>
#include <math.h>
#include <iostream>
#include <vector>

class LevelDecor
{
public:
	LevelDecor();
	~LevelDecor();
	void render(sf::RenderWindow* window);
	GameObject shopkeeper;
	std::vector<sf::RectangleShape> signs;
	sf::RectangleShape shopWalls;
	Animation* currentAnimation;
	Animation shopkeepNormal;
	Animation shopkeepTalk;
private:
	sf::Texture shopwallsTexture;
	sf::Texture shopkeepTexture;
	sf::Texture signTexture;
};

