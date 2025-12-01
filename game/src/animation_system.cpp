#include "animation_system.hpp"
#include "tiny_ecs.hpp"
#include "tiny_ecs_registry.hpp"
#include "components.hpp"
#include <algorithm>
#include <iostream>
#include <cmath>

/**
 * Hermite interpolation between two points with tangents
 */
float hermite(float t, float p0, float m0, float p1, float m1)
{
	float t2 = t * t;
	float t3 = t2 * t;

	// Hermite basis functions
	float h00 = 2.0f * t3 - 3.0f * t2 + 1.0f;   // (2t³ - 3t² + 1)
	float h10 = t3 - 2.0f * t2 + t;             // (t³ - 2t² + t)
	float h01 = -2.0f * t3 + 3.0f * t2;         // (-2t³ + 3t²)
	float h11 = t3 - t2;                        // (t³ - t²)

	return h00 * p0 + h10 * m0 + h01 * p1 + h11 * m1;
}

void updatePlayer(float dt) 
{
	if (registry.players.entities.size() == 0) {
		return;
	}
	
	Entity e = registry.players.entities[0];
	Player &p = registry.players.components[0];

	if (!registry.animations.has(e) || !registry.inspaces.has(e)) {
		return;
	}

	RenderRequest &rr = registry.renderRequests.get(e);
	InSpace &is = registry.inspaces.get(e);

	// flip sprite based on facing (moving left -> negative scale.x)
	float base_scale = std::abs(is.scale.x);
	if (p.is_moving_left)
		is.scale.x = -base_scale;
	else if (p.is_moving_right)
		is.scale.x = base_scale;
	
	// check death before everything else
	if (p.is_dead)
	{
		rr.used_texture = TEXTURE_ASSET_ID::PLAYER_JUMP;
		return;
	}

	// If there's an animation component and player should run, advance it.
	if (registry.animations.has(e) && !p.is_jumping && !p.is_wall_sliding && (p.is_moving_left || p.is_moving_right))
	{
		Animation &anim = registry.animations.get(e);
		if (anim.frames.empty())
		{
			// fallback: no frames -> idle
			rr.used_texture = TEXTURE_ASSET_ID::PLAYER_IDLE;
			return;
		}

		anim.timer_ms += dt;
		if (anim.timer_ms >= anim.frame_duration_ms)
		{
			anim.timer_ms -= anim.frame_duration_ms;
			anim.current_frame++;
			if (anim.current_frame >= (int)anim.frames.size())
			{
				if (anim.looping)
					anim.current_frame = 0;
				else
					anim.current_frame = (int)anim.frames.size() - 1;
			}
		}
		rr.used_texture = anim.frames[anim.current_frame];
		return;
	}



	// Not running: pick the appropriate single-frame texture
	if (p.is_jumping && !p.is_wall_sliding)
	{
		rr.used_texture = TEXTURE_ASSET_ID::PLAYER_JUMP;
	}
	else if (p.is_wall_sliding)
	{
		rr.used_texture = TEXTURE_ASSET_ID::PLAYER_WALL;
	}
	else
	{
		rr.used_texture = TEXTURE_ASSET_ID::PLAYER_IDLE;
		// reset animation timer if present
		if (registry.animations.has(e))
		{
			Animation &anim = registry.animations.get(e);
			anim.timer_ms = 0.f;
			anim.current_frame = 0;
		}
	}
}

void updateEnemies(float dt)
{
    for (auto group : {registry.crabs.entities, registry.bats.entities, registry.slimes.entities, registry.peashooters.entities, registry.deathPits.entities}) {
        for (Entity e : group) {
            if (!registry.animations.has(e) || !registry.inspaces.has(e)) {
				continue;
            }

            RenderRequest& rr = registry.renderRequests.get(e);
            InSpace& is = registry.inspaces.get(e);
            Motion& m = registry.motions.get(e);

            // flip sprite based on facing (moving left -> negative scale.x)
            float base_scale = std::abs(is.scale.x);
            if (m.velocity.x > 0)
                is.scale.x = base_scale;
            else if (m.velocity.x < 0)
                is.scale.x = -base_scale;

            // If there's an animation component and player should run, advance it.
            if (registry.animations.has(e))
            {
                Animation& anim = registry.animations.get(e);

                anim.timer_ms += dt;
                if (anim.timer_ms >= anim.frame_duration_ms)
                {
                    anim.timer_ms -= anim.frame_duration_ms;
                    anim.current_frame++;
                    if (anim.current_frame >= (int)anim.frames.size())
                    {
                        if (anim.looping)
                            anim.current_frame = 0;
                        else
                            anim.current_frame = (int)anim.frames.size() - 1;
                    }
                }
                rr.used_texture = anim.frames[anim.current_frame];
            }
        }
    }

	return;
}

void updateTurtles(float dt) {
	for (Entity e : registry.turtles.entities) {
            if (!registry.animations.has(e) || !registry.inspaces.has(e)) {
				continue;
            }

            RenderRequest& rr = registry.renderRequests.get(e);
            InSpace& is = registry.inspaces.get(e);
            Motion& m = registry.motions.get(e);

            // flip sprite based on facing (moving left -> negative scale.x)
            float base_scale = std::abs(is.scale.x);
            if (m.velocity.x > 0)
                is.scale.x = base_scale;
            else if (m.velocity.x < 0)
                is.scale.x = -base_scale;

            // If there's an animation component and player should run, advance it.
            if (registry.animations.has(e))
            {
                Animation& anim = registry.animations.get(e);
			
                anim.timer_ms += dt;
                if (anim.timer_ms >= anim.frame_duration_ms)
                {
                    anim.timer_ms -= anim.frame_duration_ms;
                    anim.current_frame++;
                    if (anim.current_frame >= (int)anim.frames.size())
                    {
                        if (anim.looping)
                            anim.current_frame = 0;
                        else
                            anim.current_frame = (int)anim.frames.size() - 1;
                    }
                }
                rr.used_texture = anim.frames[anim.current_frame];
            }
        }
	return;
}

void updateGolems(float dt)
{
	for (auto group : { registry.golems.entities}) {
		for (Entity e : group) {
			if (!registry.animations.has(e) || !registry.inspaces.has(e)) {
				continue;
			}

			RenderRequest& rr = registry.renderRequests.get(e);
			InSpace& is = registry.inspaces.get(e);
			Motion& m = registry.motions.get(e);

			if (m.velocity.x == 0) {
				rr.used_texture = TEXTURE_ASSET_ID::GOLEM_REST;
				continue;
			}

			// flip sprite based on facing (moving left -> negative scale.x)
			float base_scale = std::abs(is.scale.x);
			if (m.velocity.x > 0)
				is.scale.x = base_scale;
			else if (m.velocity.x < 0)
				is.scale.x = -base_scale;

			// If there's an animation component and player should run, advance it.
			if (registry.animations.has(e))
			{
				Animation& anim = registry.animations.get(e);

				anim.timer_ms += dt;
				if (anim.timer_ms >= anim.frame_duration_ms)
				{
					anim.timer_ms -= anim.frame_duration_ms;
					anim.current_frame++;
					if (anim.current_frame >= (int)anim.frames.size())
					{
						if (anim.looping)
							anim.current_frame = 0;
						else
							anim.current_frame = (int)anim.frames.size() - 1;
					}
				}
				rr.used_texture = anim.frames[anim.current_frame];
			}
		}
	}

	return;
}

void updateCage(float dt, bool still_caged)
{
	for (auto group : { registry.cages.entities}) {
		for (Entity e : group) {
            if (!registry.animations.has(e) || !registry.inspaces.has(e)) {
				continue;
            }
            
            RenderRequest& rr = registry.renderRequests.get(e);
            InSpace& is = registry.inspaces.get(e);
            Motion& m = registry.motions.get(e);
            if (still_caged) {
                continue;
            }
            if (registry.animations.has(e))
            {
                Animation& anim = registry.animations.get(e);

                anim.timer_ms += dt;
                if (anim.timer_ms >= anim.frame_duration_ms)
                {
                    anim.timer_ms -= anim.frame_duration_ms;
                    anim.current_frame++;
                    if (anim.current_frame >= (int)anim.frames.size())
                    {
                        if (anim.looping)
                            anim.current_frame = 0;
                        else
                            anim.current_frame = (int)anim.frames.size() - 1;
                    }
                }
                rr.used_texture = anim.frames[anim.current_frame];
            }
		}
	}

	return;
}


void updateKillerBricks(float dt)
{
	for (Entity e : registry.deadlys.entities) {
		if (!registry.animations.has(e) || !registry.inspaces.has(e)) {
			continue;
		}

		RenderRequest& rr = registry.renderRequests.get(e);
		InSpace& is = registry.inspaces.get(e);


		if (registry.animations.has(e))
		{
			Animation& anim = registry.animations.get(e);

			anim.timer_ms += dt;
			if (anim.timer_ms >= anim.frame_duration_ms)
			{
				anim.timer_ms -= anim.frame_duration_ms;
				anim.current_frame++;
				if (anim.current_frame >= (int)anim.frames.size())
				{
					if (anim.looping)
						anim.current_frame = 0;
					else
						anim.current_frame = (int)anim.frames.size() - 1;
				}
			}
			rr.used_texture = anim.frames[anim.current_frame];
		}
	}

	return;
}

void updateItems(float dt) {
	for (Entity e : registry.items.entities) {
		if (!registry.items.has(e) || !registry.inspaces.has(e)) {
			continue;
		}

		Item& item = registry.items.get(e);
		InSpace& inspace = registry.inspaces.get(e);

		// Update time and wrap around for looping
		item.time += dt;
		if (item.time >= item.duration) {
			item.time = fmod(item.time, item.duration);
		}

		// Normalize time to [0, 1]
		float t = item.time / item.duration;

		// Determine which segment we're in and interpolate
		float y_offset = 0.0f;

		if (t < 0.5f) {
			// Segment 0: interpolate from p0 to p1 (bottom to top)
			float local_t = t / 0.5f; // normalize to [0, 1]
			y_offset = hermite(local_t, item.p0.y, item.m0.y, item.p1.y, item.m1.y);
		} else {
			// Segment 1: interpolate from p1 to p2 (top to bottom)
			float local_t = (t - 0.5f) / 0.5f; // normalize to [0, 1]
			y_offset = hermite(local_t, item.p1.y, item.m1.y, item.p2.y, item.m2.y);
		}

		// Apply the offset to the position
		inspace.position.y = item.base_y + (y_offset * item.amplitude);
	}

	return;
}

void updateCoins(float dt) {
	for (Entity e : registry.coins.entities) {
		if (!registry.coins.has(e) || !registry.inspaces.has(e)) {
			continue;
		}

		Coin& coin = registry.coins.get(e);
		InSpace& inspace = registry.inspaces.get(e);

		// Update time and wrap around for looping
		coin.time += dt;
		if (coin.time >= coin.duration) {
			coin.time = fmod(coin.time, coin.duration);
		}

		// Normalize time to [0, 1]
		float t = coin.time / coin.duration;

		// Determine which segment we're in and interpolate
		float y_offset = 0.0f;

		if (t < 0.5f) {
			// Segment 0: interpolate from p0 to p1 (bottom to top)
			float local_t = t / 0.5f; // normalize to [0, 1]
			y_offset = hermite(local_t, coin.p0.y, coin.m0.y, coin.p1.y, coin.m1.y);
		} else {
			// Segment 1: interpolate from p1 to p2 (top to bottom)
			float local_t = (t - 0.5f) / 0.5f; // normalize to [0, 1]
			y_offset = hermite(local_t, coin.p1.y, coin.m1.y, coin.p2.y, coin.m2.y);
		}

		// Apply the offset to the position
		inspace.position.y = coin.base_y + (y_offset * coin.amplitude);
	}

	return;
}

void AnimationSystem::step(float dt, bool still_caged)
{
	updatePlayer(dt);
	updateCage(dt, still_caged);
	updateEnemies(dt);
	updateGolems(dt);
	updateTurtles(dt);
	updateCoins(dt);
	updateItems(dt);
	updateKillerBricks(dt);
}