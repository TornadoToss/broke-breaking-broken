#include "LevelDecor.h"

LevelDecor::LevelDecor()
{
	shopkeepTexture.loadFromFile("gfx/shopkeep.png");
	signTexture.loadFromFile("gfx/signs.png");
	shopwallsTexture.loadFromFile("gfx/shopwalls.png");

	shopkeepNormal.addFrame(sf::IntRect(0, 0, 26, 28));
	shopkeepNormal.setFrameSpeed(1.f);
	shopkeepTalk.addFrame(sf::IntRect(0, 0, 26, 28));
	shopkeepTalk.addFrame(sf::IntRect(26, 0, 26, 28));
	shopkeepTalk.setFrameSpeed(1.f / 3.f);

	shopkeeper.setTexture(&shopkeepTexture);
	shopkeeper.setTextureRect(sf::IntRect(0, 0, 26, 28));
	shopkeeper.setSize(sf::Vector2f(52, 56));
	shopkeeper.setPosition(sf::Vector2f(1320, 906));

	for (int i = 0; i <= 6; i++) {
		signs.push_back(sf::RectangleShape());
		signs[i].setSize(sf::Vector2f(50, 40));
		signs[i].setTexture(&signTexture);
		signs[i].setTextureRect(sf::IntRect(0 + (i * 50), 0, 50, 40));
	}
	signs[0].setPosition(sf::Vector2f(348, 728));
	signs[1].setPosition(sf::Vector2f(126, 920));
	signs[2].setPosition(sf::Vector2f(250, 824));
	signs[3].setPosition(sf::Vector2f(864, 760));
	signs[4].setPosition(sf::Vector2f(476, 856));
	signs[5].setPosition(sf::Vector2f(1140, 844));
	signs[6].setPosition(sf::Vector2f(1000, 670));

	shopWalls.setSize(sf::Vector2f(165, 120));
	shopWalls.setTexture(&shopwallsTexture);
	shopWalls.setTextureRect(sf::IntRect(0, 0, 82, 60));
	shopWalls.setPosition(1255, 840);
}

LevelDecor::~LevelDecor()
{
}

void LevelDecor::render(sf::RenderWindow* window)
{
	window->draw(shopWalls);
	for (int i = 0; i <= 6; i++) {
		window->draw(signs[i]);
	}
	window->draw(shopkeeper);
}
