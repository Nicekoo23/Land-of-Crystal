#pragma once

#include "GUIManager.h"
#include "GuiLib.h"
#include "Queue.h"

class BattleUI
{
	friend class BattleState;
private:
	class OptionList
	{
	public:
		std::unordered_map<std::string, gui::TextFrame> options;
		bool disabled = false;

		void update(const float& dt, const sf::Vector2f& mousePos)
		{
			if (!disabled)
				for (auto itr : options)
					itr.second.update(mousePos);
		}
		void render(gui::GuiRenderer& target)
		{
			if (!disabled)
				for (auto itr : options)
					itr.second.render(target);
		}
	};
	sf::Font font;

	std::map<std::string, sf::Texture> textures;
	std::array<std::vector<Ability>, 2> player_abilities;

	ActionQueue turn_independent_queue;
	ActionQueue turn_dependent_queue;

	gui::GuiManager gui_manager;
	gui2::GuiLib guiLib;

	sf::Vector2f mousePos;

	void updateTurnDependentQueue(std::function<std::shared_ptr<BattleEntity>(std::string name)> getBattleEntity);

	void initResources();
	void initGui();

	void onEnemyTurnStart();
	void onPlayerTurnStart();
	void onTurn();

public:
	BattleUI();
	~BattleUI();

	void init(const std::array<std::vector<Ability>, 2> player_abilities);

	void addAttackOption(std::string name);
	void addItemOption(std::string name);
	void addMagicOption(std::string name);

	void update(const sf::Vector2f& mousePos, const float& dt, std::function<std::shared_ptr<BattleEntity>(std::string name)> getBattleEntity);
	void render(sf::RenderTarget& target);
};