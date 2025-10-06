// internal
#include "physics_system.hpp"
#include "world_init.hpp"
#include <iostream>

// Returns the local bounding coordinates scaled by the current size of the entity
vec2 get_bounding_box(const InSpace& inspace)
{
	// abs is to avoid negative scale due to the facing direction.
	return { abs(inspace.scale.x), abs(inspace.scale.y) };
}

// This is a SUPER APPROXIMATE check that puts a circle around the bounding boxes and sees
// if the center point of either object is inside the other's bounding-box-circle. You can
// surely implement a more accurate detection
bool collides(const InSpace& inspace1, const InSpace& inspace2)
{
	vec2 dp = inspace1.position - inspace2.position;
	float dist_squared = dot(dp,dp);
	const vec2 other_bonding_box = get_bounding_box(inspace1) / 2.f;
	const float other_r_squared = dot(other_bonding_box, other_bonding_box);
	const vec2 my_bonding_box = get_bounding_box(inspace2) / 2.f;
	const float my_r_squared = dot(my_bonding_box, my_bonding_box);
	const float r_squared = max(other_r_squared, my_r_squared);
	if (dist_squared < r_squared)
		return true;
	return false;
}

bool terrainCollides(const InSpace& is, const Terrain& t) {
	float entityLeft = is.position.x - (std::abs(is.scale.x)/2);
	float entityRight = is.position.x + (std::abs(is.scale.x)/2);
	float entityBottom = is.position.y + (std::abs(is.scale.y)/2);
	float entityTop = is.position.y - (std::abs(is.scale.y)/2);

	float terrainLeft = t.upLeft.x;
	float terrainRight = t.bottomRight.x;
	float terrainTop = t.upLeft.y;
	float terrainBottom = t.bottomRight.y;


	if (entityLeft <= terrainRight && entityRight >= terrainLeft && (entityTop <= terrainBottom && entityBottom >= terrainTop)) {
		//std::cout << "Terrain hit" << std::endl;
		return true;
	}

	return false;
}

void PhysicsSystem::step(float elapsed_ms)
{
	auto& motion_registry = registry.motions;
	for(uint i = 0; i< motion_registry.size(); i++)
	{
		Motion& motion = motion_registry.components[i];
		Entity entity = motion_registry.entities[i];
		InSpace& inspace = registry.inspaces.get(entity);
		// move?

		float step_seconds = elapsed_ms / 1000.f;

		if (registry.players.has(entity)) { // GRAVITY EFFECT HERE
			Player &player = registry.players.get(entity);
			float GRAVITY = 1000.0f;
			if (inspace.position.y > player.jump_start_y) {
				player.is_jumping = false;
				motion.velocity.y = 0.0f;
			}
			if (player.is_jumping) {
				motion.velocity.y += GRAVITY * step_seconds;
			}
			
			/* if (motion.velocity.y < 0.0f) {
				motion.velocity.y += GRAVITY * step_seconds;
			} */
		}

		if (motion.blockLeft && motion.velocity.x < 0) {
			vec2 move = motion.velocity * step_seconds;
			inspace.position.y += move.y;
		}
		else if (motion.blockRight && motion.velocity.x > 0) {
			vec2 move = motion.velocity * step_seconds;
			inspace.position.y += move.y;
		}
		else {
			inspace.position += motion.velocity * step_seconds;
		}

		motion.blockLeft = false;
		motion.blockRight = false;
		motion.blockUp = false;
		motion.blockDown = false;

	}

	// Check for collisions between all moving entities
	ComponentContainer<InSpace>& inspaces_container = registry.inspaces;
	for(uint i = 0; i<inspaces_container.components.size(); i++)
	{
		InSpace& inspace_i = inspaces_container.components[i];
		Entity entity_i = inspaces_container.entities[i];
		
		// note starting j at i+1 to compare all (i,j) pairs only once (and to not compare with itself)
		for(uint j = i+1; j<inspaces_container.components.size(); j++)
		{
			Entity entity_j = inspaces_container.entities[j];
			InSpace& inspace_j = inspaces_container.components[j];

			if (registry.terrains.has(entity_j) && !registry.terrains.has(entity_i)) {
				Terrain t = registry.terrains.get(entity_j);
				if (terrainCollides(inspace_i, t)) {
					registry.collisions.emplace_with_duplicates(entity_i, entity_j);
					registry.collisions.emplace_with_duplicates(entity_j, entity_i);
				}
			} 
			else if (collides(inspace_i, inspace_j))
			{
				
				// Create a collisions event
				// We are abusing the ECS system a bit in that we potentially insert muliple collisions for the same entity
				registry.collisions.emplace_with_duplicates(entity_i, entity_j);
				registry.collisions.emplace_with_duplicates(entity_j, entity_i);
			}
		}
	}

}