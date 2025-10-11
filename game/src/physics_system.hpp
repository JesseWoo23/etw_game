#pragma once

#include "common.hpp"
#include "tiny_ecs.hpp"
#include "components.hpp"
#include "tiny_ecs_registry.hpp"

const float GRAVITY = 550.0f;

// A simple physics system that moves rigid bodies and checks for collision
class PhysicsSystem
{
public:
	void step(float elapsed_ms);
    static bool collideOnTop(const Entity& entity, const Entity& entity_other);
	PhysicsSystem()
	{
	}
private:
    void moveMotions(float elapsed_ms);
    void behaviourEnemies(float elapsed_ms);
    void checkCollisions(float elapsed_ms);
};