// internal
#include "ai_system.hpp"

void AISystem::step(float elapsed_ms)
{
    aggrosVisionCheck();

	(void)elapsed_ms; // placeholder to silence unused warning until implemented
}

void aggrosVisionCheck() {
	if (registry.players.entities.size() > 0) {
		Entity player = registry.players.entities[0];
		InSpace& playerIs = registry.inspaces.get(player);

		// List terrains once
		std::vector<InSpace> terrains;
		for (Entity e : registry.terrains.entities) {
			terrains.push_back(registry.inspaces.get(e));
		}

		// Optional - check performance with and without this
		std::sort(terrains.begin(), terrains.end(), [](const InSpace& a, const InSpace& b) {
			return a.position.y > b.position.y;
			});

		for (Entity e : registry.aggros.entities) {
			InSpace& enemyIs = registry.inspaces.get(e);

			if (playerIs.position.y - (std::abs(playerIs.scale.y) / 2.0f) < (enemyIs.position.y + (std::abs(enemyIs.scale.y) / 2.0f)) ||
				playerIs.position.y + (std::abs(playerIs.scale.y) / 2.0f) > (enemyIs.position.y - (std::abs(enemyIs.scale.y) / 2.0f))) {
				if (!wallBlock(playerIs, enemyIs, terrains)) {
					registry.aggros.get(e).seePlayer = true;
				}
			}
			else {
				registry.aggros.get(e).seePlayer = false;
			}
		}
	}
}

bool wallBlock(InSpace player, InSpace enemy, std::vector<InSpace>& terrains) {
    for (const InSpace& wall : terrains) {
        glm::vec2 wPos = wall.position;
        glm::vec2 wScale = wall.scale;

        float wallTop = wPos.y - (std::abs(wScale.y) / 2.0f);
        float wallBottom = wPos.y + (std::abs(wScale.y) / 2.0f);

        if (!(wallTop <= (enemy.position.y - (std::abs(enemy.scale.y) / 2.0f)) && 
            wallBottom >= (enemy.position.y + (std::abs(enemy.scale.y) / 2.0f)))) {
            continue;
        }

        float minX = std::min(player.position.x, enemy.position.x);
        float maxX = std::max(player.position.x, enemy.position.x);

        float wallMinX = wPos.x - wScale.x / 2.0f;
        float wallMaxX = wPos.x + wScale.x / 2.0f;

		return wallMaxX >= minX && wallMinX <= maxX;
    }

    return false;
}