#pragma once

// internal
#include "common.hpp"

// stlib
#include <vector>
#include <random>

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

	// Should the game be over ?
	bool is_over() const;
    int coins = 0;
private:
	Entity pause_screen;
	// Input callback functions
    void kill_player(Entity entity);
	void on_key(int key, int, int action, int mod);
	void on_mouse_move(vec2 pos);
    void stepDoors(float elapsed_ms_since_last_update);
    void stepRockets(float elapsed_ms_since_last_update);
	// camera update
	void update_camera();

	// restart level
	void restart_game();

	void switch_level(int level_number);

	void playMusic(int id);

	// OpenGL window handle
	GLFWwindow *window;

	// Game state
	RenderSystem *renderer;
	Entity player;
	Entity camera;

	// text
	Entity score_text;
	Entity fps_text;

	// music references
	Mix_Music* calm_music;
	Mix_Music* level_music;

	// C++ random number generator
	std::default_random_engine rng;
	std::uniform_real_distribution<float> uniform_dist; // number between 0..1
};

extern bool isPaused;