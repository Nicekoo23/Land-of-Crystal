#include "stdafx.h"
#include "EntityManager.h"

xorshiftr128plus_state EntityManager::seed = { 342342, 92555 };

void EntityManager::init(sf::Texture& texture) {
	for (int i = 0; i < 10; ++i) {
		for (int j = 0; j < 10; ++j) {
			float xpos = 50.f + 30.f * i;
			float ypos = 50.f + 30.f * j;

			std::shared_ptr<Stickfigure> figure = std::shared_ptr<Stickfigure>(new Stickfigure(texture, xpos, ypos));
			std::shared_ptr<ModifierComponent> modifier = std::shared_ptr<ModifierComponent>(new ModifierComponent());
			figure->setTexture(texture);
			modifier->id = xorshiftr::xorshiftr128plus(&seed);

			int rand = xorshiftr::xorshiftr128plus(&seed) % 100;
			int rand2 = xorshiftr::xorshiftr128plus(&seed) % 100;

			float evil = rand * 2.57f;
			float energy = rand2 * 2.57f;
			float love = rand / 100;

			modifier->phenotypes[ptm_k::HEALTH] = 100;
			modifier->phenotypes[ptm_k::ENERGY] = energy;

			modifier->alignment[align_mod::MORALITY] = evil;
			modifier->alignment[align_mod::FEAR] = love;

			figure->sprite.setColor(sf::Color(evil, energy, 0, 255));

			stickfigures.push_back(figure);
			entityModifiers.push_back(modifier);
		}
	}
}

void EntityManager::initNewPlayer(std::string playerName, float x, float y, sf::Texture& textureAtlas) {
	EntityManager::players[playerName] = std::shared_ptr<Player>(
		new Player(x, y, textureAtlas)
	);
}

void EntityManager::initPlayerComponent(std::string playerName, std::map<std::string, int>& keybinds) {
	EntityManager::playerComp = std::shared_ptr<PlayerComp>(
		new PlayerComp(EntityManager::players[playerName], keybinds)
	);
}

void EntityManager::destroyPlayers() {

}

void EntityManager::cleanup() {
	for (int i = 0; i < stickfigures.size(); ++i) {
		if (stickfigures[i] != nullptr)
			stickfigures[i].reset();
		if (entityModifiers[i] != nullptr)
			entityModifiers[i].reset();
	}
}

void EntityManager::switchPlayer(std::string newPlayerName) {
	EntityManager::playerComp->switchPlayer(EntityManager::players[newPlayerName]);
}

void EntityManager::addEntity(std::shared_ptr<Stickfigure> stickfigure, std::shared_ptr<ModifierComponent> modifier) {
	stickfigures.push_back(stickfigure);
	entityModifiers.push_back(modifier);
}

void EntityManager::removeStickfigure(long id) {
	for (int i = 0; i < stickfigures.size(); ++i) {
		if (stickfigures[i]->getId() == id) {
			stickfigures[i].reset();
			entityModifiers[i].reset();
		}
	}
}

void EntityManager::updateStickfigures(const float& dt) {
#ifdef DEBUG
	int found = 0;
	int notfound = 0;
#endif

	for (int i = 0; i < stickfigures.size(); ++i) {
		auto& stickfigure = stickfigures[i];
		auto& modifiers = entityModifiers[i];
		auto& stats = modifiers->phenotypes;
		auto& align = modifiers->alignment;
		auto& signals = modifiers->behavior_signals;

		if (stats[ptm_k::HEALTH] <= 0.f) { stickfigure->sprite.setColor({ 255,255,255,255 }); signals[beh_sign::DEAD] = true; continue; }

		int val = xorshiftr::xorshiftr128plus(&seed) % 100;
		sf::Vector2f dir = { 4.5f - (float)(val / 10), 4.5f - (float)(val % 10) };

		if (stats[ptm_k::ENERGY] > 170.f && stats[ptm_k::ENERGY] < 255.f) {
			signals[beh_sign::PASSIVE] = false;
			signals[beh_sign::ENEMY] = true;
			signals[beh_sign::WANDERING] = false;
			signals[beh_sign::SEARCHING] = true;

			int entityKey = Chunker::getClosestStickfigureInSurroundingChunks(stickfigure->sprite.getPosition(), stickfigure->id);

#ifdef DEBUG
			if (entityKey == INT_MAX) {
				notfound++;
			}
			else
			{
				found++;
			}
#endif

			if (entityKey != INT_MAX && stickfigures[entityKey] != nullptr)
			{
				signals[beh_sign::SEARCHING] = false;

				auto entity = stickfigures[entityKey];
				auto entity_modifiers = entityModifiers[entityKey];
				auto entity_stats = modifiers->phenotypes;
				auto entity_align = modifiers->alignment;

				if (entity_stats[ptm_k::HEALTH] <= 0) {
					signals[beh_sign::HUNTING] = false;
					signals[beh_sign::FLEEING] = true;

					dir -= (entity->getPosition() - stickfigure->sprite.getPosition()).normalized();
				}
				else {
					signals[beh_sign::HUNTING] = true;
					signals[beh_sign::FLEEING] = false;

					dir += (entity->getPosition() - stickfigure->sprite.getPosition()).normalized();
				}

				auto newPos = (entity->getPosition() - stickfigure->sprite.getPosition()).lengthSquared();

				if (newPos <= 2 * 2) {
					entity_stats[ptm_k::ENERGY] = (entity_stats[ptm_k::ENERGY] + 0.006f) < 255.f ? (entity_stats[ptm_k::ENERGY] + 0.006f) : 255.f;
					entity_stats[ptm_k::HEALTH] -= 1.f;
				}
			}
			else
			{
				signals[beh_sign::SEARCHING] = true;
			}

			stickfigure->move(dir.x * 0.6f, dir.y * 0.6f, dt);
		}
		else {
			signals[beh_sign::PASSIVE] = true;
			signals[beh_sign::ENEMY] = false;
			signals[beh_sign::WANDERING] = true;
			stickfigure->move((4.5f - (val / 10)) * (stats[ptm_k::ENERGY] / 255.f), (4.5f - (val % 10)) * (stats[ptm_k::ENERGY] / 255.f), dt);
		}

		stickfigure->moveComp->update(dt);

		stats[ptm_k::ENERGY] = (stats[ptm_k::ENERGY] - 0.005f) > 0 ? (stats[ptm_k::ENERGY] - 0.005f) : 0.f;

		if (stats[ptm_k::ENERGY] < 5.f) {
			stats[ptm_k::HEALTH] -= .5f;
		}

		if (stats[ptm_k::ENERGY] >= 220) {
			stickfigure->sprite.setColor({ 0,255,255,255 });
		}
		else {
			stickfigure->sprite.setColor(sf::Color(align[align_mod::MORALITY], stats[ptm_k::ENERGY], 0, 255));
		}
	}

#ifdef DEBUG
	std::cout << found << " found stickfigures\n";
	std::cout << notfound << " did not find stickfigures\n";
#endif
}

void EntityManager::updatePlayers(const float& dt)
{
	playerComp->update({ 0.f, 0.f }, dt);

	for (auto itr = EntityManager::players.begin(); itr != EntityManager::players.end(); ++itr) {
		//std::cout << itr->first << "\n";
		itr->second->update(dt);

		//std::cout << itr->second->sprite.getPosition().x << "\n";
	}
}

void EntityManager::update(const float& dt)
{
	EntityManager::updateStickfigures(dt);
	EntityManager::updatePlayers(dt);
}

void EntityManager::render(sf::RenderTarget* target) {
	for (auto& itr : stickfigures) {
		itr->render(*target);
	}

	for (auto& itr : players) {
		itr.second->render(*target);
	}
}