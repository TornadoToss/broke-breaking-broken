#pragma once

#include <SFML/Graphics.hpp>
#include "Framework/BaseLevel.h"
#include "Framework/Input.h"
#include "Framework/Collision.h"
#include "LevelMap.h"
#include "Player.h"
#include "BulletManager.h"
#include "EnemyManager.h"
#include "CoinManager.h"
#include "GuiManager.h"
#include "tileClass.h"
#include "Background.h"
#include "Difficulty.h"
#include "LevelDecor.h"
#include <string>
#include <iostream>

class Level : public BaseLevel{
public:
	Level(sf::RenderWindow* hwnd, Input* in, GameState* gs, AudioManager* aud);
	~Level();

	void handleInput(float dt);
	void update(float dt);
	void playMusic();
	void render();
	void resetLevel();

private:
	// Default functions for rendering to the screen.
	

	// Default variables for level class.
	bool upgradesInitialised = false;
	sf::View view;
	LevelMap tileMap;
	Player player;
	sf::Texture playerTexture;
	BulletManager bulletManager;
	EnemyManager enemyManager;
	CoinManager coinManager;
	GuiManager guiManager;
	Background backGround;
	Difficulty difficulty;
	LevelDecor levelDecor;
};