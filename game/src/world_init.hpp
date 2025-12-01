#pragma once

#include "common.hpp"
#include "tiny_ecs.hpp"
#include "render_system.hpp"

// These are hardcoded to the dimensions of the entity texture
// BB = bounding box
// scale everything by global scale for pixel size consistency
const float GLOBAL_PIXEL_SCALE = 40.f;

const float FISH_BB_WIDTH = 0.6f * 165.f;
const float FISH_BB_HEIGHT = 0.6f * 165.f;
const float CRAB_WIDTH = 120.0f;
const float CRAB_HEIGHT = 60.0f;
const float ROCKET_WIDTH = 100.0f;
const float ROCKET_HEIGHT = 30.0f;
const float DOOR_WIDTH = 80.0f;
const float DOOR_HEIGHT = 80.0f;
const float BUTTON_WIDTH = 50.0f;
const float BUTTON_HEIGHT = 20.0f;
const float GOLEM_WIDTH = 60.0f;
const float GOLEM_HEIGHT = 80.0f;
const float SLIME_WIDTH = 60.0f;
const float SLIME_HEIGHT = 40.0f;
const float PEASHOOTER_WIDTH = 65.0f;
const float PEASHOOTER_HEIGHT = 65.0f;
const float PEA_WIDTH = 20.0f;
const float PEA_HEIGHT = 20.0f;
const float CLOUD_WIDTH = 150.0f;
const float CLOUD_HEIGHT = 100.0f;
const float STAR_WIDTH = 32.0f;
const float STAR_HEIGHT = 32.0f;
const float TURTLE_WIDTH = 120.0f;
const float TURTLE_HEIGHT = 60.0f;

Entity createDoor(RenderSystem *renderer, vec2 ul, vec2 br, int button_id, vec3 color, float open_speed, float close_speed);
Entity createTerrain(RenderSystem *renderer, vec2 ul, vec2 br);
Entity createKillerBrick(RenderSystem *renderer, vec2 ul, vec2 br);
Entity createCrab(RenderSystem *renderer, vec2 position);
Entity createPlayer(RenderSystem *renderer, vec2 position);
Entity createCamera(vec2 position, float zoom);
Entity createKey(RenderSystem *renderer, vec2 position, int id, vec3 color = vec3(1.f, 1.f, 1.f));
Entity createButton(RenderSystem *renderer, vec2 position, int id, vec3 color = vec3(1.f, 1.f, 1.f));
Entity createGate(RenderSystem *renderer, vec2 ul, vec2 br, int key_id, vec3 color);
Entity createPauseScreen(RenderSystem *renderer, vec2 position);
Entity createLevelDoor(RenderSystem *renderer, vec2 position, vec3 color, int next_level, int door_id);
Entity createAggroCrab(RenderSystem* renderer, vec2 position);
Entity createBackground(RenderSystem* renderer, float parallax, float darken, float height, float width);
Entity createCoin(RenderSystem* renderer, vec2 position);
Entity createCage(RenderSystem* renderer, vec2 position);
Entity createBat(RenderSystem* renderer, vec2 start, vec2 end, vec2 hit);
Entity createText(const std::string& content, float scale, glm::vec2 position, glm::vec3 color);
Entity createRocket(RenderSystem *renderer, vec2 start, float end, float acceleration, float up_speed, float down_speed);
Entity createGolem(RenderSystem* renderer, vec2 position);
Entity createBakedText(const std::string& content, float scale, vec2 position, vec3 color);
Entity createDeathPit(RenderSystem* renderer, float y, float speed = -30);
Entity createParticleEmitter(RenderSystem* renderer, vec2 position, float lifespan, float radius, float rate, bool fromPoint, bool spread, float spreadPower, vec2 pvelocity, vec4 colour, float plifespan, float psize);
Entity createParticle(RenderSystem* renderer, vec2 position, vec2 velocity, vec4 colour, float lifespan, float size);
Entity createItem(RenderSystem* renderer, vec2 position, enum ItemType type);
Entity createTitleScreen(RenderSystem* renderer, vec2 position);
Entity createSlime(RenderSystem* renderer, vec2 position);
Entity createPeashooter(RenderSystem* renderer, vec2 position);
Entity createPea(RenderSystem* renderer, vec2 position, vec2 velocity);
Entity createFireball(RenderSystem* renderer, vec2 position, vec2 velocity);
Entity createCheckpoint(RenderSystem* renderer, vec2 ul, vec2 br, vec2 respawn_point, int id);
Entity createBlueSkyBackground(RenderSystem* renderer, float parallax, float darken, float height, float width);
Entity createCloud(RenderSystem* renderer, vec2 position, float alpha);
Entity createStar(RenderSystem* renderer, vec2 position, float alpha);
Entity createBlueSkyTerrain(RenderSystem* renderer, vec2 ul, vec2 br, vec3 color);
Entity createTurtle(RenderSystem* renderer, vec2 position);
