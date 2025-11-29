#pragma once

#include "world_init.hpp"
#include "tiny_ecs_registry.hpp"
#include "json.hpp"
#include <iostream>
#include <iomanip>

void loadLevel(WorldSystem* world, RenderSystem *renderer, int level_id, std::string level_path);

void loadHallway(WorldSystem* world, RenderSystem *renderer, int previous_level, int next_level);

void loadFinalGradeRoom(WorldSystem* world, RenderSystem *renderer);

enum class LEVEL_ID
{
	TUTORIAL = 0,
    LEVEL_1 = 1,
    LEVEL_2 = 2,
    LEVEL_3 = 3,
    LEVEL_4 = 4,
    LEVEL_5 = 5,
    LEVEL_COUNT = LEVEL_5 + 1
};
const int level_count = (int)LEVEL_ID::LEVEL_COUNT;