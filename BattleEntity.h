#pragma once

#include "HitboxComp.h"
#include "MoveComp.h"
#include "AnimComp.h"
#include "TweenComp.h"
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
	std::unique_ptr<AnimComp> animComp;
	std::unique_ptr<twn::TweenComp> twnComp;

	BattleEntity(const long& id, sf::Vector2f position, std::shared_ptr<ModifierComponent> modifier, const sf::Texture& battleTextureAtlas, sf::Vector2f spriteExtent);
	~BattleEntity();

	[[nodiscard]] const std::shared_ptr<ModifierComponent> getModifierComp() const { return this->entityModifier; }
	[[nodiscard]] const sf::Vector2f getPosition() const { return this->entity.getPosition(); }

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

	void transformTwn(std::string prop, float a, float b, float c, float d)
	{
		//std::cout << "changing\n";
		if (prop == "Reposition")
		{
			this->entity.setPosition({a, b});
		}
		else if (prop == "Resize")
		{
			this->entity.setScale({ a, b });
		}
		else if (prop == "Recolor")
		{
			this->entity.setColor({ (uint8_t)a, (uint8_t)b, (uint8_t)c, (uint8_t)d });
		}
	}

	virtual void update(const float& dt);
	virtual void render(sf::RenderTarget& target);
};


struct Ability
{
	uint32_t id = 0;
	std::string name = "PLACEHOLDER";
	std::string desc = "LOREM IPSUM DOLO SIT AMER";
};


class BattlePlayer : public BattleEntity
{
private:
public:
	//std::vector<Ability> abilities;

	BattlePlayer(sf::Vector2f position, std::shared_ptr<ModifierComponent> modifier, const sf::Texture& battleTextureAtlas, sf::Vector2f spriteExtent, std::shared_ptr<Player> player);
	~BattlePlayer();

	void addAbilityList(const std::vector<Ability>& abilities)
	{
		//this->abilities = abilities;
	}

	void update(const float& dt);

	void render(sf::RenderTarget& target);
};

