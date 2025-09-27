#pragma once
#include <cstdlib>
#include <math.h>
#include <iostream>
#include <vector>

class Difficulty
{
public:
	Difficulty();
	~Difficulty();

	float currentDifficulty;
	float getDifficultyEnemyHealth();
	float getDifficultyEnemySpeed();
	float getDifficultyEnemyValues();
	float getDifficultySpawnRate();
	float getDifficultyEnemyLimit();
	float getDifficultyNumEnemies();
private:
	std::vector<float> enemyHealths; //guess
	std::vector<float> enemySpeeds; //how fast they move
	std::vector<float> enemyKillValues; //how much each kill is worth
	std::vector<float> enemySpawnRate; //how often they spawn
	std::vector<float> enemyLimit; //max that can exist at once
	std::vector<float> numEnemies; //num enemies to spawn
};

