
#define GL3W_IMPLEMENTATION
#include <gl3w.h>

// stlib
#include <chrono>

// internal
#include "physics_system.hpp"
#include "render_system.hpp"
#include "world_system.hpp"
#include "ai_system.hpp"
#include "animation_system.hpp"

using Clock = std::chrono::high_resolution_clock;

// Entry point
int main()
{
	// Global systems
	WorldSystem world;
	RenderSystem renderer;
	PhysicsSystem physics;
	AISystem ai;
	AnimationSystem animation;

	// Initializing window
	GLFWwindow* window = world.create_window();
	if (!window) {
		// Time to read the error message
		printf("Press any key to exit");
		getchar();
		return EXIT_FAILURE;
	}

	// initialize the main systems
	renderer.init(window);
	glfwMakeContextCurrent(window);
	glfwSwapInterval(1);
	world.init(&renderer);
	ai.init(&renderer);

	// variable timestep loop
	auto t = Clock::now();

	// Fixed time updates
	float timePassed = 0.0f;
	float fixedTime = 4;

	while (!world.is_over()) {
		// Processes system messages, if this wasn't present the window would become unresponsive
		glfwPollEvents();

		// Calculating elapsed times in milliseconds from the previous iteration
		auto now = Clock::now();
		float elapsed_ms =
			(float)(std::chrono::duration_cast<std::chrono::microseconds>(now - t)).count() / 1000;
		t = now;

		if (!isPaused) {
			timePassed += elapsed_ms;
			while (timePassed >= fixedTime) {
				world.step(fixedTime);
				ai.step(fixedTime);
				physics.step(fixedTime);
				world.updateWallSlideEmitter(fixedTime);
				world.updateFireballEmitters(fixedTime);
				world.handle_collisions();
				animation.step(fixedTime, world.still_caged);
				timePassed -= fixedTime;
			}
		}
		renderer.draw();

	}

	return EXIT_SUCCESS;
}
