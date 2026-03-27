#pragma once

enum InputAction {
	INPUT_PRESSED = 0,
	INPUT_HELD,
	INPUT_RELEASED,
	INPUT_UNUSED,
};

class InputManager {
	friend class GameCore;
private:
	static InputAction mouseButtons[6];
	static InputAction keyboardKeys[1024];

	static std::optional<sf::Event> sfEvent;
public:

	static void init();

	/// <summary>
/// Returns the type of action performed on the key
/// 	<para>INPUT_PRESSED - Key is pressed, this lasts one frame of runtime</para>
/// 	INPUT_HELD - Key is held down, this lasts as long as key has been held down
/// 	<para>INPUT_RELEASED - Key has been released, this lasts one frame of runtime</para>
/// 	INPUT_UNUSED - Key has not been used
/// </summary>
/// <param name="key"> - the sf::Keyboard::Key value of the desired key</param> 
	static const InputAction returnKeyAction(sf::Keyboard::Key key)
	{
#ifdef DEBUG
		std::cout << keyboardKeys[(uint16_t)key] << " Key\n";
		std::cout << keyboardKeysHeld[(uint16_t)key] << " Key Held\n";
#endif
		return InputManager::keyboardKeys[static_cast<uint16_t>(key)];
	}

	static const InputAction returnMouseButtonAction(sf::Mouse::Button button)
	{
#ifdef DEBUG
		std::cout << mouseButtons[(uint16_t)button] << " Button\n";
		std::cout << mouseButtonsHeld[(uint16_t)button] << " Button Held\n";
#endif

		return InputManager::mouseButtons[static_cast<uint16_t>(button)];
	}

	// Resets the input manager to its initial state, resetting all key actions
	static void reset();

	static void update();
	static void updateInputs();

    //static virtual const unsigned long double& doSomething() = 0;
};

