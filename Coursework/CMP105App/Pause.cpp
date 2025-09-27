#include "Pause.h"

Pause::Pause(sf::RenderWindow* hwnd, Input* in, GameState* gs, AudioManager* aud)
{
	window = hwnd;
	input = in;
	gameState = gs;
	audio = aud;

	mainPauseTexture.loadFromFile("gfx/pauseBackground.png");
	resumeTexture.loadFromFile("gfx/resumeButton.png");
	quitTitleTexture.loadFromFile("gfx/quitToTitleButton.png");

	dimEffect.setSize(sf::Vector2f(2500, 2500));
	dimEffect.setPosition(sf::Vector2f(-150, -150));
	dimEffect.setFillColor(sf::Color(0, 0, 0, 125));
	dimEffect.setOrigin(0, 0);

	pauseButtonsBackground.setSize(sf::Vector2f(600, 300));
	pauseButtonsBackground.setTexture(&mainPauseTexture);

	resumeButton.setSize(sf::Vector2f(200, 100));
	resumeButton.setTexture(&resumeTexture);
	resumeButton.setCollisionBox(0, 0, 200, 100);

	returnToMenuButton.setSize(sf::Vector2f(200, 100));
	returnToMenuButton.setTexture(&quitTitleTexture);
	returnToMenuButton.setCollisionBox(0, 0, 200, 100);
}

Pause::~Pause()
{
}

void Pause::handleInput(float dt)
{
	//pause when escape key pressed
	if (input->isKeyDown(sf::Keyboard::Escape)) {
		audio->getMusic()->play();
		audio->playSoundbyName("menuClose");
		input->setKeyUp(sf::Keyboard::Escape);
		gameState->setCurrentState(State::LEVEL);
		return;
	}
	
	//get global mouse position
	sf::Vector2i mousePos = sf::Mouse::getPosition(*window);
	sf::Vector2f worldMousePos = window->mapPixelToCoords(mousePos, window->getView());

	if (Collision::checkBoxAndPoint(&resumeButton, sf::Vector2i(worldMousePos))) {
		resumeButton.setFillColor(sf::Color(255, 40, 40, 255)); //light up on mouse over
		if (input->isLeftMousePressed()) { //swap game state on click
			input->setLeftMouse(Input::MouseState::UP);
			audio->playSoundbyName("menuClose");
			gameState->setCurrentState(State::LEVEL);
			return;
		}
	}
	else {
		resumeButton.setFillColor(sf::Color(255, 255, 255, 255)); //return to normal if not mouse over
	}
	if (Collision::checkBoxAndPoint(&returnToMenuButton, sf::Vector2i(worldMousePos))) {
		returnToMenuButton.setFillColor(sf::Color(255, 40, 40, 255)); //light up on mouse over
		if (input->isLeftMousePressed()) { //swap game state on click
			input->setLeftMouse(Input::MouseState::UP);
			audio->playSoundbyName("menuClose");
			gameState->setCurrentState(State::MENU);
			return;
		}
	}
	else {
		returnToMenuButton.setFillColor(sf::Color(255, 255, 255, 255)); //return to normal if not mouse over
	}
}

void Pause::update(float dt)
{
	pauseView = window->getView();
	pauseButtonsBackground.setPosition(pauseView.getCenter() - sf::Vector2f(pauseButtonsBackground.getSize().x / 2, pauseButtonsBackground.getSize().y / 2) + sf::Vector2f(17, 17));
	resumeButton.setPosition(pauseButtonsBackground.getPosition() + sf::Vector2f(50, 150));
	returnToMenuButton.setPosition(pauseButtonsBackground.getPosition() + sf::Vector2f(350, 150));
	window->setView(pauseView);
}

void Pause::render()
{
	window->draw(dimEffect); //dim effect makes level elements drawn behind it seem greyed out
	window->draw(pauseButtonsBackground);
	window->draw(resumeButton);
	window->draw(returnToMenuButton);
	endDraw();

}
