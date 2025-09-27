#pragma once
#include "Framework/GameObject.h"
#include "Upgrade.h"

class UpgradeButtons : public GameObject
{
public:
	UpgradeButtons(Upgrade* upgrade, bool goForward);
	~UpgradeButtons();
	Upgrade* correspondingUpgrade;
	bool goesForward;
	void collisionResponse(Player* player, AudioManager* audio);
	bool isClickable;
};

