#pragma once

#include <SFML/Graphics.hpp>
#include "Framework/BaseLevel.h"
#include "Framework/Input.h"
#include "Framework/Collision.h"
#include "LevelMap.h"
#include "Player.h"
#include "Level.h"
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

class Pause : public BaseLevel {
public:
	Pause(sf::RenderWindow* hwnd, Input* in, GameState* gs, AudioManager* aud);
	~Pause();

	void handleInput(float dt);
	void update(float dt);
	void render();

private:
	// Default functions for rendering to the screen.


	// Default variables for level class.
	sf::View pauseView;
	GameObject resumeButton;
	GameObject returnToMenuButton;
	sf::RectangleShape pauseButtonsBackground;
	sf::RectangleShape dimEffect;

	sf::Texture mainPauseTexture;
	sf::Texture resumeTexture;
	sf::Texture quitTitleTexture;
};