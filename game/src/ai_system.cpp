// internal
#include "ai_system.hpp"
#include <iostream>
#include <fstream>
#include <string>

void goRight(Motion& m) {
	if (m.velocity.x < 0) {
		m.velocity *= -1;
	}
}

void goLeft(Motion& m) {
	if (m.velocity.x > 0) {
		m.velocity *= -1;
	}
}

void changeDir(Motion& m) {
	m.velocity.x *= -1;
}

void setXSpeed(Motion& m, float spd) {
	m.velocity.x = spd;
}

void setYSpeed(Motion& m, float spd) {
	m.velocity.y = spd;
}

std::vector<AISystem::BehaviorNode> parseBehaviorTree(const std::string filename) {

	printf("Loading AI file %s...\n", filename.c_str());

	FILE* file = fopen(filename.c_str(), "r");
	if (file == NULL) {
		std::cerr << "Impossible to open the file! Are you in the right path ? See Tutorial 1 for details" << std::endl;
		getchar();
	}

	std::vector<AISystem::BehaviorNode> tree;
	std::string line;
	std::string currentCondition;

	while (1) {
		char lineHeader[128];
		// read the first word of the line
		int res = fscanf(file, "%s", lineHeader);
		if (res == EOF)
			break; // EOF = End Of File. Quit the loop.

		if (std::string(lineHeader) == "IF" || std::string(lineHeader) == "ELSE") {
			if (std::string(lineHeader) == "ELSE") {
				if (std::string(lineHeader) != "IF") continue;
			}

			// Process 
		}
		else if (std::string(lineHeader) == "THEN") {

			// Process
		}
	}

	return tree;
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

void AISystem::step(float elapsed_ms)
{
	aggrosVisionCheck();
	behaviourEnemies(elapsed_ms);

	(void)elapsed_ms; // placeholder to silence unused warning until implemented
}