#include "Background.h"

Background::Background()
{
	cityTexture.loadFromFile("gfx/cityBackground.png");
	cityBackground.setTexture(&cityTexture);
	cityBackground.setSize(sf::Vector2f(1400, 1400));
	cityBackground.setOrigin(600, 850);

	tileBorderTexture.loadFromFile("gfx/tileborders.png");
	tileBorders.setTexture(&tileBorderTexture);
	tileBorders.setSize(sf::Vector2f(3000, 3000));
	tileBorders.setPosition(-715, -1107);
}

Background::~Background()
{
}

void Background::moveCityBackground(Player* player)
{
	//move a little relative to player's position for pseudo-parallax effect
	cityBackground.setPosition(player->getPosition() + sf::Vector2f(10, 0) - sf::Vector2f(player->getPosition().x / 10, player->getPosition().y / 10));
}

void Background::render(sf::RenderWindow* window)
{
	window->draw(cityBackground);
	window->draw(tileBorders);
}
