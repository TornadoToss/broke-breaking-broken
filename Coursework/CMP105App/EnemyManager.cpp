#include "EnemyManager.h"
#include "Framework/VectorHelper.h"

EnemyManager::EnemyManager()
{
	enemyTexture.loadFromFile("gfx/ghosts.png");
}

EnemyManager::~EnemyManager()
{
}

void EnemyManager::setDifficulty(Difficulty* difficulty)
{
	diff = difficulty;
}

std::vector<GhostEnemy> EnemyManager::getEnemyList() {
	return enemies;
}

void EnemyManager::kill(int pos) {
	enemies.erase(enemies.begin() + pos);
}

void EnemyManager::collisionCheck(BulletManager* bulletMan, Player* player, CoinManager* coinMan, float dt)
{
	if (enemies.size() > 0) {
		for (int i = 0; i < enemies.size(); i++) {
			if (!player->getImmuneStatus()) {
				if (Collision::checkBoundingBox(player, &enemies[i])) {
					player->beHurt(dt, diff);
					if (player->getMoneyHeld() > 0) {
						audioMan->playSoundbyName("playerHurt");
						if (player->getMoneyHeld() / 4 > 1) {
							coinMan->spawn(player, (player->getMoneyHeld() / 4), true);
							player->setMoneyHeld((player->getMoneyHeld() / 2));
						}
						else { //lose all your money if it can't be quartered
							coinMan->spawn(player, (player->getMoneyHeld()), true);
							player->setMoneyHeld(0);
						}
					}
					else {
						audioMan->playSoundbyName("playerHurtCoinless");
					}
					kill(i);
					break;
				}
			}
			if (bulletMan->getBulletList().size() > 0) {
				if (enemies[i].hurtTimer >= 0.035) {
					for (int j = 0; j < bulletMan->getBulletList().size(); j++) {
						if (Collision::checkBoundingBox(&bulletMan->getBulletList().at(j), &enemies[i])) {
							audioMan->playSoundbyName("ghostHurt");
							enemies[i].health = (enemies[i].health - bulletMan->getBulletList().at(j).damage);
							enemies[i].hurtTimer = 0;
							bulletMan->pierceDecrement(j);
							if (bulletMan->getBulletList().at(j).pierce == 0) {
								bulletMan->kill(j);
							}
						}
					}
				}
			}
		}
	}
}

void EnemyManager::reset()
{
	enemies.clear();
}

void EnemyManager::setAudioManager(AudioManager* audioManager)
{
	audioMan = audioManager;
}

void EnemyManager::update(float dt, sf::RenderWindow* window, Player* player, CoinManager* coinMan, GuiManager* guiMan, Input* input)
{
	if (guiMan->shopOpen) {
		enemies.clear();
		spawnTimer = 0;
	}
	else {
		spawnTimer += dt;
		if (spawnTimer > diff->getDifficultySpawnRate()) {
			spawnTimer = 0;
			for (int i = 0; i < diff->getDifficultyNumEnemies(); i++) {
				spawn(window, player, input, guiMan);
			}
		}
		for (int i = 0; i < enemies.size(); i++)
		{
			enemies[i].update(dt, player, diff);
			if (enemies[i].health <= 0) {
				coinMan->spawn(&enemies[i], diff->getDifficultyEnemyValues(), false);
				kill(i);
				audioMan->playSoundbyName("enemyHurt");
			}
		}
	}
	deathCheck(window);
}

// Spawn new ball
// Find a dead ball, make alive, move to spawn point, give random velocity
void EnemyManager::spawn(sf::RenderWindow* window, Player* player, Input* input, GuiManager* guiMan)
{
	if (guiMan->readyToFight) {
		if (enemies.size() < 10) {
			enemies.push_back(GhostEnemy());
			enemies[enemies.size() - 1].setTexture(&enemyTexture);
			enemies[enemies.size() - 1].setAlive(true);
			enemies[enemies.size() - 1].health = diff->getDifficultyEnemyHealth();

			//direction found from between the player and enemy
			sf::Vector2f currentPosition = sf::Vector2f(player->getPosition().x, player->getPosition().y);
			sf::Vector2f direction = VectorHelper::normalise(player->getPosition() - enemies[enemies.size() - 1].getPosition());
			enemies[enemies.size() - 1].setVelocity(direction * diff->getDifficultyEnemySpeed());
			int randomLocation = rand() % 8;
			switch (randomLocation) { 
			case 0:
				enemies[enemies.size() - 1].setPosition(player->getPosition() + sf::Vector2f(0, 500));
				break;
			case 1:
				enemies[enemies.size() - 1].setPosition(player->getPosition() + sf::Vector2f(700, 500));
				break;
			case 2:
				enemies[enemies.size() - 1].setPosition(player->getPosition() + sf::Vector2f(-700, 500));
				break;
			case 3:
				enemies[enemies.size() - 1].setPosition(player->getPosition() + sf::Vector2f(700, 0));
				break;
			case 4:
				enemies[enemies.size() - 1].setPosition(player->getPosition() + sf::Vector2f(-700, 0));
				break;
			case 5:
				enemies[enemies.size() - 1].setPosition(player->getPosition() + sf::Vector2f(0, -500));
				break;
			case 6:
				enemies[enemies.size() - 1].setPosition(player->getPosition() + sf::Vector2f(700, -500));
				break;
			case 7:
				enemies[enemies.size() - 1].setPosition(player->getPosition() + sf::Vector2f(-700, -500));
				break;
			}
		}
	}
}

// Check all ALIVE enemies to see if outscreen screen/range, if so make dead
void EnemyManager::deathCheck(sf::RenderWindow* window)
{
}

// Render all alive enemies
void EnemyManager::render(sf::RenderWindow* window)
{
	for (int i = 0; i < enemies.size(); i++)
	{
		window->draw(enemies[i]);
	}
}