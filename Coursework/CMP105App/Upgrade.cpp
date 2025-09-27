#include "Upgrade.h"

Upgrade::Upgrade(std::string pUpgradeName, int pNumUpgradesAvailable, int pHighestUpgradeUnlocked, std::vector<int> pUpgradePrices, std::vector<float> pUpgradeValues, float* pAttributeBoosted)
{
	upgradeName = pUpgradeName;
	numUpgradesAvailable = pNumUpgradesAvailable;
	highestUpgradeUnlocked = pHighestUpgradeUnlocked;
	upgradePrices = pUpgradePrices;
	upgradeValues = pUpgradeValues;
	attributeBoosted = pAttributeBoosted;
	currentUpgradeTier = 0;
}

Upgrade::~Upgrade()
{
}

void Upgrade::update() {
	//set relevant attributes to their current upgrade tier
	*attributeBoosted = upgradeValues[currentUpgradeTier];
}
