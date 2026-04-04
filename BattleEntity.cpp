#include "stdafx.h"
#include "BattleEntity.h"

void BattleEntity::createHitboxComponent(const float offset_x, const float offset_y, const float width, const float height)
{
	
}

void BattleEntity::createAnimationComponent(const sf::Texture& texture_sheet)
{
	// REMOVE THE CONST_CAST EVENTUALLY
	//animComp = AnimComp(this->entity, const_cast<sf::Texture&>(texture_sheet));

	//animComp->addAnimation("THE_ONE_ATTACK", 12.f, 0, 1, 10, 1, 48, 160);
}

void BattleEntity::useTweenValues()
{
	if (!this->twnComp.isPlaying())
		return;

	auto vals = this->twnComp.getCurrentValues();
	size_t valSize = vals.size();

	if (vals.size() >= 2)
	{
		// Position
		// 0 = x, 1 = y
		if (vals.at(0) != (float)INT_MAX && vals.at(1) != (float)INT_MAX)
		{
			this->entity.setPosition({ vals.at(0), vals.at(1) });
		}
	}
	if (vals.size() >= 4)
	{
		// Size
		// 2 = x, 3 = y
		if (vals.at(2) != (float)INT_MAX && vals.at(3) != (float)INT_MAX)
		{
			this->entity.setScale({ vals.at(2), vals.at(3) });
		}
	}
	if (vals.size() >= 8)
	{
		// Color
		// 4 = r, 5 = g, 6 = b, 7 = a
		if (vals.at(4) != (float)INT_MAX && vals.at(5) != (float)INT_MAX && vals.at(6) != (float)INT_MAX && vals.at(7) != (float)INT_MAX)
		{
			this->entity.setColor({ (uint8_t)vals.at(4), (uint8_t)vals.at(5), (uint8_t)vals.at(6), (uint8_t)vals.at(7) });
		}
	}
}

BattleEntity::BattleEntity(const long& id, sf::Vector2f position, ModifierComponent modifier, const sf::Texture& battleTextureAtlas, sf::Vector2f spriteExtent) 
	: entity(battleTextureAtlas), id(id), animComp(this->entity, const_cast<sf::Texture&>(battleTextureAtlas))
{
	entity.setTextureRect({ {0, 0} , {(int)spriteExtent.x, (int)spriteExtent.y} });
	entity.setPosition(position);

	//createHitboxComponent(0.f, 0.f, spriteExtent.x, spriteExtent.y);
	//createAnimationComponent(battleTextureAtlas);

	twnComp = twn::TweenComp();

	this->entityModifier = modifier;
}

BattleEntity::~BattleEntity()
{

}

void BattleEntity::update(const float& dt)
{
	this->animComp.playQueue(dt);
	this->twnComp.playQueue(0.f);

	this->useTweenValues();
	this->entity.setTextureRect(this->animComp.curRect);
}

void BattleEntity::render(sf::RenderTarget& target)
{
	target.draw(this->entity);
}



BattlePlayer::BattlePlayer(sf::Vector2f position, ModifierComponent modifier, const sf::Texture& battleTextureAtlas, sf::Vector2f spriteExtent, std::shared_ptr<Player> player)
	: BattleEntity(player->getId(), position, modifier, battleTextureAtlas, {160.f, 160.f})
{

}

BattlePlayer::~BattlePlayer()
{

}

void BattlePlayer::update(const float& dt)
{
	BattleEntity::update(dt);
	//std::cout << "PLAYING\n";
	
	//std::cout << this->animComp.curRect.position.x << "\n";
}

void BattlePlayer::render(sf::RenderTarget& target)
{
	target.draw(this->entity);
}
