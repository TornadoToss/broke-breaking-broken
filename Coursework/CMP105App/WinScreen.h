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

class WinScreen : public BaseLevel {
public:
	WinScreen(sf::RenderWindow* hwnd, Input* in, GameState* gs, AudioManager* aud);
	~WinScreen();

	void handleInput(float dt);
	void update(float dt);
	void render();

private:
	// Default functions for rendering to the screen.


	// Default variables for level class.
	float winScreenTimeElapsed = 0.f;

	sf::View winScreenView;
	GameObject menuButton;
	GameObject exitButton;
	sf::RectangleShape winScreenBackground;
	sf::RectangleShape lightEffect;

	sf::Texture winScreenTexture;
	sf::Texture menuButtonTexture;
	sf::Texture exitButtonTexture;
};