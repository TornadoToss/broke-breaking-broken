#include "GhostEnemy.h"
GhostEnemy::GhostEnemy() {
	int x = rand() % 2;
	switch (x) {
	case 0:
		setSize(sf::Vector2f(36, 52));
		setCollisionBox(0, 0, 36, 52);
		ghostMove.addFrame(sf::IntRect(0, 0, 36, 52));
		ghostMove.addFrame(sf::IntRect(36, 0, 36, 52));
		ghostMove.addFrame(sf::IntRect(72, 0, 36, 52));
		ghostMove.addFrame(sf::IntRect(109, 0, 36, 52));
		break;
	case 1:
		setSize(sf::Vector2f(34, 76));
		setCollisionBox(0, 0, 34, 76);
		ghostMove.addFrame(sf::IntRect(0, 52, 34, 76));
		ghostMove.addFrame(sf::IntRect(34, 52, 34, 76));
		ghostMove.addFrame(sf::IntRect(68, 52, 34, 76));
		break;
	}
	ghostMove.setFrameSpeed(1.f / 4.f);
	setTextureRect(ghostMove.getCurrentFrame());

}
GhostEnemy::~GhostEnemy() {}

void GhostEnemy::update(float dt, Player* player, Difficulty* diff) {
	if (hurtTimer < 0.08) {
		setFillColor(sf::Color(255, 0, 0, 100)); //fade enemy out if hurt
		hurtTimer += dt;
	}
	else {
		setFillColor(sf::Color(255, 255, 255, 255)); //return enemy to normal if not
	}
	sf::Vector2f direction = VectorHelper::normalise(player->getPosition() - getPosition());
	setVelocity(direction * diff->getDifficultyEnemySpeed());
	setVelocity(getVelocity().x, getVelocity().y * 0.8);
	move(velocity * dt);
	if (velocity.x > 0) {
		ghostMove.setFlipped(true);
	}
	else {
		ghostMove.setFlipped(false);
	}
	setTextureRect(ghostMove.getCurrentFrame());
	ghostMove.animate(dt);
}