#include "Level.h"

Level::Level(sf::RenderWindow* hwnd, Input* in, GameState* gs, AudioManager* aud)
{
	window = hwnd;
	input = in;
	gameState = gs;
	audio = aud;

	// initialise game objects

	player.setInput(input);
	player.setWindow(window);
	enemyManager.setDifficulty(&difficulty);
	guiManager.setInput(input);
	guiManager.initialiseUpgradeList(&player, &bulletManager, &difficulty);

	audio->playMusicbyName("ambientWind");
	audio->getMusic()->setVolume(5);

	player.setAudioManager(audio);
	guiManager.setAudioManager(audio);
	bulletManager.setAudioManager(audio);
	coinManager.setAudioManager(audio);
	enemyManager.setAudioManager(audio);

	view = window->getView();
}

Level::~Level()
{

}

// handle user input
void Level::handleInput(float dt)
{
	//pause when esc pressed
	if (input->isKeyDown(sf::Keyboard::Escape)) {
		audio->getMusic()->pause();
		audio->playSoundbyName("menuOpen");
		input->setKeyUp(sf::Keyboard::Escape);
		gameState->setCurrentState(State::PAUSE);
		return;
	}

	//handle input for everything
	player.handleInput(dt);
	guiManager.handleInput(dt, window, &player, &levelDecor);
	bulletManager.handleInput(window, &player, input);
}

// Update game objects
void Level::update(float dt)
{
	//end game if the player has got the nuke upgrade
	if (player.nukesOwned >= 1) {
		audio->playSoundbyName("nuke");
		gameState->setCurrentState(State::WIN);
	}

	playMusic();
	player.update(dt, window);
	player.collisionCheck(tileMap, dt);
	bulletManager.update(dt, window);
	enemyManager.update(dt, window, &player, &coinManager, &guiManager, input);
	enemyManager.collisionCheck(&bulletManager, &player, &coinManager, dt);
	bulletManager.collisionCheck(tileMap);
	coinManager.update(dt, window, &player, &guiManager);
	coinManager.collisionCheck(tileMap, &player, dt);
	guiManager.update(dt, window, &view, &player);
	backGround.moveCityBackground(&player);
	
	//center view on player
	view = window->getView();
	view.setCenter(player.getPosition().x + player.getSize().x / 2, player.getPosition().y + player.getSize().y / 2);
	window->setView(view);
}

//reads enum and info from other variables to know what music to play
void Level::playMusic()
{
	if (guiManager.shopOpen) {
		if (audio->getCurrentMusic() != MusicPlaying::SHOP) {
			audio->playMusicbyName("shop");
			audio->getMusic()->setVolume(20);
			audio->setCurrentMusic(MusicPlaying::SHOP);
		}
	}
	else if (!guiManager.readyToFight) {
		if (audio->getCurrentMusic() != MusicPlaying::WIND) {
			audio->playMusicbyName("ambientWind");
			audio->getMusic()->setVolume(5);
			audio->setCurrentMusic(MusicPlaying::WIND);
		}
	}
	else {
		if (audio->getCurrentMusic() != MusicPlaying::MAIN) {
			audio->playMusicbyName("mainLevelMusic");
			audio->getMusic()->setVolume(15);
			audio->setCurrentMusic(MusicPlaying::MAIN);
		}
	}
}

// Render level
void Level::render()
{
	beginDraw();
	backGround.render(window);
	levelDecor.render(window);
	tileMap.render(window);
	bulletManager.render(window);
	enemyManager.render(window);
	coinManager.render(window);
	window->draw(player);
	guiManager.render(window);
	if (gameState->getCurrentState() == State::LEVEL) {
		endDraw();
	}
}

void Level::resetLevel()
{
	guiManager.reset(&player, &bulletManager, &difficulty);
	player.reset();
	enemyManager.reset();
	bulletManager.reset();
}
