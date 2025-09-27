#include "GuiManager.h"

GuiManager::GuiManager()
{
	if (!font.loadFromFile("font/pmscript.ttf")) {
		std::cout << "font not found" << std::endl;
	}
	buttonTextureUp.loadFromFile("gfx/Upgradebutton.png");
	buttonTextureDown.loadFromFile("gfx/Downgradebutton.png");
	descriptionTexture.loadFromFile("gfx/shopkeepSpeech.png");
	upgradeBGTexture.loadFromFile("gfx/upgradeMenuBackground.png");

	moneyUI.setFont(font);
	moneyUI.setCharacterSize(30);
	moneyUI.setFillColor(sf::Color::White);
	moneyUI.setOutlineColor(sf::Color::Black);
	moneyUI.setOutlineThickness(2.5f);
	moneyUI.setString("test");

	upgradeBackground.setTexture(&upgradeBGTexture);
	upgradeBackground.setSize(sf::Vector2f(410.f, 735.f));

	descriptionBackground.setSize(sf::Vector2f(410, 372));
	descriptionBackground.setTexture(&descriptionTexture);

	upgradeDescriptionText.setFont(font);
	upgradeDescriptionText.setCharacterSize(17);
	upgradeDescriptionText.setFillColor(sf::Color::Black);
	upgradeDescriptionText.setString("test");

}

GuiManager::~GuiManager()
{
}

void GuiManager::spawn(GameObject* spawnEntity)
{
}

void GuiManager::render(sf::RenderWindow* window)
{
	window->draw(moneyUI);
	if (shopOpen) {
		window->draw(upgradeBackground);
		window->draw(descriptionBackground);
		window->draw(upgradeDescriptionText);
		for (int i = 0; i < upgradeNameTexts.size(); i++)
		{
			window->draw(upgradeNameTexts[i]);
		}
		for (int i = 0; i < upgradeInfoTexts.size(); i++)
		{
			window->draw(upgradeInfoTexts[i]);
		}
		for (int i = 0; i < upgradeButtons.size(); i++)
		{
			window->draw(upgradeButtons[i]);
		}
	}
}

void GuiManager::update(float dt, sf::RenderWindow* window, sf::View* view, Player* player)
{
	for (int i = 0; i < upgradeList.size(); i++)
	{
		upgradeList[i].update();
	}

	std::string moneyString = "Money: $" + std::to_string(player->getMoneyHeld());
	moneyUI.setString(moneyString);
	moneyUI.setPosition((player->getPosition() + (0.5f * (player->getSize()))) - (0.5f * (view->getSize())) + sf::Vector2f(5, 3)); //top left of the screen

	//only handle shop elements while shop is actually open
	if (shopOpen) {
		upgradeBackground.setPosition((player->getPosition() + sf::Vector2f(-580, -330)));
		descriptionBackground.setPosition((player->getPosition() + sf::Vector2f(175, -340)));
		upgradeDescriptionText.setPosition((player->getPosition() + sf::Vector2f(277, -325)));
		for (int i = 0; i < upgradeNameTexts.size(); i++)
		{
			upgradeNameTexts[i].setPosition(sf::Vector2f(player->getPosition() + sf::Vector2f(-475, -270 + (i * 60))));
		}
		upgradeInfoTexts[0].setString(("Level: " + std::to_string(upgradeList[0].currentUpgradeTier + 1))); //DIFFICULTY SETTING
		upgradeInfoTexts[0].setPosition(sf::Vector2f(player->getPosition() + sf::Vector2f(-470, -240)));
		for (int i = 1; i < upgradeInfoTexts.size(); i++) {
			std::string nextLevelCost;
			if (upgradeList[i].highestUpgradeUnlocked + 1 >= upgradeList[i].upgradePrices.size()) { //if upgrade is maxed out
				nextLevelCost = "Maxed out!";
			}
			else { //if not maxed out, get the next upgrade price
				nextLevelCost = std::to_string(upgradeList[i].upgradePrices[upgradeList[i].highestUpgradeUnlocked + 1]);
				nextLevelCost = "$" + nextLevelCost;
			}
			upgradeInfoTexts[i].setString(("Level: " + std::to_string(upgradeList[i].currentUpgradeTier + 1) + ", Next: " + nextLevelCost));
			upgradeInfoTexts[i].setPosition(sf::Vector2f(player->getPosition() + sf::Vector2f(-470, -240 + (i*60))));
		}
		for (int i = 0; i < upgradeButtons.size(); i++)
		{
			if (i % 2 == 0) { //downgrade buttons
				upgradeButtons[i].setPosition(sf::Vector2f(player->getPosition() + sf::Vector2f(-570, -270 + (i/2 * 60))));
				if ((upgradeButtons[i].correspondingUpgrade->currentUpgradeTier - 1) < 0) {
					upgradeButtons[i].setFillColor(sf::Color(255, 255, 255, 0));
					upgradeButtons[i].isClickable = false;
				}
				else {
					upgradeButtons[i].setFillColor(sf::Color(255, 255, 255, 255));
					upgradeButtons[i].isClickable = true;
				}
			}
			else { //upgrade buttons
				upgradeButtons[i].setPosition(sf::Vector2f(player->getPosition() + sf::Vector2f(-215, -270 + (i/2 * 60))));
				if ((upgradeButtons[i].correspondingUpgrade->currentUpgradeTier + 1) < upgradeButtons[i].correspondingUpgrade->upgradePrices.size()) {
					if ((player->getMoneyHeld() < upgradeButtons[i].correspondingUpgrade->upgradePrices.at(upgradeButtons[i].correspondingUpgrade->currentUpgradeTier + 1)) and upgradeButtons[i].correspondingUpgrade->highestUpgradeUnlocked < upgradeButtons[i].correspondingUpgrade->currentUpgradeTier + 1) { //im as lost as you are
						upgradeButtons[i].setFillColor(sf::Color(255, 255, 255, 100)); //greyed out
						upgradeButtons[i].isClickable = false;
					}
					else {
						upgradeButtons[i].setFillColor(sf::Color(255, 255, 255, 255)); //normal
						upgradeButtons[i].isClickable = true;
					}
				}
				else {
					upgradeButtons[i].setFillColor(sf::Color(255, 255, 255, 0)); //hidden
					upgradeButtons[i].isClickable = false;
				}
			}
		}
		for (int i = 0; i < generalUpgradeHitboxes.size(); i++) {
			generalUpgradeHitboxes[i].setPosition(sf::Vector2f(player->getPosition() + sf::Vector2f(-570, -270 + (i*60))));
		}
	}
}

void GuiManager::handleInput(float dt, sf::RenderWindow* window, Player* player, LevelDecor* levelDecor)
{
	if (player->getPosition().x > 1240) {
		//open shop ui when in shop
		shopOpen = true;
	}
	else {
		shopOpen = false;
		levelDecor->currentAnimation = &(levelDecor->shopkeepNormal);
		levelDecor->shopkeeper.setTextureRect(levelDecor->currentAnimation->getCurrentFrame());
	}
	if (shopOpen) {
		//get mouse position
		sf::Vector2i mousePos = sf::Mouse::getPosition(*window);
		sf::Vector2f worldMousePos = window->mapPixelToCoords(mousePos, window->getView());
		bool mouseOverDescription = false;

		//check if mouse is over the upgrade and display relevant description text
		for (int i = 0; i < generalUpgradeHitboxes.size(); i++) {
			if (Collision::checkBoxAndPoint(&generalUpgradeHitboxes[i], sf::Vector2i(worldMousePos))) {
				levelDecor->currentAnimation = &(levelDecor->shopkeepTalk);
				upgradeDescriptionText.setString(upgradeList[i].upgradeDescription);
				mouseOverDescription = true;
				break;
			}
		}
		if (!mouseOverDescription) {
			if (upgradeList.at(1).highestUpgradeUnlocked < 1) { //have to acquire the double jump upgrade before ghosts can spawn
				readyToFight = false;
				upgradeDescriptionText.setString("Hey, kid. You look like you \ncould use a hand. Good thing \nI'm here to sell you stuff and \nmake ya stronger, bahahah!\n\nI'll give you the first Extra \nJumps upgrade for free, but \njust so ya know, they're \ngonna cost you from here on \nout.\n\nIf you need some funds, kill \nsome of those spirits outside. \nI hear they were all pretty \nrich before they were dead.\n\nBy the way, coins from \nhigher up are worth more. Not \nreally sure why... something to \ndo with the sun?");
				levelDecor->currentAnimation = &(levelDecor->shopkeepTalk); //no upgrades acquired
			}
			else {
				readyToFight = true;
				upgradeDescriptionText.setString("Welcome back, kid. Hope you've \nbrought some cash with ya. \n\nDon't forget coins from \nhigher up are worth way more. \nIf you stick to the upper \nreaches of the city, you'll \nget way richer way faster, \nwhich means I get richer \nway faster, bahahah!");
				levelDecor->currentAnimation = &(levelDecor->shopkeepTalk);
			}
		}
		levelDecor->currentAnimation->animate(dt);
		levelDecor->shopkeeper.setTextureRect(levelDecor->currentAnimation->getCurrentFrame());
		if (input->isLeftMouseDown() and hasClicked == false) {
			hasClicked = true;
			for (int i = 0; i < upgradeButtons.size(); i++) {

				//if colliding on click, do what the button should do
				if ((Collision::checkBoxAndPoint(&upgradeButtons[i], sf::Vector2i(worldMousePos))) and upgradeButtons[i].isClickable) {
					input->setLeftMouse(Input::MouseState::UP);
					upgradeButtons[i].collisionResponse(player, audioMan);
					return;
				}
			}
		}
	}
	if (!input->isLeftMouseDown()) {
		hasClicked = false;
	}
}

void GuiManager::setInput(Input* in)
{
	input = in;
}

//this is what years of python does to a mf. the cleanest array manipulation youve seen yet
void GuiManager::initialiseUpgradeList(Player* player, BulletManager* bulletManager, Difficulty* difficulty) {
	//(upgrade name, number of upgrades, highest one to start with, vector of prices, vector of values, attribute affected)
	upgradeList.push_back(Upgrade("Enemy Intensity", 5, 4, { 0, 0, 0, 0, 0 }, { 0, 1, 2, 3, 4 }, &difficulty->currentDifficulty));
	upgradeList[upgradeList.size() - 1].upgradeDescription = "You ever think the enemies \noutside aren't giving you \nany trouble? Wish they were \nharder? Wish they dropped \nmore coins? I've got the \nsolution to it all, kid. \n\nHow do I do it? I just play \nImagine Dragons in a \nfrequency only they can hear. \nThey hate that shit.";
	upgradeList.push_back(Upgrade("Extra Jumps", 5, 0, { 0, 0, 20, 80, 400, 20000 }, { 1, 2, 3, 5, 10, 999 }, &player->maxJumps));
	upgradeList[upgradeList.size() - 1].upgradeDescription = "You seem pretty athletic, kid. \nGotta hand it to ya, you've \ngot a pretty decent grasp on \njumping off of solid material, \nbut all the cool guys these \ndays are jumping on thin air... \nor they're dead. You've seen \noutside, right?\n\nWith this upgrade, you can \nhit [SPACEBAR] in midair to \njump some more.";
	upgradeList.push_back(Upgrade("Maxmium Speed", 5, 0, { 0, 50, 250, 1000, 5000 }, { 200, 250, 300, 400, 500 }, &player->maxSpeed));
	upgradeList[upgradeList.size() - 1].upgradeDescription = "For having no shoes you don't \nrun too slow, but you're gonna \nneed to pick up the pace a little \nbit to outspeed some of those \nquicker ghouls. Wanna try some \nrocket shoes? No? Okay... I'll just \nget you some caffiene.";
	upgradeList.push_back(Upgrade("Jump Speed", 5, 0, { 0, 50, 250, 1000, 5500 }, { -2.5, -2.7, -3, -3.5, -4.2 }, &player->jumpVelocity));
	upgradeList[upgradeList.size() - 1].upgradeDescription = "Heard a lot about how high you \nlot jump, but honestly, it's \na little underwhelmin'. Not \nlike clearing ten feet is bad, \nbut... cmon, you've seen what \nit's like out there. Want some \nprosthetic leg boosters? NO?! \nFine, more caffeine. Solves \neverything.";
	upgradeList.push_back(Upgrade("Featherfall", 5, 0, { 0, 100, 400, 1000, 2500 }, { 700, 500, 350, 250, 175 }, &player->maxDownwardVelocity));
	upgradeList[upgradeList.size() - 1].upgradeDescription = "Good news about those big \nears of yours that have definitely \nheard far more than you'd have \nliked; they actually have a \npractical use as an impromptu \nparachute of sorts! Do hope \nyou like the sound of rushing \nwind, though.\n\nYou can hold the [S] key to \ndrop at normal speed, by the \nway.";
	upgradeList.push_back(Upgrade("Bullet Damage", 6, 0, { 0, 150, 750, 4000, 10000, 30000 }, { 7, 15, 30, 60, 120, 260 }, &bulletManager->baseBulletDamage));
	upgradeList[upgradeList.size() - 1].upgradeDescription = "That gun of yours is pretty \ndecent, but your bullets are \nmade out of dinky plastic. \nGood news is there's depleted \nuranium in the back you can \nuse instead. Trust me - I'm \n*literally* dying to get rid \nof it. Not for free, though, \nrule 1 of business...";
	upgradeList.push_back(Upgrade("Bullet Velocity", 5, 0, { 0, 50, 250, 1000, 4000 }, { 800, 1000, 1200, 1400, 1600 }, &bulletManager->baseBulletSpeed));
	upgradeList[upgradeList.size() - 1].upgradeDescription = "I actually majored in physics \ngrowin' up, if you can believe \nthat. Now look at me - I'm a \nshopkeeper in goddamn hell on \nEarth. What a waste of a degree... \nAt least I can teach you a \nthing or two about aerodynamics, \nand make your bullets fly \nfaster in the process.";
	upgradeList.push_back(Upgrade("Bullet Pierce", 3, 0, { 0, 200, 100, }, { 1, 2, 5 }, &bulletManager->bulletPierce));
	upgradeList[upgradeList.size() - 1].upgradeDescription = "Bullets are cool and all, but don't \nyou wish they were sharper? \nYou've seen those experiment \nvideos of shooting a big \nstack of paper and it never \ngoes as far as you think it \nshould. Well now it does! \nIntroducing Sharpullet[tm]. Shoot \nstraight through the earth! Or... \nmaybe just handle big clumps of \nenemies better.";
	upgradeList.push_back(Upgrade("Autofire Rate", 5, 0, { 0, 250, 1000, 5000, 25000 }, { 0.5, 0.12, 0.08, 0.06, 0.04 }, &bulletManager->autofireTime));
	upgradeList[upgradeList.size() - 1].upgradeDescription = "Repeatedly pulling the trigger's \nexhausting, eh? I know you wanna \ntake all the thinking outta \nfiring that thing, and I've \ngot just what you need - \nmilitary grade auto barrels. \nHold [LEFT MOUSE] and you're \nplayin with some serious \nfirepower. Just promise me \nyou've got a good handle on \nthe recoil on that thing...";
	upgradeList.push_back(Upgrade("Coin Magnesis", 5, 0, { 0, 500, 2500, 7500, 25000 }, { 0, 50, 100, 200, 400 }, &player->coinMagnetRange));
	upgradeList[upgradeList.size() - 1].upgradeDescription = "Going out of your way to get \ncoins is such a chore, huh? Good \nthing those IDIOTS are made of \nmetal, and such are susceptible \nto what I'd consider mankind's \ngreatest invention - the magnet! \n\nWhaddya MEAN we didn't 'invent' \nmagnets?";
	upgradeList.push_back(Upgrade("A Whole Nuke", 2, 0, { 0, 120000 }, { 0, 1 }, &player->nukesOwned));
	upgradeList[upgradeList.size() - 1].upgradeDescription = "Let's be clear - this world is \nabsolute hell. Lucky for you and \nI, I managed to get a nice \ndeal with whatever is left \nof the UN. It boils down to \nthis - if we get them $120,000, \nthey'll blow the city to \nsmithereens. No more ghosts, fire \ntornadoes, and whatever else. \n\nI think they'll escort us \nas well. The guy on the \nphone didn't seem very excited \nabout the prospect of sending \na helicopter in here, though. \nI don't blame them.";

	for (int i = 0; i < upgradeList.size(); i++) {
		upgradeNameTexts.push_back(sf::Text(upgradeList[i].upgradeName, font, 25));
		upgradeNameTexts[upgradeNameTexts.size() - 1].setFillColor(sf::Color::Black);
		upgradeInfoTexts.push_back(sf::Text(("Level: " + std::to_string(upgradeList[i].currentUpgradeTier + 1) + ", Next: $" + std::to_string(upgradeList[i].upgradePrices[upgradeList[i].currentUpgradeTier + 1])), font, 15));
		upgradeInfoTexts[upgradeInfoTexts.size() - 1].setFillColor(sf::Color::Black);
		upgradeButtons.push_back(UpgradeButtons(&upgradeList[i], false));
		upgradeButtons[upgradeButtons.size() - 1].setTexture(&buttonTextureDown);
		upgradeButtons[upgradeButtons.size() - 1].setCollisionBox(0, 0, 30, 50);
		upgradeButtons.push_back(UpgradeButtons(&upgradeList[i], true));
		upgradeButtons[upgradeButtons.size() - 1].setTexture(&buttonTextureUp);
		upgradeButtons[upgradeButtons.size() - 1].setCollisionBox(0, 0, 30, 50);
		generalUpgradeHitboxes.push_back(GameObject());
		generalUpgradeHitboxes[generalUpgradeHitboxes.size() - 1].setCollisionBox(0, 0, 385, 50);
	}
}

void GuiManager::reset(Player* player, BulletManager* bulletManager, Difficulty* difficulty)
{
	upgradeList.clear();
	upgradeButtons.clear();
	upgradeNameTexts.clear();
	upgradeInfoTexts.clear();
	generalUpgradeHitboxes.clear();
	initialiseUpgradeList(player, bulletManager, difficulty);
	readyToFight = false;
}

void GuiManager::setAudioManager(AudioManager* audioManager)
{
	audioMan = audioManager;
}
