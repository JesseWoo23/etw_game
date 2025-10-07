// Header
#include "world_system.hpp"
#include "world_init.hpp"

// stlib
#include <cassert>
#include <sstream>
#include <iostream>

#include "physics_system.hpp"


// create the underwater world
WorldSystem::WorldSystem() {
	// Seeding rng with random device
	rng = std::default_random_engine(std::random_device()());
}

WorldSystem::~WorldSystem() {
	
	// destroy music components
	if (background_music != nullptr)
		Mix_FreeMusic(background_music);

	Mix_CloseAudio();

	// Destroy all created components
	registry.clear_all_components();

	// Close the window
	glfwDestroyWindow(window);
}

// Debugging
namespace {
	void glfw_err_cb(int error, const char *desc) {
		fprintf(stderr, "%d: %s", error, desc);
	}
}

// World initialization
// Note, this has a lot of OpenGL specific things, could be moved to the renderer
GLFWwindow* WorldSystem::create_window() {
	///////////////////////////////////////
	// Initialize GLFW
	glfwSetErrorCallback(glfw_err_cb);
	if (!glfwInit()) {
		fprintf(stderr, "Failed to initialize GLFW");
		return nullptr;
	}

	//-------------------------------------------------------------------------
	// If you are on Linux or Windows, you can change these 2 numbers to 4 and 3 and
	// enable the glDebugMessageCallback to have OpenGL catch your mistakes for you.
	// GLFW / OGL Initialization
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, GL_TRUE);
#if __APPLE__
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif
	glfwWindowHint(GLFW_RESIZABLE, 0);

	// Create the main window (for rendering, keyboard, and mouse input)
	window = glfwCreateWindow(window_width_px, window_height_px, "Escape the Wizard", nullptr, nullptr);
	if (window == nullptr) {
		fprintf(stderr, "Failed to glfwCreateWindow");
		return nullptr;
	}

	// Setting callbacks to member functions (that's why the redirect is needed)
	// Input is handled using GLFW, for more info see
	// http://www.glfw.org/docs/latest/input_guide.html
	glfwSetWindowUserPointer(window, this);
	auto key_redirect = [](GLFWwindow* wnd, int _0, int _1, int _2, int _3) { ((WorldSystem*)glfwGetWindowUserPointer(wnd))->on_key(_0, _1, _2, _3); };
	auto cursor_pos_redirect = [](GLFWwindow* wnd, double _0, double _1) { ((WorldSystem*)glfwGetWindowUserPointer(wnd))->on_mouse_move({ _0, _1 }); };
	glfwSetKeyCallback(window, key_redirect);
	glfwSetCursorPosCallback(window, cursor_pos_redirect);

	//////////////////////////////////////
	// Loading music and sounds with SDL
	if (SDL_Init(SDL_INIT_AUDIO) < 0) {
		fprintf(stderr, "Failed to initialize SDL Audio");
		return nullptr;
	}
	if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) == -1) {
		fprintf(stderr, "Failed to open audio device");
		return nullptr;
	}

	background_music = Mix_LoadMUS(audio_path("music.wav").c_str());

	if (background_music == nullptr) {
		fprintf(stderr, "Failed to load sounds");
		return nullptr;
	}

	return window;
}

void WorldSystem::init(RenderSystem* renderer_arg) {
	this->renderer = renderer_arg;
	// Playing background music indefinitely
	Mix_PlayMusic(background_music, -1);
	fprintf(stderr, "Loaded music\n");

	// Set all states to default
    restart_game();
}

// Update our game world
bool WorldSystem::step(float elapsed_ms_since_last_update) {

	// Remove debug info from the last step
	while (registry.debugComponents.entities.size() > 0)
	    registry.remove_all_components_of(registry.debugComponents.entities.back());

	return true;
}

// Reset the world state to its initial state
void WorldSystem::restart_game() {
	// Debugging for memory/component leaks
	registry.list_all_components();
	printf("Restarting\n");

	// Remove all entities that we created
	// All that have a motion, we could also iterate over all fish, eels, ... but that would be more cumbersome
	while (registry.motions.entities.size() > 0)
	    registry.remove_all_components_of(registry.motions.entities.back());

	// Debugging for memory/component leaks
	registry.list_all_components();

	//createFish(renderer, vec2(window_width_px / 2, window_height_px / 2));
	player = createPlayer(renderer, vec2(400, 350));
	createTerrain(renderer, {0, 500}, { window_width_px - 100, 550 });
	createTerrain(renderer, { 200, 380}, { 250, 500 });
	createTerrain(renderer, { 500, 380 }, { 550, 500 });
    createCrab(renderer, vec2(700, 470));
}

// Compute collisions between entities
void WorldSystem::handle_collisions() {
	// Loop over all collisions detected by the physics system
	auto& collisionsRegistry = registry.collisions;
	for (uint i = 0; i < collisionsRegistry.components.size(); i++) {
		// The entity and its collider
		Entity entity = collisionsRegistry.entities[i];
		Entity entity_other = collisionsRegistry.components[i].other;

		// for now, we are only interested in collisions that involve the salmon
		if (registry.players.has(entity)) {
            bool crab_stomp = false;
            if (registry.crabs.has(entity_other) && registry.deadlys.has(entity_other)) {
                InSpace& crab_pos = registry.inspaces.get(entity_other);
                if (PhysicsSystem::collideOnTop(entity, entity_other)) {
                    Terrain& t = registry.terrains.emplace(entity_other);
					// Eel sprite does not take up the full area of the rectangle, which makes it mook like player is floating. Magic number for now, but fix with proper sprites and scaling
                    t.upLeft = { crab_pos.position.x - (std::abs(crab_pos.scale.x) / 2), crab_pos.position.y - (abs(crab_pos.scale.y) / 2 + 40) };
					t.bottomRight = { crab_pos.position.x + (abs(crab_pos.scale.x) / 2), crab_pos.position.y + (abs(crab_pos.scale.y) / 2) };
                    registry.players.get(entity).moving_platform = &registry.motions.get(entity_other);
                    crab_stomp = true;
					registry.deadlys.remove(entity_other);
                    std::cout << "Crab stomped!" << std::endl;
                }
            }
        
            if (!crab_stomp) {
                if (registry.deadlys.has(entity_other)) {
                    std::cout << "Player collided with deadly entity\n";
                }

				for (int i = 0; i < registry.crabs.components.size(); i++) {
					Entity e = registry.crabs.entities[i];
					if (!registry.deadlys.has(e)) {
						registry.deadlys.emplace(e);
					}
				}
            }

		}
		if (registry.terrains.has(entity)) {
            if (!registry.motions.has(entity)) {
                if (registry.players.has(entity_other)) {
                    registry.players.get(entity_other).moving_platform = nullptr;
                }
            } else {
                if (registry.players.has(entity_other)) {
                    registry.players.get(entity_other).moving_platform = &registry.motions.get(entity);
                }
            }
			if (registry.motions.has(entity_other)) {
				//std::cout << "hit" << std::endl;

				Terrain& t = registry.terrains.get(entity);
				InSpace& is = registry.inspaces.get(entity_other);
				Motion& m = registry.motions.get(entity_other);

				float rightDist = std::abs(t.upLeft.x - (is.position.x + (std::abs(is.scale.x) / 2)));
				float leftDist = std::abs(t.bottomRight.x - (is.position.x - (std::abs(is.scale.x) / 2)));
				float downDist = std::abs(t.upLeft.y - (is.position.y + (std::abs(is.scale.y) / 2)));
				float upDist = std::abs(t.bottomRight.y - (is.position.y - (std::abs(is.scale.y) / 2)));

				float closest = std::min({ leftDist, rightDist, upDist, downDist });

			//	std::cout << closest << std::endl;

				if (leftDist == closest) {
					m.blockLeft = true;
				//	std::cout << "left" << std::endl;
				}
				if (rightDist == closest) {
					m.blockRight = true;
			//		std::cout << "right" << std::endl;
				}
				if (upDist == closest) {
					m.blockUp = true;
				//	std::cout << "up" << std::endl;
				}
				if (downDist == closest) {
					m.blockDown = true;
                    m.velocity.y = 0;
			//		std::cout << "down" << std::endl;
				}

				//std::cout << "hit" << std::endl;
				//if (t.bottomRight.x)

			}

		}


	}

	// Remove all collisions from this simulation step
	registry.collisions.clear();
}

// Should the game be over ?
bool WorldSystem::is_over() const {
	return bool(glfwWindowShouldClose(window));
}

// On key callback
void WorldSystem::on_key(int key, int, int action, int mod) {

	if (action == GLFW_RELEASE && key == GLFW_KEY_ESCAPE) {
		exit(0);
	}

    Motion& motion = registry.motions.get(player);
    InSpace& inSpace = registry.inspaces.get(player);
	if ((action == GLFW_REPEAT || action == GLFW_PRESS) && key == GLFW_KEY_D && !motion.blockRight) {

		/* if (registry.motions.get(player).velocity.x > -200) {
            registry.motions.get(player).velocity.x += cos(registry.motions.get(player).angle) * 10;
        } else */ 
		 if (motion.velocity.x < 200) {
            motion.velocity.x += cos(inSpace.angle) * 25;
        }
        /* if (registry.motions.get(player).velocity.y > -200) {
            registry.motions.get(player).velocity.y += sin(registry.motions.get(player).angle) * 10;
        } else if (registry.motions.get(player).velocity.y < 200) {
            registry.motions.get(player).velocity.y -= sin(registry.motions.get(player).angle) * 10;
        } */

        /* registry.motions.get(player).position.x += cos(registry.motions.get(player).angle) * 10;
        registry.motions.get(player).position.y += sin(registry.motions.get(player).angle) * 10; */
    } 
	
	if ((action == GLFW_REPEAT || action == GLFW_PRESS) && key == GLFW_KEY_A && !motion.blockLeft) {

        if (motion.velocity.x > -200) { // capped at -200 x velo
            motion.velocity.x -= cos(inSpace.angle) * 25;
        } 
		/* else if (registry.motions.get(player).velocity.x < 200) {
            registry.motions.get(player).velocity.x += cos(registry.motions.get(player).angle) * 10;
        } */
        /* if (registry.motions.get(player).velocity.y > -200) {
            registry.motions.get(player).velocity.y -= sin(registry.motions.get(player).angle) * 10;
        } else if (registry.motions.get(player).velocity.y < 200) {
            registry.motions.get(player).velocity.y += sin(registry.motions.get(player).angle) * 10;
        } */
	}

	if (action == GLFW_PRESS && key == GLFW_KEY_SPACE && !registry.players.get(player).is_jumping) {
		registry.players.get(player).is_jumping = true;
		registry.motions.get(player).velocity.y = -400;
	}
}

void WorldSystem::on_mouse_move(vec2 mouse_position) {
  //  std::cout << registry.motions.get(player).velocity.y << std::endl;

}
