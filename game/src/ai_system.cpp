// internal
#include "ai_system.hpp"
#include <iostream>
#include <fstream>
#include <string>

bool AISystem::blockLeft(Entity e) {
	if (registry.motions.has(e)) {
		return registry.motions.get(e).blockLeft;
	}
	else {
		return false;
	}
}

bool AISystem::blockRight(Entity e) {
	if (registry.motions.has(e)) {
		return registry.motions.get(e).blockLeft;
	}
	else {
		return false;
	}
}

bool AISystem::atLedge(Entity e) {
	return false;
}

bool AISystem::seePlayerRight(Entity e) {
	if (registry.aggros.has(e)) {
		return registry.aggros.get(e).seeRight;
	}
	else {
		return false;
	}
}

bool AISystem::seePlayerLeft(Entity e) {
	if (registry.aggros.has(e)) {
		return registry.aggros.get(e).seeRight;
	}
	else {
		return false;
	}
}

void AISystem::turnLeft(Entity e) {
	if (registry.motions.has(e)) {
		registry.motions.get(e).velocity.x = -abs(registry.motions.get(e).velocity.x);
	}
}

void AISystem::turnRight(Entity e) {
	{
		if (registry.motions.has(e)) {
			registry.motions.get(e).velocity.x = abs(registry.motions.get(e).velocity.x);
		}
	}
}

void AISystem::changeXDir(Entity e) {
	if (registry.motions.has(e)) {
		registry.motions.get(e).velocity.x *= -1;
	}
}

void AISystem::setSpeed(Entity e) {

}

bool wallBlock(InSpace player, InSpace enemy, std::vector<InSpace>& terrains) {
	for (const InSpace& wall : terrains) {
		glm::vec2 wPos = wall.position;
		float wScale = (std::abs(wall.scale.y) / 2.0f);

		float wallTop = wPos.y - wScale;
		float wallBottom = wPos.y + wScale;

		if (!(wallTop - 3 <= (enemy.position.y - (std::abs(enemy.scale.y) / 2.0f)) &&
			wallBottom + 3 >= (enemy.position.y + (std::abs(enemy.scale.y) / 2.0f)))) {
			continue;
		}

		float left = std::min(player.position.x, enemy.position.x);
		float right = std::max(player.position.x, enemy.position.x);

		if (wPos.x <= right && wPos.x >= left) {
			return true;
		}
	}

	return false;
}

void aggrosVisionCheck() {
	if (registry.players.entities.size() > 0) {
		Entity player = registry.players.entities[0];
		InSpace& playerIs = registry.inspaces.get(player);

		// List terrains once
		std::vector<InSpace> terrains;
		for (Entity e : registry.terrains.entities) {
			if (!registry.crabs.has(e)) {
				terrains.push_back(registry.inspaces.get(e));
			}
		}

		// Optional - check performance with and without this
		std::sort(terrains.begin(), terrains.end(), [](const InSpace& a, const InSpace& b) {
			return a.position.y > b.position.y;
			});

		for (Entity e : registry.aggros.entities) {
			InSpace& enemyIs = registry.inspaces.get(e);

			if (playerIs.position.y < (enemyIs.position.y + (std::abs(enemyIs.scale.y) / 2.0f)) &&
				playerIs.position.y > (enemyIs.position.y - (std::abs(enemyIs.scale.y) / 2.0f))) {

				if (!wallBlock(playerIs, enemyIs, terrains)) {
					if (playerIs.position.x > enemyIs.position.x) {
						registry.aggros.get(e).seeRight = true;
						//std::cout << "Player right" << std::endl;
					}
					else {
						registry.aggros.get(e).seeLeft = true;
						//std::cout << "Player left" << std::endl;
					}
					
				}
			}
			else {
				registry.aggros.get(e).seeRight = false;
				registry.aggros.get(e).seeLeft = false;
			}
		}
	}
}

void behaviourEnemies(float elapsed_ms)
{
	auto& crabs_registry = registry.crabs;

	// Crab behaviours
	for (uint i = 0; i < crabs_registry.size(); i++)
	{
		Entity entity = registry.crabs.entities[i];
		Motion& motion = registry.motions.get(entity);
		InSpace& inspace = registry.inspaces.get(entity);

		if (motion.blockDown) {
			motion.velocity.y = 0;
		}

		// If enemy hits a wall or reaches end of platform
		if (motion.blockLeft || motion.blockRight || !motion.blockDown) {
			motion.velocity.x *= -1;
		}

		// Aggro crab behaviour
		if (registry.aggros.has(entity)) {
			// Turn to face the player if the player is seen
			if ((registry.aggros.get(entity).seeLeft && motion.velocity.x > 0)
				|| (registry.aggros.get(entity).seeRight && motion.velocity.x < 0)) {
				motion.velocity.x *= -1;
			}
		}

		// Walk out of wall if clipped into it
		if (motion.blockLeft) {
			inspace.position.x += 1;
		}
		if (motion.blockRight) {
			inspace.position.x -= 1;
		}
	}
}

//std::unique_ptr<AISystem::DecisionTree> AISystem::makeCrabDecisionTree() {
//	auto root = std::make_unique<AISystem::DecisionTree>();
//	root->condition = conditionMap;
//
//	// True branch (if blockLeft == true)
//	//root->trueBranch = std::make_unique<DecisionTree>();
//	//root->trueBranch->action = turnLeft;
//
//	//return root;
//}

void AISystem::step(float elapsed_ms)
{
	aggrosVisionCheck();
	behaviourEnemies(elapsed_ms);

	(void)elapsed_ms; // placeholder to silence unused warning until implemented
}

void AISystem::init() {
	conditionMap = {
		{ CONDITION::BlockLeft,      [this](Entity e) { return blockLeft(e); } },
		{ CONDITION::BlockRight,     [this](Entity e) { return blockRight(e); } },
		{ CONDITION::AtLedge,        [this](Entity e) { return atLedge(e); } },
		{ CONDITION::SeePlayerRight, [this](Entity e) { return seePlayerRight(e); } },
		{ CONDITION::SeePlayerLeft,  [this](Entity e) { return seePlayerLeft(e); } }
	};

	actionMap = {
		{ ACTION::TurnLeft,   [this](Entity e) { turnLeft(e); } },
		{ ACTION::TurnRight,  [this](Entity e) { turnRight(e); } },
		{ ACTION::ChangeXDir, [this](Entity e) { changeXDir(e); } },
		{ ACTION::SetSpeed,   [this](Entity e) { setSpeed(e); } }
	};


}