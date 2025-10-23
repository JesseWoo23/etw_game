#include "animation_system.hpp"
#include "tiny_ecs.hpp"
#include "tiny_ecs_registry.hpp"
#include "components.hpp"
#include <algorithm>
#include <iostream>

void updatePlayer(float dt) 
{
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
    for (auto group : {registry.crabs.entities, registry.bats.entities}) {
        for (Entity e : group) {
            if (!registry.animations.has(e) || !registry.inspaces.has(e)) {
                return;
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
                return;
            }
        }
    }
}


void AnimationSystem::step(float dt) 
{
	updatePlayer(dt);
	updateEnemies(dt);
}