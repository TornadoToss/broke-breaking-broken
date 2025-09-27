#include "BulletManager.h"
#include "Framework/VectorHelper.h"

BulletManager::BulletManager()
{
	texture.loadFromFile("gfx/kyletiles.png");
}

BulletManager::~BulletManager()
{
}

std::vector<Bullet> BulletManager::getBulletList() {
	return bullets;
}

void BulletManager::kill(int pos) {
	bullets.erase(bullets.begin() + pos); //deletes bullet at given position in the list
}

void BulletManager::pierceDecrement(int j)
{
	bullets[j].pierce--; //remove pierce from bullet in list
}

void BulletManager::reset()
{
	bullets.clear(); //delete all bullets
}

void BulletManager::setAudioManager(AudioManager* audioManager)
{
	audioMan = audioManager; //set pointer to audio manager
}

void BulletManager::update(float dt, sf::RenderWindow* window)
{
	//lower volume of gun sounds if the gun fires fast enough, to spare ears
	if (autofireTime < 0.1) {
		audioMan->getSound("gunFire")->setVolume(50);
		audioMan->getSound("bulletImpact")->setVolume(50);
	}
	else {
		audioMan->getSound("gunFire")->setVolume(100);
		audioMan->getSound("bulletImpact")->setVolume(100);
	}

	//increment time variable
	timeSinceFired += dt;
	
	//update all bullets
	for (int i = 0; i < bullets.size(); i++)
	{
		bullets[i].update(dt);
	}
}

void BulletManager::spawn(sf::RenderWindow* window, Player* player, Input* input)
{
	audioMan->playSoundbyName("gunFire");

	//reset time since fired when bullet is fired
	timeSinceFired = 0;

	//initialise bullet variables
	bullets.push_back(Bullet());
	bullets[bullets.size() - 1].setTexture(&texture);
	bullets[bullets.size() - 1].setSize(sf::Vector2f(2, 29));
	bullets[bullets.size() - 1].setCollisionBox(-1, -1, 4, 4);
	bullets[bullets.size() - 1].setOrigin(1, 1);

	//damage will be 0.85-1.15x at random
	float damageVariance = ((static_cast<float>(rand() % 30) / 100) + 0.85); 
	bullets[bullets.size() - 1].damage = (baseBulletDamage * damageVariance);
	bullets[bullets.size() - 1].pierce = 3;

	//get where the bullet should be going
	sf::Vector2i mousePos = sf::Mouse::getPosition(*window);
	sf::Vector2f worldMousePos = window->mapPixelToCoords(mousePos, window->getView());
	sf::Vector2f currentPosition = sf::Vector2f(player->getPosition().x, player->getPosition().y);
	sf::Vector2f direction = VectorHelper::normalise(worldMousePos - currentPosition);

	//atan2 gets the value in radians, multiplying by 180/3.14 gets it into degrees, subtract 90 due to way the texture is laid out
	bullets[bullets.size() - 1].setRotation(atan2((player->getPosition().y - worldMousePos.y), (player->getPosition().x - worldMousePos.x)) * 180 / 3.14 - 90);
	bullets[bullets.size() - 1].setVelocity(direction * baseBulletSpeed);

	//adjust spawn position based on which way the player is facing to emulate bullets coming from the gun
	if (player->facingRight) {
		bullets[bullets.size() - 1].setPosition(player->getPosition() + sf::Vector2f(20, 26));
	}
	else {
		bullets[bullets.size() - 1].setPosition(player->getPosition() + sf::Vector2f(10, 26));
	}
}

void BulletManager::handleInput(sf::RenderWindow* window, Player* player, Input* input)
{
	//spawn on click
	if (input->isLeftMousePressed()) {
		spawn(window, player, input);
	}
	//also spawn on hold, but only adhering to the auto fire rate
	if (input->isLeftMouseDown() and timeSinceFired > autofireTime) {
		spawn(window, player, input);
	}
}

// Check all ALIVE bullets to see if outscreen screen/range, if so make dead
void BulletManager::deathCheck(sf::RenderWindow* window)
{
	//check if all bullets are in range of the map, and kill ones that aren't
	for (int i = 0; i < bullets.size(); i++)
	{
			if (bullets[i].getPosition().x > 3000)
			{
				bullets.erase(bullets.begin() + i);
			}
			else if (bullets[i].getPosition().x < -800)
			{
				bullets.erase(bullets.begin() + i);
			}
			else if (bullets[i].getPosition().y > window->getSize().y)
			{
				bullets.erase(bullets.begin() + i);
			}
			else if (bullets[i].getPosition().y < 3000)
			{
				bullets.erase(bullets.begin() + i);
			}
	}
}

// Render all bullets
void BulletManager::render(sf::RenderWindow* window)
{
	for (int i = 0; i < bullets.size(); i++)
	{
		window->draw(bullets[i]);
	}
}

void BulletManager::collisionCheck(LevelMap lvlMap)
{
	if (bullets.size() > 0) {
		for (int i = 0; i < bullets.size(); i++) {
			int correspondingTile = ((floor(bullets[i].getPosition().y / 32) * 45) + floor(bullets[i].getPosition().x / 32));
			if (correspondingTile > 0 and correspondingTile < lvlMap.getLevel()->size()) {
				tileClass tile = lvlMap.getLevel()->at(correspondingTile);
				if (tile.isCollider()) {
					if (tile.getSemiSolid() and bullets[i].getVelocity().y < 0) {} //dont kill if moving up through semisolid
					else {
						audioMan->playSoundbyName("bulletImpact");
						kill(i);
					}
				}
			}
			else {
				//if bullet isn't in a valid tile, kill it
				kill(i);
			}
		}
	}
}
