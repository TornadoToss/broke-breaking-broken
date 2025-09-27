#include "MainMenu.h"

MainMenu::MainMenu(sf::RenderWindow* hwnd, Input* in, GameState* gs, AudioManager* aud)
{
	window = hwnd;
	input = in;
	gameState = gs;
	audio = aud;

	mainMenuTexture.loadFromFile("gfx/titleBackground.png");
	playButtonTexture.loadFromFile("gfx/startButton.png");
	exitButtonTexture.loadFromFile("gfx/quitButton.png");

	playButton.setSize(sf::Vector2f(200, 100));
	playButton.setTexture(&playButtonTexture);
	playButton.setCollisionBox(0, 0, 200, 100);
	playButton.setPosition(sf::Vector2f(100, 600));

	exitButton.setSize(sf::Vector2f(200, 100));
	exitButton.setTexture(&exitButtonTexture);
	exitButton.setCollisionBox(0, 0, 200, 100);
	exitButton.setPosition(sf::Vector2f(900, 600));

	mainMenuBackground.setSize(sf::Vector2f(1200, 800));
	mainMenuBackground.setTexture(&mainMenuTexture);
	mainMenuBackground.setPosition(sf::Vector2f(0, 0));
}

MainMenu::~MainMenu()
{
}

void MainMenu::handleInput(float dt)
{
	//get mouse position
	sf::Vector2i mousePos = sf::Mouse::getPosition(*window);
	sf::Vector2f worldMousePos = window->mapPixelToCoords(mousePos, window->getView());

	if (Collision::checkBoxAndPoint(&playButton, sf::Vector2i(worldMousePos))) {
		playButton.setFillColor(sf::Color(40, 255, 40, 255)); //light up on mouse over
		if (input->isLeftMousePressed()) { //swap game state on press
			input->setLeftMouse(Input::MouseState::UP);
			audio->playSoundbyName("menuClose");
			gameState->setCurrentState(State::LEVEL);
			return;
		}
	}
	else {
		playButton.setFillColor(sf::Color(255, 255, 255, 255)); //return to normal if not mouse over
	}
	if (Collision::checkBoxAndPoint(&exitButton, sf::Vector2i(worldMousePos))) {
		exitButton.setFillColor(sf::Color(255, 40, 40, 255)); //light up on mouse over
		if (input->isLeftMousePressed()) { //close window on press
			input->setLeftMouse(Input::MouseState::UP);
			audio->playSoundbyName("menuClose");
			window->close();
			return;
		}
	}
	else {
		exitButton.setFillColor(sf::Color(255, 255, 255, 255)); //return to normal if not mouse over
	}
}

void MainMenu::update(float dt)
{
	if (audio->getCurrentMusic() != MusicPlaying::MENU) {
		audio->playMusicbyName("title");
		audio->getMusic()->setVolume(20);
		audio->setCurrentMusic(MusicPlaying::MENU);
	}
	//menuView.setCenter(window->getSize().x / 2, window->getSize().y / 2); //top left is 0,0
	menuView = window->getView();
	menuView.setCenter(sf::Vector2f(600, 400));
	window->setView(menuView);
}

void MainMenu::render()
{
	beginDraw();
	window->draw(mainMenuBackground);
	window->draw(playButton);
	window->draw(exitButton);
	endDraw();
}
