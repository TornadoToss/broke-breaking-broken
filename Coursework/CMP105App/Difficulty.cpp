#include "Difficulty.h"

Difficulty::Difficulty()
{
    currentDifficulty = 0;
    enemyHealths = { 15, 50, 120, 300, 900 };
    enemySpeeds = { 200, 250, 300, 350, 375 };
    enemyKillValues = { 15, 50, 120, 500, 1375 };
    enemySpawnRate = { 5, 3, 1.5, 2, 1.8 };
    numEnemies = { 1, 1, 1, 2, 2 };
}

Difficulty::~Difficulty()
{
}

float Difficulty::getDifficultyEnemyHealth()
{
    return enemyHealths[currentDifficulty];
}

float Difficulty::getDifficultyEnemySpeed()
{
    return enemySpeeds[currentDifficulty];
}

float Difficulty::getDifficultyEnemyValues()
{
    return enemyKillValues[currentDifficulty];
}

float Difficulty::getDifficultySpawnRate()
{
    return enemySpawnRate[currentDifficulty];
}

float Difficulty::getDifficultyEnemyLimit()
{
    return enemyLimit[currentDifficulty];
}

float Difficulty::getDifficultyNumEnemies()
{
    return numEnemies[currentDifficulty];
}

