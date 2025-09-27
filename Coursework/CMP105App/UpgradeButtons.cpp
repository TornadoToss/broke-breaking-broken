#include "UpgradeButtons.h"

UpgradeButtons::UpgradeButtons(Upgrade* upgrade, bool goForward)
{
	correspondingUpgrade = upgrade;
	goesForward = goForward; //whether the button goes forward or back
	setSize(sf::Vector2f(30, 50));
}

UpgradeButtons::~UpgradeButtons()
{
}

void UpgradeButtons::collisionResponse(Player* player, AudioManager* audio)
{
	if (goesForward) { //do upgrade checks
		if (correspondingUpgrade->currentUpgradeTier < correspondingUpgrade->upgradeValues.size() - 1) {
			correspondingUpgrade->currentUpgradeTier++;
			if (correspondingUpgrade->currentUpgradeTier > correspondingUpgrade->highestUpgradeUnlocked) {
				audio->playSoundbyName("shopSpend");
				player->setMoneyHeld(player->getMoneyHeld() - correspondingUpgrade->upgradePrices.at(correspondingUpgrade->currentUpgradeTier));
				correspondingUpgrade->highestUpgradeUnlocked++;
			}
		}
	}
	else { //downgrade if possible
		if (correspondingUpgrade->currentUpgradeTier > 0) {
			correspondingUpgrade->currentUpgradeTier--;
		}
	}
}
