#pragma once
#include "Player.h"
class Upgrade
{
public:
	Upgrade(std::string upgradeName, int numUpgradesAvailable, int highestUpgradeUnlocked, std::vector<int> upgradePrices, std::vector<float> upgradeValues, float* attributeBoosted);
	~Upgrade();
	void update();
	std::string upgradeName;
	std::string upgradeDescription;
	int numUpgradesAvailable;
	int highestUpgradeUnlocked;
	std::vector<float> upgradeValues;
	std::vector<int> upgradePrices;
	float* attributeBoosted;
	int currentUpgradeTier;
};

