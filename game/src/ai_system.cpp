// internal
#include "ai_system.hpp"
#include <iostream>

bool wallBlock(InSpace player, InSpace enemy, std::vector<InSpace>& terrains) {
	int i = 0;
	for (const InSpace& wall : terrains) {
		//std::cout << i << std::endl;
		i++;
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



void AISystem::step(float elapsed_ms)
{
	aggrosVisionCheck();

	(void)elapsed_ms; // placeholder to silence unused warning until implemented
}