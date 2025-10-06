#pragma once

#include "HitboxComp.h"
#include "MoveComp.h"
#include "AnimComp.h"
#include "EntityManager.h"

class BattleEntity
{
protected:
	const long id;

	std::shared_ptr<ModifierComponent> entityModifier;
	sf::Sprite entity;

	std::shared_ptr<HitboxComp> hitboxComp;
	//std::shared_ptr<MoveComp> moveComp;

	void createHitboxComponent(
		const float offset_x, const float offset_y,
		const float width, const float height
	);
	void createAnimationComponent(const sf::Texture& texture_sheet);

public:
	std::shared_ptr<AnimComp> animComp;

	BattleEntity(const long& id, sf::Vector2f position, std::shared_ptr<ModifierComponent> modifier, const sf::Texture& battleTextureAtlas, sf::Vector2f spriteExtent);
	~BattleEntity();

	[[nodiscard]] const std::shared_ptr<ModifierComponent> getModifierComp() const { return this->entityModifier; }

	virtual void setPhenotypeValue(ptm_k key, mod_val value) { this->entityModifier->phenotypes[key] = value; }
	virtual void takeDamage(mod_val damage)
	{
		if (damage >= this->entityModifier->phenotypes[MAX_HEALTH] || damage >= this->entityModifier->phenotypes[HEALTH]) {
			setPhenotypeValue(HEALTH, 0.f);
		}
		else
		{
			setPhenotypeValue(HEALTH, this->entityModifier->phenotypes[HEALTH] - damage);
			//std::cout << "DAMAGE : " << damage << "\n";
		}
	};

	virtual void update(const float& dt);
	virtual void render(sf::RenderTarget& target);
};




class BattlePlayer : public BattleEntity
{
private:
public:
	BattlePlayer(sf::Vector2f position, std::shared_ptr<ModifierComponent> modifier, const sf::Texture& battleTextureAtlas, sf::Vector2f spriteExtent, std::shared_ptr<Player> player);
	~BattlePlayer();

	void update(const float& dt);

	void render(sf::RenderTarget& target);
};

