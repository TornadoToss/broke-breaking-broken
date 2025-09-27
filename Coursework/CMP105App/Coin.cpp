#include "Coin.h"
Coin::Coin()
{
}
Coin::~Coin()
{
}

float Coin::getDistanceFromPlayer(Player* player) {
	float distanceFromPlayer = 0;

	//pythagorean theorem to find distance
	float xDistance = abs((getPosition().x + (getSize().x / 2)) - (player->getPosition().x + (player->getSize().x / 2)));
	float yDistance = abs((getPosition().y + (getSize().y / 2)) - (player->getPosition().y + (player->getSize().y / 2)));

	distanceFromPlayer = sqrt(pow(xDistance, 2) + pow(yDistance, 2));

	return distanceFromPlayer;
}

void Coin::update(float dt, Player* player)
{
	//coin magnesis effect
	if (getDistanceFromPlayer(player) < player->coinMagnetRange) {
		followingPlayer = true;
		sf::Vector2f direction = VectorHelper::normalise(player->getPosition() - getPosition());
		setVelocity(direction * 600.f);
		move(velocity * dt);
	}

	//normal physics
	else {
		followingPlayer = false;
		if (velocity.x > 200.0f) {
			setVelocity(velocity.x / (1 + ((velocity.x - 200) / 30)), 0);
		}
		if (velocity.x < -200.0f) {
			setVelocity(velocity.x / (1 + (std::abs(velocity.x + 200)) / 30), 0);
		}
		//apply gravoty if not on floor
		if (!onFloor) {
			sf::Vector2f pos = sf::Vector2f(velocity.x, ((velocity.y * dt) + (0.5f * 9.8f * dt * dt)));
			velocity.y += 9.8f * 150.0f * dt;
			if (velocity.y > 300.f) {
				velocity.y = 300.f;
			}
			move(pos);
		}
		else {
			velocity.y = 0;
			velocity.x = velocity.x / 1.2;
		}
		move(velocity * dt);
		onFloor = false;
	}
}
void Coin::collisionResponse(tileClass* tile, float dt) {
	int xDiff = std::abs((tile->getCollisionBox().left + (tile->getCollisionBox().width / 2)) - (getCollisionBox().left + (getCollisionBox().width / 2)));
	int yDiff = std::abs((tile->getCollisionBox().top + (tile->getCollisionBox().height / 2)) - (getCollisionBox().top + (getCollisionBox().height / 2)));

	if (yDiff >= xDiff) { //y collision
		if (velocity.y >= 0) {
			velocity.y = 0;
			setPosition(getPosition().x, tile->getPosition().y - getSize().y);
		}
		onFloor = true;
	}
	else { //x collision
		if (!tile->getSemiSolid()) {
			if (std::abs(tile->getCollisionBox().left - (getCollisionBox().left + (getCollisionBox().width / 2))) >= std::abs((tile->getCollisionBox().left + tile->getCollisionBox().width) - (getCollisionBox().left + (getCollisionBox().width / 2)))) { //left of coin, right of tile
				setVelocity(0, getVelocity().y);
				move(200.0f * dt, 0);
			}
			else { //right of coin left of tile
				setVelocity(0, getVelocity().y);
				move(-200.0f * dt, 0);
			}
		}
	}
}