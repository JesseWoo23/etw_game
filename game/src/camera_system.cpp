#include "camera_system.hpp"
#include "tiny_ecs.hpp"
#include "tiny_ecs_registry.hpp"
#include "components.hpp"
#include <iostream>

const float CAMERA_OFFSET = (window_height_px / 8);
const float ZOOM_DURATION = 300.f;
const float DEATH_DURATION = 1000.f;
const float DEFAULT_ZOOM = 1.0f;
const float ZOOM_AMOUNT = 1.05f;
const float EASE_FACTOR = 0.05f;

void update_camera()
{
	Entity player = registry.players.entities[0];
	Entity camera = registry.camera.entities[0];

	if (registry.camera.has(camera) && registry.inspaces.has(player))
	{
		Camera &cam = registry.camera.get(camera);
		InSpace &player_space = registry.inspaces.get(player);

		// adding a little vertical offset so the view is a little higher than the player
		cam.position.y = player_space.position.y - CAMERA_OFFSET;

		if (registry.pauseScreens.components.size() > 0)
		{
			Entity e = registry.pauseScreens.entities[0];
			InSpace &is = registry.inspaces.get(e);

			is.position.y = cam.position.y;
		}
	}
}

void check_minor_death(float deltaTime)
{
	Entity camera = registry.camera.entities[0];
	Camera &cam = registry.camera.get(camera);

	for (Entity entity : registry.deathtimers.entities)
	{
		DeathTimer &counter = registry.deathtimers.get(entity);
		counter.counter_ms -= deltaTime;

		if (counter.counter_ms > 0)
		{
			float time_remaining = counter.counter_ms;
			float zoom_remaining = time_remaining - (DEATH_DURATION - ZOOM_DURATION);

			if (zoom_remaining > 0)
			{
				float progress = DEFAULT_ZOOM - (zoom_remaining / ZOOM_DURATION);
				float eased_progress = DEFAULT_ZOOM - (DEFAULT_ZOOM - progress) * (DEFAULT_ZOOM - progress);

				cam.zoom = DEFAULT_ZOOM + eased_progress * EASE_FACTOR;
			}
			else
			{
				cam.zoom = ZOOM_AMOUNT;
			}
		}
		if (counter.counter_ms < 0)
		{
			if (registry.players.entities.size() > 0)
			{
				cam.zoom_timer_ms = ZOOM_DURATION;
				cam.zoom = ZOOM_AMOUNT;
			}
		}
	}

	// zoom out
	if (registry.players.entities.size() > 0)
	{
		if (cam.zoom_timer_ms > 0.0f)
		{
			cam.zoom_timer_ms -= deltaTime;

			if (registry.camera.size() > 0)
			{
				float t = cam.zoom_timer_ms / ZOOM_DURATION;

				float eased_t = t * t;
				cam.zoom = DEFAULT_ZOOM + eased_t * EASE_FACTOR;
			}

			if (cam.zoom_timer_ms <= 0.0f)
			{
				cam.zoom_timer_ms = 0.0f;
				if (registry.camera.size() > 0)
				{
					cam.zoom = DEFAULT_ZOOM;
				}
			}
		}
	}
}

void check_major_death(float deltaTime)
{
	return;
}

void CameraSystem::step(float deltaTime)
{
	if (registry.players.entities.size() == 0 || registry.camera.entities.size() == 0)
	{
		return;
	}

	check_minor_death(deltaTime);
	check_major_death(deltaTime);
	update_camera();
}