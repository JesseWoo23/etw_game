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
    moveMotions(elapsed_ms);
    behaviourEnemies(elapsed_ms);
    checkCollisions(elapsed_ms);

}

void PhysicsSystem::behaviourEnemies(float elapsed_ms)
{
	auto& crabs_registry = registry.crabs;
    
	for(uint i = 0; i< crabs_registry.size(); i++)
	{
        Entity entity = registry.crabs.entities[i];
        Motion &motion = registry.motions.get(entity);
		InSpace& is = registry.inspaces.get(entity);
		if (is.position.x < 500 || is.position.x > 700) { // arbitrar numbers rn
            if (is.position.x < 500) {
				is.position.x = 500;
            } else {
				is.position.x = 700;
            }
            motion.velocity *= -1;
        }
		
	}
}

void PhysicsSystem::moveMotions(float elapsed_ms)
{
	auto& motion_registry = registry.motions;
	for(uint i = 0; i< motion_registry.size(); i++)
	{
		Motion& motion = motion_registry.components[i];
		Entity entity = motion_registry.entities[i];
		InSpace& inspace = registry.inspaces.get(entity);
		// move?

		float step_seconds = elapsed_ms / 1000.f;

		if (!motion.blockDown) {
			motion.velocity.y += GRAVITY * step_seconds;
		}

		vec2 move = motion.velocity * step_seconds;

		if ((motion.blockLeft && move.x < 0) || (motion.blockRight && move.x > 0)) {
			move.x = 0;
			motion.velocity.x = 0;
		}
		if ((motion.blockDown && move.y > 0) || (motion.blockUp && move.y < 0)) {
			move.y = 0;
			if (motion.blockDown) {
				motion.velocity.y = 0;
			}
		}
	
		if (registry.players.has(entity)) {
			Player& p = registry.players.get(entity);
			
			if (!motion.blockDown) { // !!! IN THE AIR
				p.is_jumping = true;
				/* std::cout << "move.x: " << move.x << std::endl; */
				if (p.is_moving_left) { // !!! we only want wall sliding when moving left and downwards

					// if player is moving left and is on a wall
					// wall slide here
					if (motion.blockLeft && motion.velocity.y > 0) { 
						motion.velocity.x = 0;
						motion.velocity.y = 40;
						p.is_wall_sliding = true;
					}

					if (motion.velocity.x > -200) {
						motion.velocity.x -= cos(inspace.angle) * 25;
					}
				}
				if (p.is_moving_right) {
					if (motion.blockRight && motion.velocity.y > 0) {
						motion.velocity.x = 0;
						motion.velocity.y = 40;
						p.is_wall_sliding = true;
					}
					if (motion.velocity.x < 200) {
						motion.velocity.x += cos(inspace.angle) * 25;
					}
				}
			}
			else { // !!! ON GROUND
				// when the player lands from a WALL JUMP, reset moving_left and moving_right
				p.is_jumping = false;

				

				if (p.is_moving_left) {
					if (motion.velocity.x > -200) {
						motion.velocity.x -= cos(inspace.angle) * 25;
					}
				}
				if (p.is_moving_right) {
					if (motion.velocity.x < 200) {
						motion.velocity.x += cos(inspace.angle) * 25;
					}
				}
				
				if (p.is_wall_jumping) {
					p.is_wall_jumping = false;
				}

				if (!p.is_moving_left && !p.is_moving_right) { // player let go of controls of left and right
					float deceleration = cos(inspace.angle) * 8;
					if (motion.velocity.x > 0) {
						motion.velocity.x = std::max(0.0f, motion.velocity.x - deceleration);
					} else if (motion.velocity.x < 0) {
						motion.velocity.x = std::min(0.0f, motion.velocity.x + deceleration);
					}
				}

				
				//std::cout << "Player on land" << std::endl;
			}
		}
		
		inspace.position += move;

		motion.blockLeft = false;
		motion.blockRight = false;
		motion.blockUp = false;
		motion.blockDown = false;

	}
}

void PhysicsSystem::checkCollisions(float elapsed_ms) {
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