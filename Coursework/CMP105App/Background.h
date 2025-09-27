#pragma once
#include "Framework/GameObject.h"
#include "Player.h"

class Background
{
public:
	Background();
	~Background();
	void moveCityBackground(Player* player);
	void render(sf::RenderWindow* window);

private:
	sf::RectangleShape cityBackground;
	sf::RectangleShape tileBorders;
	sf::Texture cityTexture;
	sf::Texture tileBorderTexture;
};

