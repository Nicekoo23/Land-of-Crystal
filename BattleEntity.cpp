#include "stdafx.h"
#include "BattleEntity.h"

void BattleEntity::createHitboxComponent(const float offset_x, const float offset_y, const float width, const float height)
{
	hitboxComp = std::shared_ptr<HitboxComp>(new HitboxComp(
		this->entity,
		offset_x, offset_y,
		width, height
	));
}

void BattleEntity::createAnimationComponent(const sf::Texture& texture_sheet)
{
	// REMOVE THE CONST_CAST EVENTUALLY
	animComp = std::unique_ptr<AnimComp>(new AnimComp(this->entity, const_cast<sf::Texture&>(texture_sheet)));

	//animComp->addAnimation("THE_ONE_ATTACK", 12.f, 0, 1, 10, 1, 48, 160);
}

BattleEntity::BattleEntity(const long& id, sf::Vector2f position, std::shared_ptr<ModifierComponent> modifier, const sf::Texture& battleTextureAtlas, sf::Vector2f spriteExtent) 
	: entity(battleTextureAtlas), id(id)
{
	entity.setTextureRect({ {0, 0} , {(int)spriteExtent.x, (int)spriteExtent.y} });
	entity.setPosition(position);

	createHitboxComponent(0.f, 0.f, spriteExtent.x, spriteExtent.y);
	createAnimationComponent(battleTextureAtlas);

	twnComp = std::unique_ptr<twn::TweenComp>(new twn::TweenComp());

	this->entityModifier = modifier;
}

BattleEntity::~BattleEntity()
{
	this->hitboxComp.reset();
	//this->moveComp.reset();
	this->animComp.reset();
}

void BattleEntity::update(const float& dt)
{
	this->animComp->playQueue(dt);
	this->twnComp->playQueue(0.f);
}

void BattleEntity::render(sf::RenderTarget& target)
{
	target.draw(this->entity);
}



BattlePlayer::BattlePlayer(sf::Vector2f position, std::shared_ptr<ModifierComponent> modifier, const sf::Texture& battleTextureAtlas, sf::Vector2f spriteExtent, std::shared_ptr<Player> player)
	: BattleEntity(player->getId(), position, modifier, battleTextureAtlas, {160.f, 160.f})
{

}

BattlePlayer::~BattlePlayer()
{
	this->hitboxComp.reset();
	//this->moveComp.reset();
	this->animComp.reset();
}

void BattlePlayer::update(const float& dt)
{
	this->animComp->playQueue(dt);
	this->twnComp->playQueue(0.f);
}

void BattlePlayer::render(sf::RenderTarget& target)
{
	target.draw(this->entity);
}
