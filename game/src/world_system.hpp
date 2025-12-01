#pragma once

// internal
#include "common.hpp"

// stlib
#include <vector>
#include <random>
#include <set>

#define SDL_MAIN_HANDLED
#include <SDL.h>
#include <SDL_mixer.h>

#include "render_system.hpp"

// Container for all our entities and game logic. Individual rendering / update is
// deferred to the relative update() methods
class WorldSystem
{
public:
	WorldSystem();

	// Creates a window
	GLFWwindow *create_window();

	// starts the game
	void init(RenderSystem *renderer);

	// Releases all associated resources
	~WorldSystem();

	// Steps the game ahead by ms milliseconds
	bool step(float elapsed_ms);

	// Check for collisions
	void handle_collisions();

	void updateWallSlideEmitter(float elapsed_ms);
	void updateFireballEmitters(float elapsed_ms);

	void load_high_score();
	void save_high_score();

	// Should the game be over ?
	bool is_over() const;
    int coins = 0;
    int score = 0;
	int total_score = 0;
	int high_score = 0;

	Entity gradeText;
	bool agrade = false;
	float rainbow = 0.0f;
	float fireworks = 0.0f;
    bool still_caged = true;

	// Game completion timer
	float total_game_time_ms = 0.0f;
	bool timer_running = false;
	
private:
	Entity pause_screen;
	// Input callback functions
    void set_player_color(Player player, Entity entity);
    void minor_death(Entity entity);
	void major_death(Entity entity);
	void on_key(int key, int, int action, int mod);
	void on_mouse_move(vec2 pos);
	void on_mouse_click(int button, int action, int mods);
    void stepDoors(float elapsed_ms_since_last_update);
    void stepRockets(float elapsed_ms_since_last_update);
	void stepIframes(float elapsed_ms_since_last_update);
	void stepParticleEmitters(float elapsed_ms_since_last_update);
	void stepParticles(float elapsed_ms_since_last_update);
	void stepTurtles(float elapsed_ms_since_last_update);
	// camera update
	void update_camera(float elapsed_ms_since_last_update);

	// Start camera pan-down animation
	void start_camera_pan(vec2 start_pos, vec2 target_pos, float duration_ms = 2000.f);
	void do_camera_pan(Camera &cam, float elapsed_ms_since_last_update);

	// restart level
	void restart_game();

	void switch_level(int level_number);

	void playMusic(int id);
	void playSound(int id);
	void checkSound(Mix_Chunk* sound);

	void updateSlimeDestination(Entity slime, Entity terrain, int blockDir);

	void tutorialText();
	int tutorialSection = 0;
	std::vector<Entity> tutorialTexts;

	// OpenGL window handle
	GLFWwindow *window;

	// Game state
	RenderSystem *renderer;
	Entity player;
	Entity camera;
	int checkpoint_id = 0;
	vec2 respawn_point = {100.f, 610.f};
	int current_level = 0;

	// text
	Entity score_text;
	Entity fps_text;
	Entity pause_text;

	// Track visited levels for camera pan effect
	std::set<int> visited_levels;

	// music references
	Mix_Music* calm_music;
	Mix_Music* level_music;

	Mix_Chunk* tutorial_main;

	Mix_Chunk* level_1_main;
	Mix_Chunk* level_1_drum_main;
	Mix_Chunk* level_1_drum_secondary;

	Mix_Chunk* level_2_main;
	Mix_Chunk* level_2_drum_main;
	Mix_Chunk* level_2_drum_secondary;

	// sound references
	Mix_Chunk* chunk_coin1;
	Mix_Chunk* chunk_coin2;
	Mix_Chunk* chunk_coin3;
	Mix_Chunk* chunk_coin4;
	Mix_Chunk* chunk_coin5;
	Mix_Chunk* chunk_majordeath;
	Mix_Chunk* chunk_minordeath;
	Mix_Chunk* chunk_door;
	Mix_Chunk* chunk_jump;
	Mix_Chunk* chunk_key;
	Mix_Chunk* chunk_gate;
	Mix_Chunk* chunk_hourglass;
	Mix_Chunk* chunk_jumper;
	Mix_Chunk* chunk_fireball;
	Mix_Chunk* chunk_firework;
	Mix_Chunk* chunk_slime;
	Mix_Chunk* chunk_roar;
	Mix_Chunk* chunk_cage;
	// C++ random number generator
	std::default_random_engine rng;
	std::uniform_real_distribution<float> uniform_dist; // number between 0..1

	Entity title_screen;
	bool showing_title = false;
};

extern bool isPaused;
extern bool showFPS;