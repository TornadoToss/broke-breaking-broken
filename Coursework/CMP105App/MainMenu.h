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

class MainMenu : public BaseLevel {
public:
	MainMenu(sf::RenderWindow* hwnd, Input* in, GameState* gs, AudioManager* aud);
	~MainMenu();

	void handleInput(float dt);
	void update(float dt);
	void render();

private:
	// Default functions for rendering to the screen.


	// Default variables for level class.
	sf::View menuView;
	GameObject playButton;
	GameObject exitButton;
	sf::RectangleShape mainMenuBackground;

	sf::Texture mainMenuTexture;
	sf::Texture playButtonTexture;
	sf::Texture exitButtonTexture;
};