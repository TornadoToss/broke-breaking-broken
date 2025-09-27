#include "Player.h"
Player::Player() {
	playerTexture.loadFromFile("gfx/player.png");
	setTexture(&playerTexture);
	setSize(sf::Vector2f(34, 34));
	setPosition(40, 900);
	setOrigin(0, 0);
	setCollisionBox(2, 8, 26, 26);

	walk.addFrame(sf::IntRect(4, 4, 17, 17));
	walk.addFrame(sf::IntRect(25, 4, 17, 17));
	walk.addFrame(sf::IntRect(4, 4, 17, 17));
	walk.addFrame(sf::IntRect(46, 4, 17, 17));
	walk.setFrameSpeed(1.f / 6.f);

	jump.addFrame(sf::IntRect(4, 25, 17, 17));
	fall.addFrame(sf::IntRect(25, 25, 17, 17));
	hurt.addFrame(sf::IntRect(45, 25, 17, 17));

	currentAnimation = &walk;

	scale = 200.0f;
	speed = 4.0f;
	timeSinceHit = 0.9;
	currentlyImmune = false;
	gravity = sf::Vector2f(0, 9.8f) * scale;
	stepVelocity = sf::Vector2f(0, 0);
	moneyHeld = 0;
	maxJumps = 2.f;
	maxSpeed = 200.f;
	maxDownwardVelocity = 150.f;
}
Player::~Player() {}

void Player::handleInput(float dt) {
	if (timeSinceJump >= 0.1) {
		if ((input->isKeyDown(sf::Keyboard::Space)) and jumpsLeft > 0) {
			jumpFunc();
		}
	}
	if (input->isKeyDown(sf::Keyboard::A)) {
		facingRight = false;
		if (getVelocity().x > 0) { //accelerate faster if going the wrong way
			setVelocity(getVelocity().x - speed * scale * 3.f * dt, 0);
		}
		else {
			setVelocity(getVelocity().x - speed * scale * dt, 0);
		}
	}
	else if (input->isKeyDown(sf::Keyboard::D)) {
		facingRight = true;
		if (getVelocity().x < 0) { //accelerate faster if going the wrong way
			setVelocity(getVelocity().x + speed * scale * 3.f * dt, 0);
		}
		else {
			setVelocity(getVelocity().x + speed * scale * dt, 0);
		}
	}
	else {
		currentAnimation->reset();
		if (timeSinceHit > 0.40) {
			setVelocity(velocity.x / 1.08f, 0); //decelerate, only when not recently hit
			if (onFloor) {
				setVelocity(velocity.x / 1.25f, 0); //decelerate more on floor
			}
		}
	}
	setTextureRect(currentAnimation->getCurrentFrame());
}

void Player::update(float dt, sf::RenderWindow* window) {
	if (timeSinceHit < 1) {
		currentlyImmune = true;
		timeSinceHit += dt;
		setFillColor(sf::Color(255, 0, 0));
	}
	else {
		currentlyImmune = false;
		setFillColor(sf::Color(255, 255, 255, 255));
	}
	if (timeSinceHit > 0.4) { //player's max velocity should be uncapped to allow for proper knockback
		if (velocity.x > maxSpeed) {
			setVelocity(maxSpeed, 0);
		}
		if (velocity.x < -maxSpeed) {
			//setVelocity(velocity.x / (1 + (std::abs(velocity.x + 200))/30), 0);
			setVelocity(-maxSpeed, 0);
		}
	}
	if (timeSinceJump < 0.1) { //player's max velocity should be uncapped to allow for proper knockback
		timeSinceJump += dt;
	}
	posBeforeUpdate = getPosition();
	if (!onFloor) {
		sf::Vector2f pos = stepVelocity * dt + 0.5f * gravity * dt * dt;
		stepVelocity += gravity * dt;
		if (stepVelocity.y > 0) {
			currentAnimation = &fall;
			if (!input->isKeyDown(sf::Keyboard::S)) { 
				if (stepVelocity.y > maxDownwardVelocity) { //values fresh from **THE PLAYER! Good game design!
					stepVelocity.y = maxDownwardVelocity;
				}
			}
			else {
				if (stepVelocity.y > 700.f) { 
					stepVelocity.y = 700.f;
				}
			}
		}
		move(pos);
	}
	else {
		stepVelocity.y = 0;
	}
	move(velocity * dt);
	onFloor = false;
	animatePlayer(dt);
}

void Player::collisionResponse(tileClass* tile, float dt)
{

	int xDiff = std::abs((tile->getCollisionBox().left + (tile->getCollisionBox().width / 2)) - (getCollisionBox().left + (getCollisionBox().width / 2)));
	int yDiff = std::abs((tile->getCollisionBox().top + (tile->getCollisionBox().height / 2)) - (getCollisionBox().top + (getCollisionBox().height / 2)));

	if (yDiff >= xDiff) { //y col
		if (std::abs(tile->getCollisionBox().top - (getCollisionBox().top + (getCollisionBox().height / 2))) >= std::abs(tile->getCollisionBox().top + tile->getCollisionBox().height) - (getCollisionBox().top + (getCollisionBox().height / 2))) {
			if (!tile->getSemiSolid()) {
				if (stepVelocity.y < 0) {
					velocity.y = 0;
					stepVelocity.y = 0;
				}
				setPosition(getPosition().x, tile->getPosition().y + tile->getSize().y);
			}
		}
		else {
			if ((!tile->getSemiSolid()) or (tile->getSemiSolid() and !(input->isKeyDown(sf::Keyboard::S)))) { //do this if its a full tile, or if it is a semi solid, but the player isnt trying to not collide
				if (velocity.y >= 0) {
					velocity.y = 0;
				}
				if (stepVelocity.y >= 0) {
					setPosition(getPosition().x, tile->getPosition().y - getSize().y);
					stepVelocity.y = 0;
				}
				onFloor = true;
				currentAnimation = &walk;
				jumpsLeft = maxJumps;
			}
		}
	}
	else { //x col
		std::cout << "x collision" << std::endl;
		if (!tile->getSemiSolid()) {
			if (std::abs(tile->getCollisionBox().left - (getCollisionBox().left + (getCollisionBox().width / 2))) >= std::abs((tile->getCollisionBox().left + tile->getCollisionBox().width) - (getCollisionBox().left + (getCollisionBox().width / 2)))) { //left of player, right of tile
				if (abs(velocity.x) > 100) {
					move(-velocity.x * dt, 0);
				}
				else {
					move(100.f * dt, 0);
				}
				setVelocity(0, getVelocity().y);
			}
			else { //right of player left of tile
				if (abs(velocity.x) > 100) {
					move(-velocity.x * dt, 0);
				}
				else {
					move(-100.f * dt, 0);
				}
				setVelocity(0, getVelocity().y);
			}
		}
	}
}

void Player::collisionCheck(LevelMap lvlMap, float dt)
{
	int correspondingTileArray[4];
	correspondingTileArray[0] = ((floor((getCollisionBox().top) / 32) * 45) + floor(getCollisionBox().left / 32));
	correspondingTileArray[1] = ((floor((getCollisionBox().top) / 32) * 45) + floor((getCollisionBox().left + getCollisionBox().width) / 32));
	correspondingTileArray[2] = ((floor((getCollisionBox().top + getCollisionBox().height) / 32) * 45) + floor((getCollisionBox().left + getCollisionBox().width) / 32));
	correspondingTileArray[3] = ((floor((getCollisionBox().top + getCollisionBox().height) / 32) * 45) + floor(getCollisionBox().left / 32));
	for (int q = 0; q <= 3; q++) {
		if (correspondingTileArray[q] > 0 and correspondingTileArray[q] < lvlMap.getLevel()->size()) { //only check collision if within bounds of the world
			tileClass tile = lvlMap.getLevel()->at(correspondingTileArray[q]);
			if (tile.isCollider()) {
				collisionResponse(&tile, dt);
			}
		}
	}
}

void Player::jumpFunc()
{
	timeSinceJump = 0;
	jumpsLeft--;
	onFloor = false;
	currentAnimation = &jump;
	input->setKeyUp(sf::Keyboard::Space);
	stepVelocity = sf::Vector2f(stepVelocity.x, jumpVelocity * scale);
	audioMan->playSoundbyName("jump");
}


//nice function ordering dumbass
int Player::getMoneyHeld()
{
	return moneyHeld;
}

void Player::setMoneyHeld(int k)
{
	moneyHeld = k;
}

bool Player::getImmuneStatus()
{
	return currentlyImmune;
}

void Player::beHurt(float dt, Difficulty* diff)
{
	currentlyImmune = true;
	timeSinceHit = 0;
	if (facingRight) {
		setVelocity(diff->getDifficultyEnemySpeed() * -1.5, getVelocity().y); //always knocked back a little faster than the enemy that hit you travels
	}
	else {
		setVelocity(diff->getDifficultyEnemySpeed() * 1.5, getVelocity().y); // ^
	}
	stepVelocity = sf::Vector2f(stepVelocity.x, -2.5f * scale);
	onFloor = false;
	currentAnimation = &hurt;
}

void Player::animatePlayer(float dt)
{
	if (facingRight) {
		currentAnimation->setFlipped(true);
	}
	else {
		currentAnimation->setFlipped(false);
	}
	currentAnimation->animate(dt);
	setTextureRect(currentAnimation->getCurrentFrame());
}


void Player::reset()
{
	scale = 200.0f;
	speed = 4.0f;
	timeSinceHit = 0.9;
	currentlyImmune = false;
	gravity = sf::Vector2f(0, 9.8f) * scale;
	stepVelocity = sf::Vector2f(0, 0);
	moneyHeld = 0;
	maxJumps = 2.f;
	maxSpeed = 200.f;
	maxDownwardVelocity = 150.f;
	nukesOwned = 0;
	setPosition(40, 900);
}

void Player::setAudioManager(AudioManager* audioManager)
{
	audioMan = audioManager;
}
