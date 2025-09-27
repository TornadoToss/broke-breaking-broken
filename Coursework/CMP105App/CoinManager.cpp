#include "CoinManager.h"
#include "Framework/VectorHelper.h"

CoinManager::CoinManager()
{
	texture.loadFromFile("gfx/coins.png");
}

CoinManager::~CoinManager()
{
}

std::vector<Coin> CoinManager::getCoinList() {
	return coins;
}

void CoinManager::kill(int pos) {
	coins.erase(coins.begin() + pos);
}

void CoinManager::update(float dt, sf::RenderWindow* window, Player* player, GuiManager* guiMan)
{
	if (!guiMan->shopOpen) {
		for (int i = 0; i < coins.size(); i++)
		{
			if (coins[i].isAlive())
			{
				coins[i].update(dt, player);
			}
		}
		deathCheck(window);
	}
	else {
		coins.clear();
	}
}

// Spawn new ball
// Find a dead ball, make alive, move to spawn point, give random velocity
void CoinManager::spawn(GameObject* spawnEntity, int val, bool isFromPlayer)
{
	int numCoins;
	int realValue;

	//split coins into random number of coins if possible
	if (val > 5) {
		numCoins = (rand() % 4) + 2;
		realValue = val / numCoins;
	}
	else {
		numCoins = 1;
		realValue = val;
	}

	//initialise coin variables for each coin to spawn
	for (int i = 0; i < numCoins; i++) {
		if (coins.size() > 29) {
			coins.erase(coins.begin());
		}
		coins.push_back(Coin());
		coins[coins.size() - 1].setTexture(&texture);
		if (realValue >= 450) {
			coins[coins.size() - 1].setSize(sf::Vector2f(12, 16));
			coins[coins.size() - 1].setCollisionBox(0, 0, 12, 16);
			coins[coins.size() - 1].setTextureRect(sf::IntRect(39, 0, 12, 16));
		}
		else if (realValue >= 100) {
			coins[coins.size() - 1].setSize(sf::Vector2f(12, 14));
			coins[coins.size() - 1].setCollisionBox(0, 0, 12, 14);
			coins[coins.size() - 1].setTextureRect(sf::IntRect(21, 2, 12, 14));
		}
		else {
			coins[coins.size() - 1].setSize(sf::Vector2f(12, 12));
			coins[coins.size() - 1].setCollisionBox(0, 0, 12, 12);
			coins[coins.size() - 1].setTextureRect(sf::IntRect(4, 4, 12, 12));
		}
		coins[coins.size() - 1].setAlive(true);
		coins[coins.size() - 1].value = realValue;
		coins[coins.size() - 1].fromPlayer = isFromPlayer; //coins from the player aren't affected by altitude bonuses
		coins[coins.size() - 1].setVelocity((rand() % 6) - 3, 0.f);
		coins[coins.size() - 1].setPosition(spawnEntity->getPosition());
	}
}

// Check all ALIVE coins to see if outscreen screen/range, if so make dead
void CoinManager::deathCheck(sf::RenderWindow* window)
{
}

// Render all alive coins
void CoinManager::render(sf::RenderWindow* window)
{
	for (int i = 0; i < coins.size(); i++)
	{
		window->draw(coins[i]);
	}
}

void CoinManager::collisionCheck(LevelMap lvlMap, Player* player, float dt)
{
	if (coins.size() > 0) {
		for (int i = 0; i < coins.size(); i++) {
			if (Collision::checkBoundingBox(player, &coins[i]) and !player->getImmuneStatus()) {
				audioMan->playSoundbyName("coinGet");
				if (player->getPosition().y < 500 and !coins[i].fromPlayer) {
					if (player->getPosition().y < 150) {
						player->setMoneyHeld(player->getMoneyHeld() + (coins[i].value * 2)); //double value if really high up
					}
					else {
						player->setMoneyHeld(player->getMoneyHeld() + (coins[i].value * 1.5)); //1.5x value if somewhat high up
					}
				}
				else {
					player->setMoneyHeld(player->getMoneyHeld() + coins[i].value);
				}
				kill(i);
			}
			else if (!coins[i].followingPlayer) { //only tile collide when not affected by magnesis
				int correspondingTileArray[4]; //array is each corner of the coin
				correspondingTileArray[0] = ((floor((coins[i].getPosition().y) / 32) * 45) + floor(coins[i].getPosition().x / 32));
				correspondingTileArray[1] = ((floor((coins[i].getPosition().y) / 32) * 45) + floor((coins[i].getPosition().x + coins[i].getSize().x) / 32));
				correspondingTileArray[2] = ((floor((coins[i].getPosition().y + coins[i].getSize().y) / 32) * 45) + floor((coins[i].getPosition().x + coins[i].getSize().x) / 32));
				correspondingTileArray[3] = ((floor((coins[i].getPosition().y + coins[i].getSize().y) / 32) * 45) + floor(coins[i].getPosition().x / 32));
				for (int q = 0; q <= 3; q++) {
					if (correspondingTileArray[q] > 0 and correspondingTileArray[q] < lvlMap.getLevel()->size()) {
						tileClass tile = lvlMap.getLevel()->at(correspondingTileArray[q]);
						if (tile.isCollider()) {
							coins[i].collisionResponse(&tile, dt);
						}
					}
					else {
						kill(i);
						break;
					}
				}
			}
		}
	}
}

void CoinManager::setAudioManager(AudioManager* audioManager)
{
	audioMan = audioManager;
}
