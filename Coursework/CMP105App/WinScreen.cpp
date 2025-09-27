#include "WinScreen.h"

WinScreen::WinScreen(sf::RenderWindow* hwnd, Input* in, GameState* gs, AudioManager* aud)
{
	window = hwnd;
	input = in;
	gameState = gs;
	audio = aud;

	winScreenTexture.loadFromFile("gfx/winScreen.png");
	menuButtonTexture.loadFromFile("gfx/quitToTitleButton.png");
	exitButtonTexture.loadFromFile("gfx/quitButton.png");

	menuButton.setSize(sf::Vector2f(200, 100));
	menuButton.setTexture(&menuButtonTexture);
	menuButton.setCollisionBox(0, 0, 200, 100);
	menuButton.setPosition(sf::Vector2f(100, 600));

	exitButton.setSize(sf::Vector2f(200, 100));
	exitButton.setTexture(&exitButtonTexture);
	exitButton.setCollisionBox(0, 0, 200, 100);
	exitButton.setPosition(sf::Vector2f(900, 600));

	winScreenBackground.setSize(sf::Vector2f(1200, 1200));
	winScreenBackground.setTexture(&winScreenTexture);
	winScreenBackground.setPosition(sf::Vector2f(0, 0));

	lightEffect.setSize(sf::Vector2f(1200, 1200));
	lightEffect.setPosition(sf::Vector2f(0, 0));
}

WinScreen::~WinScreen()
{
}

void WinScreen::handleInput(float dt)
{
	//get mouse position in world
	sf::Vector2i mousePos = sf::Mouse::getPosition(*window);
	sf::Vector2f worldMousePos = window->mapPixelToCoords(mousePos, window->getView());

	if (Collision::checkBoxAndPoint(&menuButton, sf::Vector2i(worldMousePos))) {
		menuButton.setFillColor(sf::Color(255, 40, 40, 255)); //light up on mouse over
		if (input->isLeftMousePressed()) { //change state on click
			input->setLeftMouse(Input::MouseState::UP);
			audio->playSoundbyName("menuClose");
			gameState->setCurrentState(State::MENU);
			return;
		}
	}
	else {
		menuButton.setFillColor(sf::Color(255, 255, 255, 255)); //return to normal when not mouse over
	}
	if (Collision::checkBoxAndPoint(&exitButton, sf::Vector2i(worldMousePos))) {
		exitButton.setFillColor(sf::Color(255, 40, 40, 255)); //light up on mouse over
		if (input->isLeftMousePressed()) { //close window on click
			input->setLeftMouse(Input::MouseState::UP);
			audio->playSoundbyName("menuClose");
			window->close();
			return;
		}
	}
	else {
		exitButton.setFillColor(sf::Color(255, 255, 255, 255)); //return to normal when not mouse over
	}
}

void WinScreen::update(float dt)
{
	if (winScreenTimeElapsed < 2.55) { //reduces the effect of the light
		winScreenTimeElapsed += dt;
		int lightEffectOpacity = (255 - (winScreenTimeElapsed * 100));
		lightEffect.setFillColor(sf::Color(255, 255, 255, lightEffectOpacity));
	}
	if (audio->getCurrentMusic() != MusicPlaying::MENU) {
		audio->playMusicbyName("title");
		audio->getMusic()->setVolume(20);
		audio->setCurrentMusic(MusicPlaying::MENU);
	}
	winScreenView = window->getView();
	winScreenView.setCenter(sf::Vector2f(600, 400));
	window->setView(winScreenView);
}

void WinScreen::render()
{
	beginDraw();
	window->draw(winScreenBackground);
	window->draw(lightEffect);
	window->draw(menuButton);
	window->draw(exitButton);
	endDraw();
}
