#include "world_init.hpp"
#include "tiny_ecs_registry.hpp"


Entity createFish(RenderSystem* renderer, vec2 position)
{
	// Reserve en entity
	auto entity = Entity();

	// Store a reference to the potentially re-used mesh object
	Mesh& mesh = renderer->getMesh(GEOMETRY_BUFFER_ID::SPRITE);
	registry.meshPtrs.emplace(entity, &mesh);

	// Initialize the position, scale, and physics components
	auto& motion = registry.motions.emplace(entity);
	motion.velocity = { 50, 0 };

	auto& inspace = registry.inspaces.emplace(entity);
	inspace.angle = 0.f;
	inspace.position = position;

	// Setting initial values, scale is negative to make it face the opposite way
	inspace.scale = vec2({ -FISH_BB_WIDTH, FISH_BB_HEIGHT });

	registry.renderRequests.insert(
		entity,
		{
			TEXTURE_ASSET_ID::FISH,
			EFFECT_ASSET_ID::TEXTURED,
			GEOMETRY_BUFFER_ID::SPRITE
		});

	return entity;
}