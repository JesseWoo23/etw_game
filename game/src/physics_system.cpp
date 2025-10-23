// internal
#include "physics_system.hpp"
#include "world_init.hpp"
#include <iostream>

bool rectCollides(const InSpace& is1, const InSpace& is2) {
    if (is1.scale.x == 0 || is2.scale.x == 0 || is1.scale.y == 0 || is2.scale.y == 0) {
        return false;
    }
	float entityLeft = is1.position.x - (std::abs(is1.scale.x) / 2);
	float entityRight = is1.position.x + (std::abs(is1.scale.x) / 2);
	float entityBottom = is1.position.y + (std::abs(is1.scale.y) / 2);
	float entityTop = is1.position.y - (std::abs(is1.scale.y) / 2);

	float entityLeft2 = is2.position.x - (std::abs(is2.scale.x) / 2);
	float entityRight2 = is2.position.x + (std::abs(is2.scale.x) / 2);
	float entityBottom2 = is2.position.y + (std::abs(is2.scale.y) / 2);
	float entityTop2 = is2.position.y - (std::abs(is2.scale.y) / 2);


	if (entityLeft < entityRight2 && entityRight > entityLeft2 && (entityTop < entityBottom2 && entityBottom > entityTop2)) {
		//std::cout << "Terrain hit" << std::endl;
		return true;
	}

	return false;
}

bool PhysicsSystem::collideOnTop(const Entity& entity, const Entity& entity_other) {
	InSpace& is1 = registry.inspaces.get(entity);
	InSpace& is2 = registry.inspaces.get(entity_other);

	float entity1Bottom = is1.position.y + (std::abs(is1.scale.y) / 2) - 3;
	float entity2Top = is2.position.y - (std::abs(is2.scale.y) / 2) + 3;

	return entity1Bottom <= entity2Top;
}

void PhysicsSystem::step(float elapsed_ms)
{
    moveMotions(elapsed_ms);
    checkCollisions(elapsed_ms);
}

void PhysicsSystem::moveMotions(float elapsed_ms)
{
	auto& motion_registry = registry.motions;
	for(uint i = 0; i< motion_registry.size(); i++)
	{
		Motion& motion = motion_registry.components[i];
		Entity entity = motion_registry.entities[i];

        if (registry.doors.has(entity)) { // special case for doors
            continue;
        }

		InSpace& inspace = registry.inspaces.get(entity);
		// move?

		float step_seconds = elapsed_ms / 1000.f;

		if (!motion.blockDown && !registry.bats.has(entity)) { 
			motion.velocity.y += GRAVITY * step_seconds;
		}
        if (registry.bats.has(entity)) {
            Bat& bat = registry.bats.get(entity);
    
            // Calculate the total distance along the curve
            vec2 ab = bat.b - bat.a;
            vec2 ac = bat.c - bat.a;
            float curve_length = length(ac) + length(bat.b - bat.c);
            
            // Current speed
            float speed = length(motion.velocity);
            
            // Progress along the curve (0.0 to 1.0)
            bat.cur += (speed * step_seconds) / curve_length;
            
            if (bat.cur >= 1.0f) {
                // Reached point B, reverse direction
                bat.cur = 0.0f;
                // Swap A and B to go back
                vec2 temp = bat.a;
                bat.a = bat.b;
                bat.b = temp;
            }
            
            float t = bat.cur;
            
            // Quadratic Bezier curve: P(t) = (1-t)²A + 2(1-t)tC + t²B
            float one_minus_t = 1.0f - t;
            vec2 target_pos = one_minus_t * one_minus_t * bat.a + 
                            2.0f * one_minus_t * t * bat.c + 
                            t * t * bat.b;
            
            // Calculate velocity direction (tangent to curve)
            vec2 tangent = 2.0f * one_minus_t * (bat.c - bat.a) + 
                        2.0f * t * (bat.b - bat.c);
            
            float tangent_length = sqrt(tangent.x * tangent.x + tangent.y * tangent.y);
            if (tangent_length > 0.001f) {
                motion.velocity = (tangent / tangent_length) * speed;
            }
        }

		vec2 move = motion.velocity * step_seconds;

		/*if ((motion.blockLeft && move.x < 0) || (motion.blockRight && move.x > 0)) {
			move.x = 0;
			motion.velocity.x = 0;
		}
		if ((motion.blockDown && move.y > 0) || (motion.blockUp && move.y < 0)) {
			move.y = 0;
			if (motion.blockDown) {
				motion.velocity.y = 0;
			}
		}*/
	
		// Wall hitting and moving platform for player
		if (registry.players.has(entity)) {
			Player& p = registry.players.get(entity);
      
			if ((motion.blockLeft && move.x < 0) || (motion.blockRight && move.x > 0)) {
				motion.velocity.x = 0;
				move.x = 0;
			}
			if ((motion.blockDown && move.y > 0) || (motion.blockUp && move.y < 0)) {
				//std::cout << "Vert. block" << std::endl;
				motion.velocity.y = 0;
				move.y = 0;
			}
      
			if (p.moving_platform != nullptr) {
				//std::cout << p.moving_platform->velocity.x << std::endl;
				if ((motion.blockLeft && p.moving_platform->velocity.x < 0) || (motion.blockRight && p.moving_platform->velocity.x > 0)) {
					inspace.position.y += p.moving_platform->velocity.y * step_seconds;
				}
				else if (motion.blockDown == false) {
					//On door
				}
				else 
				{
					inspace.position += p.moving_platform->velocity * step_seconds;
			    }
		    }


		    if (!motion.blockDown) { // !!! IN THE AIR
        
        /* if (registry.players.has(entity)) {
            if ((motion.blockLeft && move.x < 0) || (motion.blockRight && move.x > 0)) {
                move.x = 0;
            }
            if ((motion.blockDown && move.y > 0) || (motion.blockUp && move.y < 0)) {
                move.y = 0;
            }
        } else if (registry.terrains.has(entity)) {
            Terrain& t = registry.terrains.get(entity);
            t.bottomRight += move;
            t.upLeft += move; 
        }*/
		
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

				if (p.is_wall_sliding && !motion.blockLeft && !motion.blockRight) {
					p.is_wall_sliding = false;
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

		} else if (registry.terrains.has(entity)) {
			Terrain& t = registry.terrains.get(entity);
			t.bottomRight += move;
			t.upLeft += move;
		}
		
		bool willHit = false;

		/*
		for (auto& entity : registry.terrains.entities) {
			InSpace& is = registry.inspaces.get(entity);
			InSpace temp;
			temp.position = inspace.position + move;
			if (rectCollides(temp, is)) {
				willHit = true;
				break;
			}
		}

		if (!willHit) {
			inspace.position += move;
		}
		*/
		inspace.position += move;

		motion.blockLeft = false;
		motion.blockRight = false;
		motion.blockUp = false;
		motion.blockDown = false;
	}

	for (int i = 0; i < registry.players.components.size(); i++) {
		registry.players.components[i].moving_platform = nullptr;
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

			if (rectCollides(inspace_i, inspace_j))
			{
				
				// Create a collisions event
				// We are abusing the ECS system a bit in that we potentially insert muliple collisions for the same entity
				registry.collisions.emplace_with_duplicates(entity_i, entity_j);
				registry.collisions.emplace_with_duplicates(entity_j, entity_i);
			}
		}
	}
}