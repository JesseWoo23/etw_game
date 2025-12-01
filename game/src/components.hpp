#pragma once
#include "common.hpp"
#include <vector>
#include <unordered_map>
#include "../ext/stb_image/stb_image.h"

/**
 * The following enumerators represent global identifiers refering to graphic
 * assets. For example TEXTURE_ASSET_ID are the identifiers of each texture
 * currently supported by the system.
 *
 * So, instead of referring to a game asset directly, the game logic just
 * uses these enumerators and the RenderRequest struct to inform the renderer
 * how to structure the next draw command.
 *
 * There are 2 reasons for this:
 *
 * First, game assets such as textures and meshes are large and should not be
 * copied around as this wastes memory and runtime. Thus separating the data
 * from its representation makes the system faster.
 *
 * Second, it is good practice to decouple the game logic from the render logic.
 * Imagine, for example, changing from OpenGL to Vulkan, if the game logic
 * depends on OpenGL semantics it will be much harder to do the switch than if
 * the renderer encapsulates all asset data and the game logic is agnostic to it.
 *
 * The final value in each enumeration is both a way to keep track of how many
 * enums there are, and as a default value to represent uninitialized fields.
 */

enum class TEXTURE_ASSET_ID
{
	FISH = 0,
	CRAB = 1,
	KEY = 2,
	GATE = 3,
	PAUSE = 4,
	BUTTON = 5,
	PLAYER_IDLE = 6,
	PLAYER_RUN1 = 7,
	PLAYER_RUN2 = 8,
	PLAYER_JUMP = 9,
	PLAYER_WALL = 10,
	DUNGEON = 11,
	DOOR = 12,
	BACKGROUND = 13,
	CRAB_1 = 14,
	CRAB_2 = 15,
	COIN = 16,
	BAT_1 = 17,
	BAT_2 = 18,
	ACRAB_1 = 19,
	ACRAB_2 = 20,
	ROCKET = 21,
	HAZARD_1 = 22,
	HAZARD_2 = 23,
	HAZARD_3 = 24,
	BUTTON_UP = 25,
	BUTTON_DOWN = 26,
	DOOR_OPEN = 27,
	DOOR_CLOSED = 28,
	GOLEM_WALK1 = 29,
	GOLEM_WALK2 = 30,
	GOLEM_REST = 31,
	KEY_DOOR = 32,
	DEATHPIT = 33,
    HOURGLASS = 34,
    JUMPER = 35,
	TITLE_SCREEN = 36,
	SLIME_1 = 37,
	SLIME_2 = 38,
	PEASHOOTER_1 = 39,
	PEASHOOTER_2 = 40,
	PEA = 41,
    CIRCLET = 42,
    FIREBALL = 43,
    CAGE = 44,
    CAGE2 = 45,
    CAGE3 = 46,
    CAGE4 = 47,
    CAGE5 = 48,
	PIT1 = 49,
	PIT2 = 50,
	PAUSE2 = 51,
    DIALOGUE = 52,
	BLUE_SKY_BACKGROUND = 53,
	CLOUD = 54,
	STAR = 55,
	PEASHOOTER_S_1 = 56,
	PEASHOOTER_S_2 = 57,
	ACRAB_S_1 = 58,
	ACRAB_S_2 = 59,
	CRAB_S_1 = 60,
	CRAB_S_2 = 61,
	BAT_S_1 = 62,
	BAT_S_2 = 63,
 	TURTLE_SAFE_1 = 64,
	TURTLE_SAFE_2 = 65,
	TURTLE_SAFE_3 = 66,
	TURTLE_DANGEROUS_1 = 67,
	TURTLE_DANGEROUS_2 = 68,
	TURTLE_DANGEROUS_3 = 69,
	TEXTURE_COUNT = TURTLE_DANGEROUS_3 + 1,
};
const int texture_count = (int)TEXTURE_ASSET_ID::TEXTURE_COUNT;

enum class EFFECT_ASSET_ID
{
	COLOURED = 0,
	TEXTURED = COLOURED + 1,
	WATER = TEXTURED + 1,
	WALL_TEXTURE = WATER + 1,
	ALPHA_TEXTURED = WALL_TEXTURE + 1,
	EFFECT_COUNT = ALPHA_TEXTURED + 1
};
const int effect_count = (int)EFFECT_ASSET_ID::EFFECT_COUNT;

enum class GEOMETRY_BUFFER_ID
{
	SPRITE = 0,
	SCREEN_TRIANGLE = SPRITE + 1,
	TERRAIN = SCREEN_TRIANGLE + 1,
	GEOMETRY_COUNT = TERRAIN + 1
};
const int geometry_count = (int)GEOMETRY_BUFFER_ID::GEOMETRY_COUNT;

struct RenderRequest
{
	TEXTURE_ASSET_ID used_texture = TEXTURE_ASSET_ID::TEXTURE_COUNT;
	EFFECT_ASSET_ID used_effect = EFFECT_ASSET_ID::EFFECT_COUNT;
	GEOMETRY_BUFFER_ID used_geometry = GEOMETRY_BUFFER_ID::GEOMETRY_COUNT;
};

struct Cage
{
};
struct Dialogue
{

};
struct LightUp
{
	float timer_ms = 0.f;
};

// All data relevant to the shape and motion of entities
struct Motion
{
	vec2 velocity = {0, 0};
	bool blockLeft = false;
	bool blockRight = false;
	bool blockUp = false;
	bool blockDown = false;
    float stunned = 0.0;
};

struct Fireball {
    int shots;
};

struct HourGlass {
    float freeze_time;
};

enum ItemType {
    NONE,
    HOURGLASS,
    JUMPER,
    FIREBALL
};

struct FireProj {
	float emit_timer = 150.f;
};

struct Item {
    enum ItemType type;
    union {
        Fireball fb;
        HourGlass hg;
    } item;
	// Hermite interpolation for smooth floating motion
	float time = 0.f;           // Current time in the animation cycle
	float duration = 2000.f;    // Duration of one complete cycle in ms
	float base_y = 0.f;         // The base Y position around which to float
	float amplitude = 2.5f;     // How far up/down the object floats

	// Hermite keyframes for smooth looping motion
	// Segment 0 (t: 0.0 -> 0.5): bottom to top
	// Segment 1 (t: 0.5 -> 1.0): top to bottom

	vec2 p0 = {0.0f, -1.0f};     // Position at t=0 (bottom - initial position)
	vec2 m0 = {0.0f, 2.0f};      // Tangent at t=0 (upward velocity)
	vec2 p1 = {0.5f, 1.0f};      // Position at t=0.5 (peak)
	vec2 m1 = {0.0f, 0.0f};      // Tangent at t=0.5 (zero velocity at peak for smooth turn)
	vec2 p2 = {1.0f, -1.0f};     // Position at t=1.0 (back to bottom)
	vec2 m2 = {0.0f, 2.0f};      // Tangent at t=1.0 (upward velocity for smooth loop)
};


// Player component
struct Player
{
    Item current_item;
	bool is_dead = false;
	bool is_major_dead = false;
	bool is_jumping = false;
	bool is_moving_right = false;
	bool is_moving_left = false;
	bool is_wall_sliding = false;
	bool is_wall_jumping = false;
    int direction = 1;
	Motion *moving_platform = nullptr;
    bool is_rocket_platform = false;
	bool has_key = false;
	int key_id = -1; // -1 means no key, otherwise stores the ID of the key they picked up
	vec3 keyCol = { 0, 0, 0 };
	bool on_door = false;
	int door_id = -1;
	int score = 0;
	float slide_timer = 100.0f;
	bool is_invincible = false; // i-frames after taking damage
	float invincibility_timer_ms = 0.0f;
	bool is_knockback = false; // true when player is being knocked back
	float knockback_timer_ms = 0.0f; // duration of knockback
	float deathProximity = 0.0f;
};

struct Animation
{
	std::vector<TEXTURE_ASSET_ID> frames;
	float frame_duration_ms = 100.f;
	float timer_ms = 0.f;
	int current_frame = 0;
	bool looping = true;
};

struct Camera
{
	vec2 position = {0, 0};
	float zoom = 1.f;
	float zoom_timer_ms = 0.f;

	// Camera pan-down animation
	bool is_panning = false;
	float pan_timer_ms = 0.f;
	float pan_duration_ms = 3000.f; // 3 seconds for pan animation
	vec2 pan_start_position = {0, 0};
	vec2 pan_target_position = {0, 0};

	// Track multi-part pan sequence for death pit reveal
    bool shown_pit = false;
    bool returned_from_pit = false;

	// Cooldown to linger between pans
	float pan_cooldown = 500.f;
	float pan_cooldown_ms = 0.f;
    int pending_pan = 0;

	float smoothFactor = 0.03f;

};


struct Background {
	float parallax = 0.5f;
};

struct LevelDoor 
{
	int id = 0;
	int next_level = 0;
	float wait = 500.0f;
	bool open = false;
};

// anything that is deadly to the player
struct Deadly
{
};

struct Crazy
{
};

struct Golem
{
};

enum class SlimeState {
	HORIZONTAL_LEFT,   // Moving horizontally to the left
	HORIZONTAL_RIGHT,  // Moving horizontally to the right
	CLIMBING_UP,       // Climbing up a wall
	CLIMBING_DOWN      // Climbing down a wall
};

struct Slime
{
	SlimeState state = SlimeState::HORIZONTAL_LEFT;
	vec2 destination = {0, 0};           // Current destination point
	int wall_side = -1;
};

struct Turtle
{
	bool is_dangerous = false;
	float state_timer_ms = 0.0f;
	float safe_duration_ms = 4000.0f; 
	float danger_duration_ms = 2000.0f;
	float normal_speed = 80.0f;
	bool is_blocked = false;  // True when player is blocking from the side
	int blocked_direction = -1;
};

struct Peashooter {
	float shoot_timer_ms = 0.0f;
};

struct Triangle {
	vec2 v0;
	vec2 v1;
	vec2 v2;
};

struct CMesh {
	std::vector<Triangle> triangles;
};

struct Aggro 
{
	bool seeLeft = false;
	bool seeRight = false;
};

// anything the player can eat
struct Eatable
{
};


struct ParticleEmitter
{
	vec2 position;
	float lifespan;
	float radius;
	float rate;
	float accum;
	bool fromPoint;
	bool spread;
	float spreadPower;
	vec2 pvelocity;
	vec4 pcolour;
	float plifespan;
	float psize;
};

struct Particle {
	vec4 colour;
	vec2 position;
	vec2 velocity;
	float lifespan;
	float size;
};

// anything that occupies space in game
struct InSpace
{
	float angle = 0;
	vec2 position = {0, 0};
	vec2 scale = {10, 10};
};

struct Terrain
{
	vec2 upLeft = {0, 0};
	vec2 bottomRight = {0, 0};
};

// Stucture to store collision information
struct Collision
{
	// Note, the first object is stored in the ECS container.entities
	Entity other; // the second object involved in the collision
	Collision(Entity &other) { this->other = other; };
};

// Data structure for toggling debug mode
struct Debug
{
	bool in_debug_mode = 0;
	bool in_freeze_mode = 0;
};
extern Debug debugging;

struct Crab
{

};

struct Rocket
{
	bool moving = false;
    float start_y;
    float end_y;
    float acceleration;
    float up_speed;
    float down_speed;
    float final_speed;
};

struct Bat
{
    vec2 a;
    vec2 b;
    vec2 c;
    float cur = 0;
};

struct Key
{
	vec3 color = {1.f, 1.f, 1.f}; // default white
	int id = 0;					  // unique identifier for this key
};

struct ButtonComponent
{
	vec3 color = {1.f, 1.f, 1.f}; // default white
	int id = 0;					  // unique identifier for this key
    bool is_pressed = false;
};

struct Gate
{
	bool is_locked = true;
	int key_id = 0; // ID of the key that can unlock this gate
};

struct Door
{
	bool is_locked = true;
	int button_id = 0;
    float open_speed;
    float close_speed;
    float midY = 0;
    float length = 0;
    float offset = 0; // door position
};


// Sets the brightness of the screen
struct ScreenState
{
	float darken_screen_factor = -1;
};

// A struct to refer to debugging graphics in the ECS
struct DebugComponent
{
	// Note, an empty struct has size 1
};

// A timer that will be associated to dying salmon
struct DeathTimer
{
	float counter_ms = 1000.0f;
};

// Single Vertex Buffer element for non-textured meshes (coloured.vs.glsl & salmon.vs.glsl)
struct ColoredVertex
{
	vec3 position;
	vec3 color;
};

// Single Vertex Buffer element for textured sprites (textured.vs.glsl)
struct TexturedVertex
{
	vec3 position;
	vec2 texcoord;
};

// Mesh datastructure for storing vertex and index buffers
struct Mesh
{
	static bool loadFromOBJFile(std::string obj_path, std::vector<ColoredVertex> &out_vertices, std::vector<uint16_t> &out_vertex_indices, vec2 &out_size);
	vec2 original_size = {1, 1};
	std::vector<ColoredVertex> vertices;
	std::vector<uint16_t> vertex_indices;
};

struct PauseScreen
{
};

struct Coin
{
	// Hermite interpolation for smooth floating motion
	float time = 0.f;           // Current time in the animation cycle
	float duration = 2000.f;    // Duration of one complete cycle in ms
	float base_y = 0.f;         // The base Y position around which to float
	float amplitude = 2.5f;     // How far up/down the object floats

	// Hermite keyframes for smooth looping motion
	// Segment 0 (t: 0.0 -> 0.5): bottom to top
	// Segment 1 (t: 0.5 -> 1.0): top to bottom

	vec2 p0 = {0.0f, -1.0f};     // Position at t=0 (bottom - initial position)
	vec2 m0 = {0.0f, 2.0f};      // Tangent at t=0 (upward velocity)
	vec2 p1 = {0.5f, 1.0f};      // Position at t=0.5 (peak)
	vec2 m1 = {0.0f, 0.0f};      // Tangent at t=0.5 (zero velocity at peak for smooth turn)
	vec2 p2 = {1.0f, -1.0f};     // Position at t=1.0 (back to bottom)
	vec2 m2 = {0.0f, 2.0f};      // Tangent at t=1.0 (upward velocity for smooth loop)

	bool collected = false;
};

struct Text
{
	std::string content;
	float scale;
	glm::vec2 position;
	glm::vec3 color;
};

struct BakedText
{
	std::string content;
	float scale;
	glm::vec2 position;
	glm::vec3 color;
};

struct DeathPit
{
	float speed = -30.f; // rise rate
    float freeze_time = 0.f;
};

struct Pea
{	
};

struct Checkpoint
{
	vec2 respawn_point;
	int id = 0;
};

struct Cloud
{
};

struct Star
{
};

struct Opacity
{
	float alpha = 1.0f; // 0.0 = fully transparent, 1.0 = fully opaque
};