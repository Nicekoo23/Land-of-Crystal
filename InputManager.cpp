#include "stdafx.h"
#include "InputManager.h"

InputAction InputManager::mouseButtons[6];
InputAction InputManager::keyboardKeys[1024];

std::optional<sf::Event> InputManager::sfEvent;

void InputManager::init() {
	for (int i = 0; i < 101; i++) {
		InputManager::keyboardKeys[i] = INPUT_UNUSED;
	}

	for (int i = 0; i < sf::Mouse::ButtonCount; i++) {
		InputManager::mouseButtons[i] = INPUT_UNUSED;
	}
}

void InputManager::update() {
	
}

void InputManager::updateInputs() {
	for (int i = 0; i < sf::Mouse::ButtonCount; i++) {
		if (sf::Mouse::isButtonPressed(static_cast<sf::Mouse::Button>(i)) == true &&
			InputManager::mouseButtons[i] == INPUT_UNUSED)
		{
#ifdef DEBUG
			std::cout << "button clicked" << "\n";
#endif
			InputManager::mouseButtons[i] = INPUT_PRESSED;
		}
		else if (sf::Mouse::isButtonPressed(static_cast<sf::Mouse::Button>(i)) == true &&
			InputManager::mouseButtons[i] == INPUT_PRESSED)
		{
			InputManager::mouseButtons[i] = INPUT_HELD;
		}
		else if (sf::Mouse::isButtonPressed(static_cast<sf::Mouse::Button>(i)) == false &&
			InputManager::mouseButtons[i] == INPUT_HELD) {
#ifdef DEBUG
			std::cout << "button released" << "\n";
#endif
			InputManager::mouseButtons[i] = INPUT_RELEASED;
		}
		else if (sf::Mouse::isButtonPressed(static_cast<sf::Mouse::Button>(i)) == false && 
			InputManager::mouseButtons[i] == INPUT_RELEASED)
		{
			InputManager::mouseButtons[i] = INPUT_UNUSED;
		}
	}

	for (int i = 0; i < 101; i++) {
		if (sf::Keyboard::isKeyPressed(static_cast<sf::Keyboard::Key>(i)) == true &&
			InputManager::keyboardKeys[i] == INPUT_UNUSED)
		{
			std::cout << "PRESSED" << "\n";
			InputManager::keyboardKeys[i] = INPUT_PRESSED;
		}
		else if (sf::Keyboard::isKeyPressed(static_cast<sf::Keyboard::Key>(i)) == true &&
			InputManager::keyboardKeys[i] == INPUT_PRESSED)
		{
			//std::cout << "HELD" << "\n";
			InputManager::keyboardKeys[i] = INPUT_HELD;
		}
		else if (sf::Keyboard::isKeyPressed(static_cast<sf::Keyboard::Key>(i)) == false &&
			InputManager::keyboardKeys[i] == INPUT_HELD)
		{
			//std::cout << "RELEASED" << "\n";
			InputManager::keyboardKeys[i] = INPUT_RELEASED;
		}
		else if (sf::Keyboard::isKeyPressed(static_cast<sf::Keyboard::Key>(i)) == false &&
			InputManager::keyboardKeys[i] == INPUT_RELEASED)
		{
			InputManager::keyboardKeys[i] = INPUT_UNUSED;
		}
	}
}

void InputManager::reset()
{
	InputManager::init();
}
