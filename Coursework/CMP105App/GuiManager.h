#pragma once
#include "Player.h"
#include "GhostEnemy.h"
#include "Coin.h"
#include "LevelMap.h"
#include "BulletManager.h" //"But Eryth! Why would a simple *gui class* need access to all of these classes with no UI elements?"
#include "Framework/Collision.h"
#include "Framework/GameObject.h"
#include "UpgradeButtons.h"
#include "LevelDecor.h"
#include "Upgrade.h"
#include "Difficulty.h"
#include <cstdlib>
#include <math.h>
#include <iostream>
#include <vector>
class GuiManager
{
public:
	GuiManager();
	~GuiManager();
	void spawn(GameObject* spawnEntity);
	void render(sf::RenderWindow* window);
	void update(float dt, sf::RenderWindow* window, sf::View* view, Player* player);
	void handleInput(float dt, sf::RenderWindow* window, Player* player, LevelDecor* levelDecor);
	void setInput(Input* in);
	void initialiseUpgradeList(Player* player, BulletManager* bulletManager, Difficulty* difficulty);
	void reset(Player* player, BulletManager* bulletManager, Difficulty* difficulty);
	void setAudioManager(AudioManager* audioManager);

	bool shopOpen;
	bool readyToFight = false;
private:
	bool hasClicked = false; //buttons shouldn't be able to be hold rapid-fired like the gun. you can intuit why
	AudioManager* audioMan;
	Input* input;
	std::vector<Upgrade> upgradeList;
	std::vector<UpgradeButtons> upgradeButtons;
	std::vector<sf::Text> upgradeNameTexts;
	std::vector<sf::Text> upgradeInfoTexts;
	std::vector<GameObject> generalUpgradeHitboxes; 
	sf::Texture buttonTextureUp;
	sf::Texture buttonTextureDown;
	sf::RectangleShape upgradeBackground;
	sf::RectangleShape descriptionBackground;
	sf::Texture descriptionTexture;
	sf::Texture upgradeBGTexture;
	sf::Font font;
	sf::Text upgradeDescriptionText;
	sf::Text moneyUI;
};

