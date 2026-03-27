#pragma once

#include "AnimComp.h"
#include "TweenComp.h"

class EffectObj
{
protected:
	const long id;
	sf::Sprite entity;

	//void createAnimationComponent(const sf::Texture& texture_sheet);

public:
	std::unique_ptr<AnimComp> animComp;
	std::unique_ptr<twn::TweenComp> twnComp;

	//EffectObj(const long& id, sf::Vector2f position, const sf::Texture& effectObjAtlas, sf::Vector2f spriteExtent);
	//~EffectObj();

	[[nodiscard]] const sf::Vector2f getPosition() const { return this->entity.getPosition(); };

	void transformTwn(std::string prop, float a, float b, float c, float d) {
		//std::cout << "changing\n";
		if (prop == "Reposition")
		{
			this->entity.setPosition({ a, b });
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



class EffectManager
{
private:

public:

};

