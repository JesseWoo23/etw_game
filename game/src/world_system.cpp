// Header
#include "world_system.hpp"
#include "world_init.hpp"

// stlib
#include <cassert>
#include <sstream>
#include <iostream>
#include <fstream>
#include <unordered_map>
#include <cmath>

#include "physics_system.hpp"
#include "load_level.hpp"

bool isPaused = false;
bool showFPS = false;
bool isMuted = false;
const float CAMERA_OFFSET = (window_height_px / 8);
const int MAX_VOLUME = 16;
const int MAX_VOLUME_DRUMTWO = 32;

// create the underwater world
WorldSystem::WorldSystem()
{
	// Seeding rng with random device
	rng = std::default_random_engine(std::random_device()());
}

WorldSystem::~WorldSystem()
{

	// destroy music components
	if (calm_music != nullptr)
		Mix_FreeMusic(calm_music);

	if (level_music != nullptr)
		Mix_FreeMusic(level_music);

	Mix_CloseAudio();

	// Destroy all created components
	registry.clear_all_components();

	// Close the window
	glfwDestroyWindow(window);
}

// Debugging
namespace
{
	void glfw_err_cb(int error, const char *desc)
	{
		fprintf(stderr, "%d: %s", error, desc);
	}
}

// World initialization
// Note, this has a lot of OpenGL specific things, could be moved to the renderer
GLFWwindow *WorldSystem::create_window()
{
	///////////////////////////////////////
	// Initialize GLFW
	glfwSetErrorCallback(glfw_err_cb);
	if (!glfwInit())
	{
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
	if (window == nullptr)
	{
		fprintf(stderr, "Failed to glfwCreateWindow");
		return nullptr;
	}

	// Setting callbacks to member functions (that's why the redirect is needed)
	// Input is handled using GLFW, for more info see
	// http://www.glfw.org/docs/latest/input_guide.html
	glfwSetWindowUserPointer(window, this);
	auto key_redirect = [](GLFWwindow *wnd, int _0, int _1, int _2, int _3)
	{ ((WorldSystem *)glfwGetWindowUserPointer(wnd))->on_key(_0, _1, _2, _3); };
	auto cursor_pos_redirect = [](GLFWwindow *wnd, double _0, double _1)
	{ ((WorldSystem *)glfwGetWindowUserPointer(wnd))->on_mouse_move({_0, _1}); };
	glfwSetKeyCallback(window, key_redirect);
	auto mouse_button_redirect = [](GLFWwindow *wnd, int _0, int _1, int _2)
	{ ((WorldSystem *)glfwGetWindowUserPointer(wnd))->on_mouse_click(_0, _1, _2); };
	glfwSetMouseButtonCallback(window, mouse_button_redirect);
	glfwSetCursorPosCallback(window, cursor_pos_redirect);

	//////////////////////////////////////
	// Loading music and sounds with SDL
	Mix_AllocateChannels(64);
	if (SDL_Init(SDL_INIT_AUDIO) < 0)
	{
		fprintf(stderr, "Failed to initialize SDL Audio");
		return nullptr;
	}
	if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) == -1)
	{
		fprintf(stderr, "Failed to open audio device");
		return nullptr;
	}

	calm_music = Mix_LoadMUS(audio_path("Chiptune Fantasy.wav").c_str());

	if (calm_music == nullptr)
	{
		fprintf(stderr, "Failed to load music 1");
		return nullptr;
	}

	level_music = Mix_LoadMUS(audio_path("the-return-of-the-8-bit-era.wav").c_str());

	if (level_music == nullptr)
	{
		fprintf(stderr, "Failed to load music 2");
		return nullptr;
	}

	tutorial_main = Mix_LoadWAV(audio_path("tutorial_main.wav").c_str());
	level_1_main = Mix_LoadWAV(audio_path("level_1_main.wav").c_str());
	level_1_drum_main = Mix_LoadWAV(audio_path("level_1_drum_main.wav").c_str());
	level_1_drum_secondary = Mix_LoadWAV(audio_path("level_1_drum_secondary.wav").c_str());
	level_2_main = Mix_LoadWAV(audio_path("level_2_main.wav").c_str());
	level_2_drum_main = Mix_LoadWAV(audio_path("level_2_drum_main.wav").c_str());
	level_2_drum_secondary = Mix_LoadWAV(audio_path("level_2_drum_secondary.wav").c_str());

	checkSound(tutorial_main);
	checkSound(level_1_main);
	checkSound(level_1_drum_main);
	checkSound(level_1_drum_secondary);
	checkSound(level_2_main);
	checkSound(level_2_drum_main);
	checkSound(level_2_drum_secondary);
	
	chunk_coin1 = Mix_LoadWAV(audio_path("coin1.wav").c_str());
	chunk_coin2 = Mix_LoadWAV(audio_path("coin2.wav").c_str());
	chunk_coin3 = Mix_LoadWAV(audio_path("coin3.wav").c_str());
	chunk_coin4 = Mix_LoadWAV(audio_path("coin4.wav").c_str());
	chunk_coin5 = Mix_LoadWAV(audio_path("coin5.wav").c_str());
	chunk_majordeath = Mix_LoadWAV(audio_path("deathmajor.wav").c_str());
	chunk_minordeath = Mix_LoadWAV(audio_path("deathminor.wav").c_str());
	chunk_door = Mix_LoadWAV(audio_path("door.wav").c_str());
	chunk_jump = Mix_LoadWAV(audio_path("jump.wav").c_str());
	chunk_key = Mix_LoadWAV(audio_path("key.wav").c_str());
	chunk_gate = Mix_LoadWAV(audio_path("gate.wav").c_str());
	chunk_hourglass = Mix_LoadWAV(audio_path("hourglass.wav").c_str());
	chunk_jumper = Mix_LoadWAV(audio_path("jumper.wav").c_str());
	chunk_fireball = Mix_LoadWAV(audio_path("fireball.wav").c_str());
	chunk_firework = Mix_LoadWAV(audio_path("fireworks.wav").c_str());
	chunk_slime = Mix_LoadWAV(audio_path("slime.wav").c_str());
	chunk_roar = Mix_LoadWAV(audio_path("epic-dragon-roar.wav").c_str());
	chunk_cage = Mix_LoadWAV(audio_path("cage.wav").c_str());
	Mix_VolumeChunk(chunk_firework, MAX_VOLUME / 2);
	Mix_VolumeChunk(chunk_roar, MAX_VOLUME);
	Mix_VolumeChunk(chunk_cage, MAX_VOLUME);

	checkSound(chunk_coin1);
	checkSound(chunk_coin2);
	checkSound(chunk_coin3);
	checkSound(chunk_coin4);
	checkSound(chunk_coin5);
	checkSound(chunk_majordeath);
	checkSound(chunk_minordeath);
	checkSound(chunk_door);
	checkSound(chunk_jump);
	checkSound(chunk_key);
	checkSound(chunk_gate);
	checkSound(chunk_hourglass);
	checkSound(chunk_jumper);
	checkSound(chunk_fireball);
	checkSound(chunk_firework);
	checkSound(chunk_slime);
	checkSound(chunk_roar);
	checkSound(chunk_cage);
	return window;
}

void WorldSystem::checkSound(Mix_Chunk* sound) {
	if (sound == nullptr)
	{
		fprintf(stderr, "Failed to load sound effect");
	}
}

enum MUSIC {
	hallway,
	levelOne,
	levelTwo
};

static constexpr int MUSIC_CHANNEL_MAIN = 28;
static constexpr int MUSIC_CHANNEL_DRUMONE = 29;
static constexpr int MUSIC_CHANNEL_DRUMTWO = 30;

static constexpr float DRUM1_FADE_DISTANCE = 600.0f;
static constexpr float DRUM2_FADE_DISTANCE = 600.0f;
static constexpr float DRUM1_MIN_VOLUME_FACTOR = 0.5f;

// TODO: increment coin sound for cool effect
enum SOUNDS {
	coin1,
	coin2,
	coin3,
	coin4,
	coin5,
	majordeath,
	minordeath,
	door,
	jump,
	key,
	gate,
    hourglass,
    jumper,
    fireball,
	firework,
	slime,
	roar,
	cage
};

void WorldSystem::playMusic(int id) {
	Mix_AllocateChannels(std::max(MUSIC_CHANNEL_DRUMTWO+1, Mix_AllocateChannels(-1)));
	Mix_HaltMusic();
	Mix_HaltChannel(MUSIC_CHANNEL_MAIN);
	Mix_HaltChannel(MUSIC_CHANNEL_DRUMONE);
	Mix_HaltChannel(MUSIC_CHANNEL_DRUMTWO);

	Mix_Volume(MUSIC_CHANNEL_MAIN, MAX_VOLUME);
	Mix_Volume(MUSIC_CHANNEL_DRUMONE, MAX_VOLUME);
	Mix_Volume(MUSIC_CHANNEL_DRUMTWO, MAX_VOLUME);

	if (id == hallway) {
		if (tutorial_main) {
			Mix_PlayChannel(MUSIC_CHANNEL_MAIN, tutorial_main, -1);
		}
		else {
			Mix_PlayMusic(calm_music, -1);
		}
	}
	else if (id == levelOne) {
		if (level_1_main && level_1_drum_main && level_1_drum_secondary) {
			Mix_PlayChannel(MUSIC_CHANNEL_MAIN, level_1_main, -1);
			Mix_PlayChannel(MUSIC_CHANNEL_DRUMONE, level_1_drum_main, -1);
			Mix_PlayChannel(MUSIC_CHANNEL_DRUMTWO, level_1_drum_secondary, -1);
		}
		else {
			Mix_PlayMusic(level_music, -1);
		}
	}
	else if (id == levelTwo) {
		if (level_2_main && level_2_drum_main && level_2_drum_secondary) {
			Mix_PlayChannel(MUSIC_CHANNEL_MAIN, level_2_main, -1);
			Mix_PlayChannel(MUSIC_CHANNEL_DRUMONE, level_2_drum_main, -1);
			Mix_PlayChannel(MUSIC_CHANNEL_DRUMTWO, level_2_drum_secondary, -1);
		}
		else {
			Mix_PlayMusic(level_music, -1);
		}
	}
}

void WorldSystem::playSound(int id) {
	if (id == coin1) {
		Mix_PlayChannel(-1, chunk_coin1, 0);
	}
	else if (id == coin2) {
		Mix_PlayChannel(-1, chunk_coin2, 0);
	}
	else if (id == coin3) {
		Mix_PlayChannel(-1, chunk_coin3, 0);
	}
	else if (id == coin4) {
		Mix_PlayChannel(-1, chunk_coin4, 0);
	}
	else if (id == coin5) {
		Mix_PlayChannel(-1, chunk_coin5, 0);
	}
	else if (id == majordeath) {
		Mix_PlayChannel(-1, chunk_majordeath, 0);
	}
	else if (id == minordeath) {
		Mix_PlayChannel(-1, chunk_minordeath, 0);
	}
	else if (id == door) {
		Mix_PlayChannel(-1, chunk_door, 0);
	}
	else if (id == jump) {
		Mix_PlayChannel(-1, chunk_jump, 0);
	}
	else if (id == key) {
		Mix_PlayChannel(-1, chunk_key, 0);
	}
	else if (id == gate) {
		Mix_PlayChannel(-1, chunk_gate, 0);
	}
    else if (id == hourglass) {
		Mix_PlayChannel(-1, chunk_hourglass, 0);
	}
    else if (id == jumper) {
		Mix_PlayChannel(-1, chunk_jumper, 0);
	}
    else if (id == fireball) {
		Mix_PlayChannel(-1, chunk_fireball, 0);
	}
	else if (id == firework) {
		Mix_PlayChannel(-1, chunk_firework, 0);
	}
	else if (id == slime) {
		Mix_PlayChannel(-1, chunk_slime, 0);
	}
	else if (id == roar) {
		Mix_PlayChannel(-1, chunk_roar, 0);
	}
	else if (id == cage) {
		Mix_PlayChannel(-1, chunk_cage, 0);
	}
}

// Volume from 0-128
void setVolume(int volume) {
	Mix_VolumeMusic(volume);
	Mix_Volume(MUSIC_CHANNEL_MAIN, volume);
	Mix_Volume(MUSIC_CHANNEL_DRUMONE, volume);
	Mix_Volume(MUSIC_CHANNEL_DRUMTWO, volume);
}

void modulateVolume() {
	// set the volumes of the DRUMONE and DRMTWO channels based on distance of the death pit to the player
	if (isMuted) {
		return;
	}
	if (registry.players.entities.empty() || registry.deathPits.entities.empty()) {
        return;
    }
	float player_y = registry.inspaces.get(registry.players.entities[0]).position.y;
    float pit_y = registry.inspaces.get(registry.deathPits.entities[0]).position.y;

	float distance = std::fabs(pit_y - player_y) - 300;

    float t1 = 1.0f - (distance / DRUM1_FADE_DISTANCE);
    if (t1 < 0.0f) t1 = 0.0f;
    if (t1 > 1.0f) t1 = 1.0f;
    float drum1_factor = DRUM1_MIN_VOLUME_FACTOR + t1 * (1.0f - DRUM1_MIN_VOLUME_FACTOR);

    float t2 = 1.0f - (distance / DRUM2_FADE_DISTANCE);
    if (t2 < 0.0f) t2 = 0.0f;
    if (t2 > 1.0f) t2 = 1.0f;
    float drum2_factor = t2;

    int drum1_vol = std::min<int>(MAX_VOLUME, std::max<int>(0, int(std::round(MAX_VOLUME * drum1_factor))));
    int drum2_vol = std::min<int>(MAX_VOLUME_DRUMTWO, std::max<int>(0, int(std::round(MAX_VOLUME_DRUMTWO * drum2_factor))));

    Mix_Volume(MUSIC_CHANNEL_DRUMONE, drum1_vol);
    Mix_Volume(MUSIC_CHANNEL_DRUMTWO, drum2_vol);
}

void WorldSystem::init(RenderSystem *renderer_arg)
{
	this->renderer = renderer_arg;
	// Playing background music indefinitely
	//fprintf(stderr, "Loaded music\n");

	setVolume(MAX_VOLUME);
	
	title_screen = createTitleScreen(renderer, vec2(window_width_px / 2.0f, window_height_px / 2.0f));
    showing_title = true;
	playMusic(hallway);
}

// Update our game world
/*
TODO:
REMOVE MAGIC NUMBERS
- 1000ms death timer
- zoom timer
- zoom amount
- camera offset
- player respawn position
- death color

ENCAPSULATE STUFF
- color shift
- camera zoom
- respawn
*/
bool WorldSystem::step(float elapsed_ms_since_last_update)
{
	// Remove debug info from the last step
	while (registry.debugComponents.entities.size() > 0)
		registry.remove_all_components_of(registry.debugComponents.entities.back());

	if (registry.players.entities.size() > 0) {
		InSpace& is = registry.inspaces.get(registry.players.entities[0]);
		if (is.position.y > window_height_px + 300 ||
			is.position.x > window_width_px + 100 ||
			is.position.x < -100) {
			major_death(registry.players.entities[0]);
		}
	}

	// std::cout << registry.inspaces.get(registry.crabs.entities[0]).position.y << std::endl;
	stepDoors(elapsed_ms_since_last_update);
	stepRockets(elapsed_ms_since_last_update);
	stepIframes(elapsed_ms_since_last_update);
	stepParticleEmitters(elapsed_ms_since_last_update);
	stepParticles(elapsed_ms_since_last_update);
	stepTurtles(elapsed_ms_since_last_update);
	
	for (Entity entity : registry.deathtimers.entities)
	{
		DeathTimer& counter = registry.deathtimers.get(entity);
		counter.counter_ms -= elapsed_ms_since_last_update;

		if (counter.counter_ms > 0)
		{
			if (registry.colors.has(entity))
			{
				vec3& color = registry.colors.get(entity);
				float t = counter.counter_ms / 500.0f;

				// LERP
				float col = 1.0f + (t * -1);
				color = { 1.0f, 1 - col, 1 - col };
			}

			// zooming in
			if (registry.camera.has(camera))
			{
				Camera& cam = registry.camera.get(camera);

				float zoom_duration = 300.f;
				float death_duration = 1000.f;

				float time_remaining = counter.counter_ms;
				float zoom_remaining = time_remaining - (death_duration - zoom_duration);

				if (zoom_remaining > 0)
				{
					float progress = 1.0f - (zoom_remaining / zoom_duration);
					float eased_progress = 1.0f - (1.0f - progress) * (1.0f - progress);

					cam.zoom = 1.0f + eased_progress * 0.05f;
				}
				else
				{
					cam.zoom = 1.05f;
				}
			}
		}

		if (counter.counter_ms < 0)
		{
			if (registry.players.entities.size() > 0)
			{
				Entity e = registry.players.entities[0];
				InSpace& is = registry.inspaces.get(e);
				Camera& cam = registry.camera.get(camera);

				// Hard-coded respawn point for now
				is.position = respawn_point;
				registry.deathtimers.remove(e);
				vec3& color = registry.colors.get(entity);
				color = { 1.0f, 1.0f, 1.0f };

				// hard-coded zoom timer again
				cam.zoom_timer_ms = 300.f;
				cam.zoom = 1.05f;
			}
			Player& p = registry.players.get(entity);
			p.is_dead = false;

			if (p.is_major_dead)
			{
				p.is_major_dead = false;
				visited_levels.erase(current_level);
				switch_level(current_level);

				return true;
			}
		}
	}

	// zooming out
	if (registry.players.entities.size() > 0)
	{
		Camera& cam = registry.camera.get(camera);
		if (cam.zoom_timer_ms > 0.0f)
		{
			cam.zoom_timer_ms -= elapsed_ms_since_last_update;

			if (registry.camera.size() > 0)
			{
				Camera& cam = registry.camera.get(camera);
				float t = cam.zoom_timer_ms / 300.0f;

				float eased_t = t * t;
				cam.zoom = 1.0f + eased_t * 0.05f;
			}

			if (cam.zoom_timer_ms <= 0.0f)
			{
				cam.zoom_timer_ms = 0.0f;
				if (registry.camera.size() > 0)
				{
					registry.camera.get(camera).zoom = 1.0f;
				}
			}
		}
	}

	update_camera(elapsed_ms_since_last_update);

	// Backgrounds
	for (Entity e : registry.backgrounds.entities) {
		InSpace& background = registry.inspaces.get(e);
		InSpace& player_space = registry.inspaces.get(player);

		float parallax_factor = registry.backgrounds.get(e).parallax;

		background.position.y = player_space.position.y * parallax_factor;
	}

	for (Entity e : registry.levelDoors.entities) {
		LevelDoor& ld = registry.levelDoors.get(e);

		if (ld.open) {
			ld.wait -= elapsed_ms_since_last_update;

			if (registry.players.entities.size() > 0) {
				Player& p = registry.players.components[0];
				p.is_moving_left = false;
				p.is_moving_right = false;

				InSpace& is = registry.inspaces.get(registry.players.entities[0]);
				InSpace& dis = registry.inspaces.get(e);

				if (is.position.x > dis.position.x) {
					is.position.x -= 0.25;
				}
				if (is.position.x < dis.position.x) {
					is.position.x += 0.25;
				}
			}

			if (ld.wait <= 0.0f) {
				switch_level(ld.next_level);
				break;
			}
		}

	}

	// Update game timer
	if (timer_running && !isPaused) {
		total_game_time_ms += elapsed_ms_since_last_update;
	}

	if (current_level == 0) {
		tutorialText();
	}

	if (current_level == -1 || current_level == -3 || current_level == -4 || current_level == -5 || current_level == -6 || current_level == -1000) {
		if (agrade) {

			if (current_level != 1000 && registry.bakedtexts.has(gradeText)) {
				auto& text = registry.bakedtexts.get(gradeText);

				rainbow += 0.02f;
				if (rainbow > 6.283f) {
					rainbow -= 6.283f;
				}

				text.color.x = 0.5f + 0.5f * sin(rainbow + 0.0f);
				text.color.y = 0.5f + 0.5f * sin(rainbow + 2.094f);
				text.color.z = 0.5f + 0.5f * sin(rainbow + 4.188f);
			}

			if (fireworks > 100) {
				playSound(SOUNDS::firework);
				fireworks -= elapsed_ms_since_last_update;
			}
		}
	}

	for (Entity e : registry.players.entities) {
		if (registry.deathPits.entities.size() > 0) {
			Player& p = registry.players.get(e);
			InSpace& ism = registry.inspaces.get(e);
			InSpace& isdp = registry.inspaces.get(registry.deathPits.entities[0]);


			float distToPit = isdp.position.y - (window_height_px/2) - ism.position.y;

			float factor = 1.f - (distToPit / 30.f);

			if (factor < 0.f) factor = 0.f;
			if (factor > 1.f) factor = 1.f;

			p.deathProximity = factor * 0.35;

		}
	}

	modulateVolume();

	return true;
}

void WorldSystem::stepParticleEmitters(float elapsed_ms_since_last_update) {
	for (Entity e : registry.particleEmitters.entities) {
		ParticleEmitter& pe = registry.particleEmitters.get(e);

		if (pe.lifespan != 9999999.f) {
			pe.lifespan -= elapsed_ms_since_last_update;
		}

		if (pe.lifespan <= 0) {
			registry.remove_all_components_of(e);
			//std::cout << "PE: " << e << " despawned" << std::endl;
			continue;
		}
		
		pe.accum += pe.rate * elapsed_ms_since_last_update / 1000.f;

		int count = (int) floor(pe.accum);
		pe.accum -= count;

		std::uniform_real_distribution<float> angleDist(0.0f, 2.0f * 3.1415);
		std::uniform_real_distribution<float> radiusDist(0.0f, 1.0f);

		for (int i = 0; i < count; i++) {
			float theta = angleDist(rng);
			float r = pe.radius * std::sqrt(radiusDist(rng));

			float x = pe.position.x + r * std::cos(theta);
			float y = pe.position.y + r * std::sin(theta);

			if (pe.fromPoint && pe.spread) {
				vec2 dir = normalize(vec2(x, y) - pe.position);
				vec2 velocity = pe.pvelocity + dir * pe.spreadPower;
				createParticle(renderer, pe.position, velocity, pe.pcolour, pe.plifespan, pe.psize);
			}
			else if (pe.fromPoint && !pe.spread) {
				createParticle(renderer, pe.position, pe.pvelocity, pe.pcolour, pe.plifespan, pe.psize);
			}
			else if (!pe.fromPoint && pe.spread) {
				vec2 dir = normalize(vec2(x, y) - pe.position);
				vec2 velocity = pe.pvelocity + dir * pe.spreadPower;
				createParticle(renderer, { x, y }, velocity, pe.pcolour, pe.plifespan, pe.psize);
			} 
			else if (!pe.fromPoint && !pe.spread) {
				createParticle(renderer, { x, y }, pe.pvelocity, pe.pcolour, pe.plifespan, pe.psize);
			}
		}

	}
}

void WorldSystem::stepParticles(float elapsed_ms_since_last_update) {

	std::uniform_real_distribution<float> jitter(-0.5f, 0.5f);

	for (Entity e : registry.particles.entities) {
		Particle& p = registry.particles.get(e);
		
		//std::cout << "test" << std::endl

		p.lifespan -= elapsed_ms_since_last_update;

		if (p.lifespan <= 0) {
			registry.remove_all_components_of(e);
			//std::cout << "P: " << e << " despawned" << std::endl;
			continue;
		}
		p.velocity.x += jitter(rng);
		p.velocity.y += jitter(rng);

		p.position += p.velocity * (elapsed_ms_since_last_update / 1000.0f);

	}
	
}

void WorldSystem::stepRockets(float elapsed_ms_since_last_update) {
	for (Entity entity : registry.rockets.entities) {
		Rocket& rocket = registry.rockets.get(entity);
		InSpace& inspace = registry.inspaces.get(entity);
		Motion& motion = registry.motions.get(entity);

		if (!rocket.moving) {
			motion.velocity.y = 0;
		}

		// std::cout << "START " << inspace.position.y << "a " << rocket.acceleration * (elapsed_ms_since_last_update / 1000.f) << std::endl;
		if (motion.velocity.y < 0 && rocket.moving) {
			//std::cout << inspace.position.y << std::endl;
			if (inspace.position.y <= rocket.end_y) {
				Entity& player_entity = registry.players.entities[0];
				Player& player = registry.players.get(player_entity);
				InSpace& player_inspace = registry.inspaces.get(player_entity);
				if (player.is_rocket_platform) {
					Motion& player_motion = registry.motions.get(player_entity);
					player_motion.velocity.y = rocket.final_speed;
				}
				inspace.position.y = rocket.end_y;
				motion.velocity.y = rocket.down_speed;
			}
			else {
				motion.velocity.y -= rocket.acceleration * (elapsed_ms_since_last_update / 1000.f);
			}
		}
		else if (motion.velocity.y > 0 && inspace.position.y >= rocket.start_y && rocket.moving) {
			rocket.moving = false;
			motion.velocity.y = 0;
			inspace.position.y = rocket.start_y;
		}
	}
}

void WorldSystem::stepDoors(float elapsed_ms_since_last_update) {
    for (Entity entity : registry.buttons.entities) {
        ButtonComponent &button = registry.buttons.get(entity);
        for (Entity entityD : registry.doors.entities) {

            if (registry.doors.get(entityD).button_id == button.id) {

                Door &door = registry.doors.get(entityD);

                Terrain& terrain = registry.terrains.get(entityD);

				Motion& motion = registry.motions.get(entityD);

                if (button.is_pressed) {
                    if ((terrain.bottomRight.y - terrain.upLeft.y) > 0) {
                        InSpace& inspace = registry.inspaces.get(entityD);
                        float door_remove = door.open_speed * (elapsed_ms_since_last_update / 1000.f);
                        if (((terrain.bottomRight.y - terrain.upLeft.y) - door_remove) <= 0) {
							motion.velocity = { 0, 0 };
                            inspace.scale.y = 0;
                            inspace.position.y = terrain.bottomRight.y;
                        } else {
                            motion.velocity = {0, door.open_speed};
                            terrain.upLeft.y += door_remove;
                            inspace.scale.y -= door_remove;
                            inspace.position.y += door_remove / 2.0f;
                        }
                    }
                } else {
                    if ((terrain.upLeft.y - door.offset) > 0) {
                        InSpace& inspace = registry.inspaces.get(entityD);
                         float door_remove = door.close_speed * (elapsed_ms_since_last_update / 1000.f);
						 if (((terrain.upLeft.y - door.offset) - door_remove) <= 0) {
							 motion.velocity = { 0, 0 };
							 terrain.upLeft.y = door.offset;
							 inspace.scale.y = door.length;
							 inspace.position.y = door.midY;
							 if (registry.renderRequests.has(entity)) {
								 registry.renderRequests.get(entity).used_texture = TEXTURE_ASSET_ID::BUTTON_UP;
							 }
                        } else {
                            motion.velocity = {0, -door.close_speed};  
                            terrain.upLeft.y -= door_remove;
                            inspace.scale.y += door_remove;
                            inspace.position.y -= door_remove / 2.0f;
                        }
                    }
                }

                break;
            }
        }
    }
}

void WorldSystem::stepIframes(float elapsed_ms_since_last_update) {
	for (Entity entity : registry.players.entities)
	{
		Player& player = registry.players.get(entity);

		// Handle knockback timer
		if (player.is_knockback)
		{
			player.knockback_timer_ms -= elapsed_ms_since_last_update;

			if (player.knockback_timer_ms <= 0.0f)
			{
				player.is_knockback = false;
				player.knockback_timer_ms = 0.0f;
			}
		}

		if (player.is_invincible)
		{
			player.invincibility_timer_ms -= elapsed_ms_since_last_update;

			// Visual blinking effect during i-frames
			if (registry.colors.has(entity))
			{
				vec3& color = registry.colors.get(entity);
				float blink_frequency = 200.0f;
				float time_in_cycle = fmod(player.invincibility_timer_ms, blink_frequency);
				bool is_visible = time_in_cycle < blink_frequency / 2.0f;

				if (is_visible)
				{
					color = {1.0f, 1.0f, 1.0f};
				}
				else
				{
					color = {0, 1.0f, 1.0f};
				}

			}

			//if (player.invincibility_timer_ms <= 1000.0f) {
			//	Motion& m = registry.motions.get(entity);

			//	if ((m.blockLeft || m.blockRight || m.blockUp) && !player.is_major_dead) {
			//		registry.inspaces.get(entity).position.y -= 5;
			//	}
			//}

			if (player.invincibility_timer_ms <= 0.0f)
			{
				player.is_invincible = false;
				player.invincibility_timer_ms = 0.0f;
                set_player_color(player, entity);
			}
		}
	}
}

void WorldSystem::stepTurtles(float elapsed_ms_since_last_update) {
	for (Entity entity : registry.turtles.entities) {
		Turtle& turtle = registry.turtles.get(entity);
		Motion& turtle_m = registry.motions.get(entity);

		if (turtle_m.velocity.x == 0) 
		{
			turtle_m.velocity.x = turtle.blocked_direction * -80.f;	
		}
		
		// Update state timer
		turtle.state_timer_ms -= elapsed_ms_since_last_update;
		
		// Check if it's time to switch states
		if (turtle.state_timer_ms <= 0.0f) {
			turtle.is_dangerous = !turtle.is_dangerous;
			
			// New timer based off state
			if (turtle.is_dangerous) {
				turtle.state_timer_ms = turtle.danger_duration_ms;
				
				// Switch to dangerous sprite
				if (registry.renderRequests.has(entity)) {
					registry.renderRequests.get(entity).used_texture = TEXTURE_ASSET_ID::TURTLE_DANGEROUS_1;
				}
				if (registry.animations.has(entity)) {
					registry.animations.get(entity).frames = { TEXTURE_ASSET_ID::TURTLE_DANGEROUS_1,
															   TEXTURE_ASSET_ID::TURTLE_DANGEROUS_2,
															   TEXTURE_ASSET_ID::TURTLE_DANGEROUS_3 };
				}
				
			} else {
				turtle.state_timer_ms = turtle.safe_duration_ms;
				
				// Switch to safe sprite
				if (registry.renderRequests.has(entity)) {
					registry.renderRequests.get(entity).used_texture = TEXTURE_ASSET_ID::TURTLE_SAFE_1;
				}
				if (registry.animations.has(entity)) {
					registry.animations.get(entity).frames = { TEXTURE_ASSET_ID::TURTLE_SAFE_1,
															   TEXTURE_ASSET_ID::TURTLE_SAFE_2,
															   TEXTURE_ASSET_ID::TURTLE_SAFE_3 };
				}
				
			}
		}
	}
}

// Reset the world state to its initial state
/*
TODO: encapsulate level generation
*/
void WorldSystem::restart_game() {
	// Debugging for memory/component leaks
	registry.list_all_components();
	printf("Restarting\n");

	// Debugging for memory/component leaks
	registry.list_all_components();

	score_text = createText("Score: 0", 1.0f, glm::vec2(25.0f, 25.0f), glm::vec3(1.0f, 1.0f, 1.0f));
	fps_text = createText("FPS: 0", 1.0f, glm::vec2(5.0f, window_height_px - 25.0f), glm::vec3(0.0f, 1.0f, 0.3f));
	pause_text = createText("ESC", 0.7f, glm::vec2(window_width_px - 43, window_height_px - 95), glm::vec3(1.0f, 1.0f, 1.0f));

	// Background
	createBackground(renderer, 0.25, 1.0, window_height_px * 8, window_width_px);

	// hard-coding camera's X-position for now
	camera = createCamera(vec2(640, 350), 1.f);

	// pause
	pause_screen = createPauseScreen(renderer,
		vec2(window_width_px / 2, window_height_px / 2));

	//Player
	//player = createPlayer(renderer, vec2(800, -570));
	//player = createPlayer(renderer, vec2(100, -1800));
	//player = createPlayer(renderer, vec2(500, -500));
	//player = createPlayer(renderer, vec2(100, -1250));
	player = createPlayer(renderer, vec2(100, 700));

	loadLevel(this, renderer, 0, levels_path("tutorial.json"));

    InSpace player_space = registry.inspaces.get(player);
    createCage(renderer, player_space.position);
	current_level = 0;

	//switch_level(0);
	//current_level = 0;

	// Start the game timer
	total_game_time_ms = 0.0f;
	timer_running = true;

	//createRocket(renderer, { 200,  700}, 600, 100, 50, 50);

	// Mark level 0 as visited and trigger camera pan on first game start
	bool is_first_visit = (visited_levels.find(0) == visited_levels.end());
	if (is_first_visit) {
		visited_levels.insert(0);

		if (registry.inspaces.has(player)) {
			InSpace& player_space = registry.inspaces.get(player);

			// Calculate camera target position (where it normally follows the player)
			vec2 target_camera_pos = vec2(640, 750 - CAMERA_OFFSET);

			// Start camera at the top of the level
			vec2 start_camera_pos = vec2(640, 300); // Top of level (above visible area)

			// Trigger the pan animation
			start_camera_pan(start_camera_pos, target_camera_pos, 3000.f);
		}
	}
}

void WorldSystem::switch_level(int level_number) {
    // switch to level number
    // reset game state
    /* restart_game(); */

	// dont reset background or camera, player can be reset into specific positions

	registry.clear_level_components();

	std::cout << "Cleared level components" << std::endl;

	registry.list_all_components();
	checkpoint_id = 0;
    //still_caged = true;
	//Player
	/* createBackground(renderer);

	// hard-coding camera's X-position for now
	camera = createCamera(vec2(640, 350), 1.f); */

	//Player
	if (level_number == -1000) {
		createBlueSkyBackground(renderer, 0.5, 1, window_height_px * 12, window_width_px);
	} else {
		createBackground(renderer, 0.5, 1, window_height_px * 12, window_width_px);
	}
	
	player = createPlayer(renderer, vec2(100, 570));
	//player = createPlayer(renderer, vec2(150, -200));
	//player = createPlayer(renderer, vec2(100, -1570));
	//player = createPlayer(renderer, vec2(500, -500));
	//player = createPlayer(renderer, vec2(850, -950));
	float pit_y = 610 + 2 * window_height_px;
	//camera = createCamera(vec2(640, 350), 1.f);
	pause_screen = createPauseScreen(renderer,
			vec2(window_width_px / 2, window_height_px / 2));

	agrade = false;

	// Check if this is the first visit to this level
	vec2 start, target;
	bool is_first_visit = (visited_levels.find(level_number) == visited_levels.end());
	visited_levels.insert(level_number);
    InSpace& player_space = registry.inspaces.get(player);

	switch (level_number) {
		case 1:
            createTerrain(renderer, { 0, 670 }, { 1280, 1000 });
            createTerrain(renderer, { 0, -100 }, { 50, 670 });
            createTerrain(renderer, { 1230, -100 }, { 1280, 670 });
            createTerrain(renderer, { 0, -500 }, { 1280, -100 });
            std::cout << "Created terrain" << std::endl;
        
            // Crab Pen
            createAggroCrab(renderer, vec2(600, 645));
            std::cout << "Created aggro crab" << std::endl;

            // Locked gate and key
            //createKey(renderer, vec2(125, 150), 1, vec3(1.f, 0.84f, 0.f));
            //createGate(renderer, vec2(1100, 500), vec2(1125, 670), 1, vec3(1.f, 0.84f, 0.f));
            createTerrain(renderer, { 1000, 475 }, { 1230, 500 });

            std::cout << "Created terrain" << std::endl;
            // Platforming section
            createTerrain(renderer, { 1000, 225 }, { 1025, 350 });
            createTerrain(renderer, { 800, 200 }, { 1025, 225 });
            createTerrain(renderer, { 425, 200 }, { 575, 225 });
            createTerrain(renderer, { 50, 200 }, { 200, 225 });

            std::cout << "Created terrain" << std::endl;
            // Level Door
            createLevelDoor(renderer, vec2(900, 150), vec3(0.5f, 0.5f, 0.5f), 2, 2);
            createLevelDoor(renderer, vec2(1000, 600), vec3(0.f, 0.f, 0.f), 1, 4);

            std::cout << "Created level door" << std::endl;
            // Button and Door
            createButton(renderer, vec2(250, 657), 1, vec3(0.f, 0.84f, 0.f));
            createDoor(renderer, vec2(700, 500), vec2(725, 670), 1, vec3(0.f, 0.84f, 0.f), 500, 40);
            createTerrain(renderer, { 750, 400 }, { 775, 670 });

            std::cout << "Created terrain" << std::endl;
            registry.list_all_components();

            start = vec2(640, -100);
			current_level = 1;
            break;
		case 2: {
			playMusic(levelOne);
			coins = 0;
			score = 0;
			
			loadLevel(this, renderer, 2, levels_path("level_1.json"));
			createDeathPit(renderer, pit_y, -30);

			//createItem(renderer, { 100, 500 }, ItemType::HOURGLASS);

			start = vec2(640, -1600);

			Text& text = registry.texts.get(score_text);
			text.content = "Score: " + std::to_string(score);
			current_level = 2;
			break;
		}
		case 3: {
			playMusic(levelOne);
			coins = 0;
			score = 0;
			
			loadLevel(this, renderer, 2, levels_path("level_2.json"));
			createDeathPit(renderer, pit_y, -20);
			start = vec2(640, -2400);

			Text& text = registry.texts.get(score_text);
			text.content = "Score: " + std::to_string(score);
			current_level = 3;
			break;
		}
		case 4: {
			playMusic(levelOne);
			coins = 0;
			score = 0;
			
			loadLevel(this, renderer, 3, levels_path("level_3.json"));
			createDeathPit(renderer, pit_y, -32);
			start = vec2(640, -2400);
			Text& text = registry.texts.get(score_text);
			text.content = "Score: " + std::to_string(score);
			current_level = 4;
			break;
		}
		case 5: {
			playMusic(levelTwo);
			coins = 0;
			score = 0;
			loadLevel(this, renderer, 4, levels_path("level_4.json"));
			createDeathPit(renderer, pit_y, -18);
			start = vec2(640, -2400);
			Text& text = registry.texts.get(score_text);
			text.content = "Score: " + std::to_string(score);
			current_level = 5;
			break;
		}
		case 6: {
			playMusic(levelTwo);
			coins = 0;
			score = 0;
			loadLevel(this, renderer, 5, levels_path("level_5.json"));
			createDeathPit(renderer, pit_y, -20);
			start = vec2(640, -2400);
			//registry.inspaces.get(player).position = {100, 300};
			//registry.inspaces.get(player).position = {675, -300};
			//registry.inspaces.get(player).position = {825, -1725};
			Text& text = registry.texts.get(score_text);
			text.content = "Score: " + std::to_string(score);
			current_level = 6;
			break;
		}
		case 0:
			playMusic(hallway);
			loadLevel(this, renderer, 0, levels_path("tutorial.json"));
            
			registry.inspaces.get(player).position = {100, 700};

            createCage(renderer, player_space.position);
            start = vec2(640, 100);
			//createItem(renderer, vec2(500, 200), JUMPER);
			current_level = 0;
			break;
        case -1: { // level 1 to 2 hallway
			playMusic(hallway);

            start = vec2(640, -100);
			current_level = -1;

			loadHallway(this, renderer, 2, -499);
            break;
        }
		case -2: { // mechanic room
			playMusic(hallway);
			coins = 0;
			score = 0;
			loadLevel(this, renderer, -2, levels_path("tech_demo.json"));
			Text& text = registry.texts.get(score_text);
			text.content = "Score: " + std::to_string(score);
            start = vec2(640, -100);
			current_level = -2;
			break;
		}
		case -3: { // level 2 to 3 hallway
			playMusic(hallway);
			start = vec2(640, -100);
			current_level = -3;
			loadHallway(this, renderer, 3, -498);
			break;
		}
		case -4: { // level 3 to 4 hallway
			playMusic(hallway);
			start = vec2(640, -100);
			current_level = -4;
			loadHallway(this, renderer, 4, -497); 
			break;
		}
		case -5: { // level 4 to 5 hallway
			playMusic(hallway);
			start = vec2(640, -100);
			current_level = -5;
			loadHallway(this, renderer, 5, -496);
			//loadHallway(this, renderer, 5, -1000); // TO FINAL GRADE ROOM
			break;
		}
		case -6: { // level 5 to final grade room hallway
			playMusic(hallway);
			start = vec2(640, -100);
			current_level = -6;
			loadHallway(this, renderer, 6, -1000);
			break;
		}
		case -500: { // tutorial hall 1
			playMusic(hallway);
			loadLevel(this, renderer, -500, levels_path("tutorial_hall_1.json"));
			registry.inspaces.get(player).position = { 100, 750 };
			start = vec2(640, -100);
			current_level = -500;
			break;
		}
		case -499: { // tutorial hall 2
			playMusic(hallway);
			total_score += score;
			score = 0;
			loadLevel(this, renderer, -499, levels_path("tutorial_hall_2.json"));
			registry.inspaces.get(player).position = { 100, 750 };
			start = vec2(640, -100);
			current_level = -499;
			break;
		}
		case -498: { // tutorial hall 3
			playMusic(hallway);
			total_score += score;
			score = 0;
			loadLevel(this, renderer, -498, levels_path("tutorial_hall_3.json"));
			registry.inspaces.get(player).position = { 100, 750 };
			start = vec2(640, -100);
			current_level = -498;
			break;
		}
		case -497: { // tutorial hall 4
			playMusic(hallway);
			total_score += score;
			score = 0;
			loadLevel(this, renderer, -498, levels_path("tutorial_hall_4.json"));
			registry.inspaces.get(player).position = { 100, 750 };
			start = vec2(640, -100);

			//createBat(renderer, { 600, 500 }, { 800, 500 }, { 700, 600 });

			current_level = -497;
			break;
		}
		case -496: { // tutorial hall 5
			playMusic(hallway);
			total_score += score;
			score = 0;
			loadLevel(this, renderer, -496, levels_path("tutorial_hall_5.json"));
			start = vec2(640, -100);
			registry.inspaces.get(player).position = { 100, 750 };
			current_level = -496;
			break;
		}
		case -1000: { // final grade room
			playMusic(hallway);
			total_score += score;
			score = 0;
			timer_running = false;
			loadFinalGradeRoom(this, renderer);
			start = vec2(640, -100);
			current_level = -1000;
			break;
		}
		case -1001: {
			glfwSetWindowShouldClose(window, GLFW_TRUE);
			return;
		}
		case -1002: {
			// Return to title screen - full reset
			total_score = 0;
			score = 0;
			timer_running = false;
			total_game_time_ms = 0;
			visited_levels.clear();
			fireworks = 0;

			switch_level(0);
			return;
		}
	}


	// Start camera pan-down animation on first visit
	if (is_first_visit && registry.inspaces.has(player)) {
		InSpace &player_space = registry.inspaces.get(player);
		target = vec2(640, player_space.position.y - CAMERA_OFFSET);
		Camera &cam = registry.camera.get(camera);
		cam.shown_pit = false;
    	cam.returned_from_pit = false;
		cam.pending_pan = 0;
		start_camera_pan(start, target, 3000.f);
		std::cout << "Starting camera pan-down animation for level " << level_number << std::endl;
	}
}

// Compute collisions between entities
void WorldSystem::handle_collisions()
{
	// Reset player door status at the beginning of each collision check
	if (registry.players.entities.size() > 0) {
		Player &player = registry.players.get(registry.players.entities[0]);
		player.on_door = false;
		player.door_id = -1;
	}
    bool still_caged_temp = false;

  std::unordered_map<int, Entity> pressed_buttons;
  for (Entity entity : registry.buttons.entities) {
      ButtonComponent &button = registry.buttons.get(entity);
      if (button.is_pressed) {
          pressed_buttons.insert({(int) entity, entity});
      }
  }
	// Loop over all collisions detected by the physics system
	auto &collisionsRegistry = registry.collisions;
	for (uint i = 0; i < collisionsRegistry.components.size(); i++)
	{
		// The entity and its collider
		Entity entity = collisionsRegistry.entities[i];
		Entity entity_other = collisionsRegistry.components[i].other;

        if (registry.cages.has(entity_other) && registry.players.has(entity)) {
            Motion& motion_c = registry.motions.get(entity_other);
            still_caged_temp = true;
        }
        if (registry.fireProj.has(entity_other)) {
            if (registry.crabs.has(entity) || registry.bats.has(entity) || registry.golems.has(entity) || registry.peashooters.has(entity)) {
                Motion& motion_e = registry.motions.get(entity);
                motion_e.stunned = 3000;
				InSpace& fbSpace = registry.inspaces.get(entity_other);

				createParticleEmitter(renderer, fbSpace.position, 100, 200, 300, true, true, 150, { 0, 0 }, { 1.f, 0.3f, 1.f, 1.f }, 350.0f, 4);

				if (registry.peashooters.has(entity)) {
					Animation& a = registry.animations.get(entity);
					a.frames = { TEXTURE_ASSET_ID::PEASHOOTER_S_1, TEXTURE_ASSET_ID::PEASHOOTER_S_2 };
					//a.frame_duration_ms = 250;
				}

				if (registry.aggros.has(entity) && registry.crabs.has(entity)) {
					Animation& a = registry.animations.get(entity);
					a.frames = { TEXTURE_ASSET_ID::ACRAB_S_1, TEXTURE_ASSET_ID::ACRAB_S_2 };
					//a.frame_duration_ms = 250;
				}

				if (!registry.aggros.has(entity) && registry.crabs.has(entity)) {
					Animation& a = registry.animations.get(entity);
					a.frames = { TEXTURE_ASSET_ID::CRAB_S_1, TEXTURE_ASSET_ID::CRAB_S_2 };
					//a.frame_duration_ms = 250;
				}

				if (registry.bats.has(entity)) {
					Animation& a = registry.animations.get(entity);
					a.frames = { TEXTURE_ASSET_ID::BAT_S_1, TEXTURE_ASSET_ID::BAT_S_2 };
					//a.frame_duration_ms = 250;
				}

				//std::uniform_real_distribution<float> angleDist(0.f, 2.f * 3.14159f);
				//std::uniform_real_distribution<float> speedDist(80.f, 200.f);

				//for (int n = 0; n < 30; n++) {
				//	float th = angleDist(rng);
				//	float sp = speedDist(rng);

				//	vec2 vel = { cos(th) * sp, sin(th) * sp };

				//	createParticle(
				//		renderer,
				//		fbSpace.position,            
				//		vel,                           
				//		{1.f, 0.3f, 1.f, 1.f},         
				//		350.f,                         
				//		4.f                           
				//	);
    //			}
                registry.remove_all_components_of(entity_other);
            } else if (registry.terrains.has(entity)) {
				InSpace& fbSpace = registry.inspaces.get(entity_other);

				createParticleEmitter(renderer, fbSpace.position, 100, 200, 300, true, true, 150, { 0, 0 }, { 1.f, 0.3f, 1.f, 1.f }, 350.0f, 4);

				//std::uniform_real_distribution<float> angledist(0.f, 2.f * 3.14159f);
				//std::uniform_real_distribution<float> speeddist(80.f, 200.f);

				//for (int n = 0; n < 30; n++) {
				//	float th = angledist(rng);
				//	float sp = speeddist(rng);

				//	vec2 vel = { cos(th) * sp, sin(th) * sp };

				//	createParticle(
				//		renderer,
				//		fbSpace.position,            
				//		vel,                           
				//		{1.f, 0.3f, 1.f, 1.f},         
				//		350.f,                         
				//		4.f                           
				//	);
    //			}
				registry.remove_all_components_of(entity_other);
            }
        }
        if (
            registry.buttons.has(entity) &&
            (registry.players.has(entity_other) || registry.crabs.has(entity_other) || registry.golems.has(entity_other))
        ) {
            if (!pressed_buttons.count(entity)) {
                registry.buttons.get(entity).is_pressed = true;
				if (registry.renderRequests.has(entity)) {
					registry.renderRequests.get(entity).used_texture = TEXTURE_ASSET_ID::BUTTON_DOWN;
				}
            }
            pressed_buttons.erase(entity);
        }
		if (registry.terrains.has(entity))
		{
            if (registry.motions.has(entity) && registry.players.has(entity_other) && 
				(PhysicsSystem::collideOnTop(entity_other, entity) || PhysicsSystem::collideOnTop(entity, entity_other)))
			{
				registry.players.get(entity_other).moving_platform = &registry.motions.get(entity);

                if (registry.rockets.has(entity)) {
                    registry.players.get(entity_other).is_rocket_platform = true;
					registry.rockets.get(entity).moving = true;
					if (registry.motions.get(entity).velocity.y == 0 || PhysicsSystem::collideOnTop(entity, entity_other)) {
						registry.motions.get(entity).velocity.y = registry.rockets.get(entity).up_speed;
					}
                }
			}

			if (registry.motions.has(entity_other))
			{
				// std::cout << "hit" << std::endl;	

				Terrain &t = registry.terrains.get(entity);
				InSpace &is = registry.inspaces.get(entity_other);
				Motion &m = registry.motions.get(entity_other);

				float rightDist = std::abs(t.upLeft.x - (is.position.x + (std::abs(is.scale.x) / 2)));
				float leftDist = std::abs(t.bottomRight.x - (is.position.x - (std::abs(is.scale.x) / 2)));
				float downDist = std::abs(t.upLeft.y - (is.position.y + (std::abs(is.scale.y) / 2))) + 3;
				float upDist = std::abs(t.bottomRight.y - (is.position.y - (std::abs(is.scale.y) / 2))) + 3;

				float closest = std::min({leftDist, rightDist, upDist, downDist});

				/* std::cout << closest << std::endl; */

				int blockDir = -1;

				if (leftDist == closest)
				{
					m.blockLeft = true;
					blockDir = 1;
					//std::cout << "left" << std::endl;
				}
				if (rightDist == closest)
				{
					m.blockRight = true;
					blockDir = 2;
					//std::cout << "right" << std::endl;
				}
				if (upDist == closest)
				{
					m.blockUp = true;
					//std::cout << "up" << std::endl;
				}
				if (downDist == closest)
				{
					m.blockDown = true;
					blockDir = 0;
					// m.velocity.y = 0;
					//  !!! this may or may not be needed here, test it!!
					/* std::cout << "down" << std::endl; */
				}

				if (registry.slimes.has(entity_other) && blockDir >= 0) {
					updateSlimeDestination(entity_other, entity, blockDir);
				}
			}
		}

		if ((registry.crabs.has(entity) || registry.bats.has(entity)) && registry.players.has(entity_other)) {
			InSpace& is1 = registry.inspaces.get(entity);
			InSpace& is2 = registry.inspaces.get(entity_other);
			Player& player = registry.players.get(entity_other);

			// Skip all collision interactions if player is invincible (i-frames)
			if (player.is_invincible) {
				continue;
			}

			if (is2.position.y < is1.position.y && is2.position.x < is1.position.x + abs(is1.scale.x) / 2 - 35
				&& is2.position.x > is1.position.x - abs(is1.scale.x) / 2 + 35) {
				//std::cout << "safe hit" << std::endl;
				player.moving_platform = &registry.motions.get(entity);
			}
			else {
                Motion& motion_e = registry.motions.get(entity);
                if (motion_e.stunned == 0) {
                    minor_death(entity_other);
                }
				
			}
		}

		if (registry.turtles.has(entity) && registry.players.has(entity_other)) {
			Player& player = registry.players.get(entity_other);
			Turtle& turtle = registry.turtles.get(entity);
			InSpace& turtle_is = registry.inspaces.get(entity);
			InSpace& player_is = registry.inspaces.get(entity_other);
			//printf("Turtle Collision");

			// Skip all collision interactions if player is invincible (i-frames)
			if (player.is_invincible) {
				continue;
			}

			if (turtle.is_dangerous) {
				// Dangerous state - any contact kills player
				minor_death(entity_other);
			} else {
				// Safe state - completely harmless
				bool player_on_top = PhysicsSystem::collideOnTop(entity_other, entity);
		
			if (player_is.position.y < turtle_is.position.y && player_is.position.x < turtle_is.position.x + abs(turtle_is.scale.x) / 2 - 35
				&& player_is.position.x > turtle_is.position.x - abs(turtle_is.scale.x) / 2 + 35) {
				//std::cout << "safe hit" << std::endl;
				player.moving_platform = &registry.motions.get(entity);
			} else {
				// Side collision - temporarily stop turtle movement
				if (registry.motions.has(entity)) {
					Motion& turtle_motion = registry.motions.get(entity);
					// Mark that turtle is being blocked, but store the direction
					turtle.is_blocked = true;
					turtle.blocked_direction = (turtle_motion.velocity.x > 0) ? 1 : -1;
					
					turtle_motion.velocity.x = 0;
				}
			}
			}
		}

		if (registry.golems.has(entity) && registry.players.has(entity_other) && !PhysicsSystem::collideOnTop(entity_other, entity)) {
			Player& player = registry.players.get(entity_other);

			// Skip all collision interactions if player is invincible (i-frames)
			if (player.is_invincible) {
				continue;
			}

			minor_death(entity_other);
		}

		if (registry.slimes.has(entity) && registry.players.has(entity_other)) {
			InSpace& slime_is = registry.inspaces.get(entity);
			InSpace& player_is = registry.inspaces.get(entity_other);
			Player& player = registry.players.get(entity_other);
			Motion& player_motion = registry.motions.get(entity_other);

			if (player.is_invincible) {
				continue;
			}

			// Check if player is hitting the slime from above (bouncing on top)
			if (PhysicsSystem::collideOnTop(entity_other, entity)) {
				player_motion.velocity.y = -500.0f;
				player.is_jumping = true;
			}
			else {
				// Side collision - bounce player back horizontally
				float player_center_x = player_is.position.x;
				float slime_center_x = slime_is.position.x;

				if (player_center_x < slime_center_x) {
					player_motion.velocity.x = -300.0f;
					player_motion.velocity.y = -100.0f;
				} else {
					player_motion.velocity.x = 300.0f;
					player_motion.velocity.y = -100.0f;
				}

				// Lock player input during knockback
				player.is_knockback = true;
				player.knockback_timer_ms = 300.0f;
			}

			playSound(SOUNDS::slime);
		}

		if (registry.peashooters.has(entity) && registry.players.has(entity_other)) {
			
			Player& player = registry.players.get(entity_other);
			if (player.is_invincible) { continue; }
			minor_death(entity_other);
		}

		if (registry.peas.has(entity)) {
			if (registry.players.has(entity_other)) {
				InSpace& ps = registry.inspaces.get(entity_other);

				createParticleEmitter(renderer, ps.position, 100, 100, 100, true, true, 50, { 0, 0 }, { 0.3f, 1.f, 0.3f, 1.f }, 350.0f, 3);

				//std::uniform_real_distribution<float> angleDist(0.f, 2.f * 3.14159f);
				//std::uniform_real_distribution<float> speedDist(30.f, 90.f);

				//for (int i = 0; i < 10; i++) {
				//	float th = angleDist(rng);
				//	float sp = speedDist(rng);

				//	vec2 vel = { cos(th) * sp, sin(th) * sp };

				//	createParticle(
				//		renderer,
				//		ps.position,
				//		vel,
				//		{0.3f, 1.f, 0.3f, 1.f},
				//		200.f,
				//		3.f
				//	);
				//}
				registry.remove_all_components_of(entity);
				Player& player = registry.players.get(entity_other);
				if (player.is_invincible) { continue; }
				minor_death(entity_other);
			} else if (registry.terrains.has(entity_other) || registry.deathPits.has(entity_other)) {
				InSpace& ps = registry.inspaces.get(entity);

				createParticleEmitter(renderer, ps.position, 100, 100, 100, true, true, 100, { 0, 0 }, { 0.3f, 1.f, 0.3f, 1.f }, 350.0f, 3);

				//std::uniform_real_distribution<float> angleDist(0.f, 2.f * 3.14159f);
				//std::uniform_real_distribution<float> speedDist(30.f, 90.f);

				//for (int i = 0; i < 10; i++) {
				//	float th = angleDist(rng);
				//	float sp = speedDist(rng);

				//	vec2 vel = { cos(th) * sp, sin(th) * sp };

				//	createParticle(
				//		renderer,
				//		ps.position,
				//		vel,
				//		{0.3f, 1.f, 0.3f, 1.f},
				//		200.f,
				//		3.f
				//	);
				//}
				registry.remove_all_components_of(entity);
			}
		}

		if (registry.players.has(entity))
		{
			Player &player = registry.players.get(entity);

			if (registry.deathPits.has(entity_other))
            {
				if (registry.inspaces.get(entity_other).position.y - 360 < registry.inspaces.get(entity).position.y - 20) {
					major_death(entity);
					return;
				}
            }

			// Checking Player - Deadly collisions
			if (registry.deadlys.has(entity_other))
			{
				// Skip damage if player is invincible (i-frames)
				if (!player.is_invincible) {
					minor_death(entity);
				}
			}

			// Checking Player - Key collisions
			if (registry.keys.has(entity_other) && !player.has_key)
			{
				Key &key = registry.keys.get(entity_other);
				player.has_key = true;
				player.key_id = key.id;
				player.keyCol = key.color;
				registry.remove_all_components_of(entity_other);
				playSound(SOUNDS::key);
				std::cout << "Player picked up key #" << player.key_id << "!\n";
			}

			// Checking Player - Gate collisions
			if (registry.gates.has(entity_other))
			{
				Gate &gate = registry.gates.get(entity_other);
				if (gate.is_locked && player.has_key && player.key_id == gate.key_id)
				{
					gate.is_locked = false;
					player.has_key = false;
					player.key_id = -1;
					registry.remove_all_components_of(entity_other);
					playSound(SOUNDS::gate);
					// std::cout << "Gate unlocked and opened with matching key!\n";
				}
				else if (gate.is_locked && player.has_key)
				{
					// std::cout << "Gate is locked. You have the wrong key (need key #" << gate.key_id << ")!\n";
				}
				else if (gate.is_locked)
				{
					// std::cout << "Gate is locked. You need key #" << gate.key_id << "!\n";
				}
			}

			if (registry.levelDoors.has(entity_other)) { // !!! multiple door handling not working here
				LevelDoor &levelDoor = registry.levelDoors.get(entity_other);
				player.on_door = true;
				player.door_id = levelDoor.id;
			}

			// Checking Player - Item Collisions
			if (registry.items.has(entity_other))
			{
                player.current_item = registry.items.get(entity_other);
                set_player_color(player, entity);
                registry.remove_all_components_of(entity_other);
                playSound(coin1);
			}

			// Checking Player - Coin collisions
			if (registry.coins.has(entity_other))
			{
				if (!registry.coins.get(entity_other).collected) {
					registry.coins.get(entity_other).collected = true;
					registry.remove_all_components_of(entity_other);
					player.score++;
					score++;
					Text& text = registry.texts.get(score_text);
					text.content = "Score: " + std::to_string(score);
					playSound(coin1);
				}
			}

			// Checking Player - Checkpoint collisions
			if (registry.checkpoints.has(entity_other))
			{
				Checkpoint &checkpoint = registry.checkpoints.get(entity_other);
				if (checkpoint.id >= checkpoint_id) 
				{
					checkpoint_id = checkpoint.id;
					respawn_point = checkpoint.respawn_point;
					std::cout << "Checkpoint " << checkpoint.id << " reached! New respawn point set to (" 
					<< respawn_point.x << ", " << respawn_point.y << ")\n";
				}
				registry.remove_all_components_of(entity_other);
			}
		}
	}
    if (collisionsRegistry.size() > 0 && !still_caged_temp && still_caged) {
        still_caged = false;
        for (Entity e : registry.dias.entities) {
            registry.remove_all_components_of(e);
        }
		playSound(SOUNDS::cage);
    }


    for (const auto& unpressed : pressed_buttons) {
        ButtonComponent& button = registry.buttons.get(unpressed.second);
        button.is_pressed = false;
        
    }
	// Remove all collisions from this simulation step
	registry.collisions.clear();
}

void WorldSystem::set_player_color(Player player, Entity entity) {
    auto& color = registry.colors.get(entity);
    if (player.current_item.type == HOURGLASS) {
        color.r = 0.3f;
        color.g = 0.4f;
        color.b = 1.0f;
    } else if (player.current_item.type == JUMPER) {
        color.r = 0.7f;
        color.g = 0.1f;
        color.b = 0.2f;
    } else if (player.current_item.type == FIREBALL) {
        color.r = 0.9f;
        color.g = 0.1f;
        color.b = 0.9f;
    } else {
        color = {1.0f, 1.0f, 1.0f};
    }
}

void WorldSystem::minor_death(Entity entity_other) {
    if (!registry.deathtimers.has(entity_other)) {
        registry.deathtimers.emplace(entity_other);

		Player &p = registry.players.get(entity_other);
        Motion &m = registry.motions.get(entity_other);
        InSpace &is = registry.inspaces.get(entity_other);
        
		bool deathp = false;

		if (registry.deathPits.entities.size() > 0) {
			deathp = true;
		}

		p.is_dead = true;
		p.is_jumping = false;
		p.is_moving_right = false;
		p.is_moving_left = false;
		p.is_wall_sliding = false;
		p.is_wall_jumping = false;
		p.is_invincible = true;
		p.invincibility_timer_ms = 2000.0f;
		playSound(minordeath);
		m.velocity = {0, 0};
    }
}

void WorldSystem::major_death(Entity entity_other) 
{
	if (!registry.deathtimers.has(entity_other)) 
	{
		registry.deathtimers.emplace(entity_other);
		playSound(majordeath);
	}
	printf("Major death triggered.\n");
	Player &p = registry.players.get(entity_other);
	Motion &m = registry.motions.get(entity_other);
	p.is_dead = true;
	p.is_major_dead = true;
	p.is_jumping = false;
    p.current_item = { NONE, {} };
	p.is_moving_right = false;
	p.is_moving_left = false;
	p.is_wall_sliding = false;
	p.is_wall_jumping = false;
	m.velocity = {0, 0};
}

void WorldSystem::updateWallSlideEmitter(float elapsed_ms) {
    for (Entity e : registry.players.entities) {
        Player& p = registry.players.get(e);
        ParticleEmitter& pe = registry.particleEmitters.get(e);
        InSpace& is = registry.inspaces.get(e);

        pe.rate = 0.f;

        if (!p.is_wall_sliding)
            continue;

        pe.rate = 100.f;

        float halfW = std::abs(is.scale.x) * 0.5f;
        float halfH = std::abs(is.scale.y) * 0.5f;

        if (p.is_moving_left) {
            pe.position = {
                is.position.x - halfW - 3.f,
                is.position.y + halfH * 0.2f
            };
        }
        else if (p.is_moving_right) {
            pe.position = {
                is.position.x + halfW + 3.f,
                is.position.y + halfH * 0.2f
            };
        }
    }
}

void WorldSystem::updateFireballEmitters(float elapsed_ms)
{
    for (Entity e : registry.fireProj.entities)
    {
        FireProj& fp = registry.fireProj.get(e);
        ParticleEmitter& pe = registry.particleEmitters.get(e);
        InSpace& is = registry.inspaces.get(e);

        pe.position = is.position;

        fp.emit_timer -= elapsed_ms;

        if (fp.emit_timer <= 0.f)
        {
            pe.rate = 1000.f;
            fp.emit_timer = 200.f + (rand() % 100);
        }
        else
        {
            pe.rate = 0.f;
        }
    }
}



// Should the game be over ?
bool WorldSystem::is_over() const
{
	return bool(glfwWindowShouldClose(window));
}

// On key callback
// when WALL SLIDING, jumping is false but wall_sliding is true (should be another param for space), moving_left or moving_right is true
// upon WALL JUMP, jumping is true, opposite direction as wall slide should be true

void WorldSystem::on_key(int key, int, int action, int mod)
{
	// handle title before everything
	if (showing_title && action == GLFW_PRESS) {
        registry.remove_all_components_of(title_screen);
        showing_title = false;

        restart_game();
        return;
    }	
	if (this->showing_title && action == GLFW_PRESS) 
	{
		registry.remove_all_components_of(title_screen);
		this->showing_title = false;

		restart_game();
		return;
	}

	Player &p = registry.players.get(player);
	Motion &m = registry.motions.get(player);

	Motion &motion = registry.motions.get(player);
	InSpace &inSpace = registry.inspaces.get(player);

	if (p.is_dead)
	{
		return;
	}

	if (registry.camera.has(camera)) {
        Camera &cam = registry.camera.get(camera);
        if (cam.is_panning) {
            return;
        }
    }

	// pause game
	if (action == GLFW_PRESS && key == GLFW_KEY_ESCAPE)
	{
		isPaused = !isPaused;

		if (isPaused)
		{
			registry.renderRequests.get(pause_screen).used_texture = TEXTURE_ASSET_ID::PAUSE;

			registry.texts.get(pause_text).content = "";

			// Show pause
			if (!registry.renderRequests.has(pause_screen))
			{

			}
		}
		else
		{
			registry.renderRequests.get(pause_screen).used_texture = TEXTURE_ASSET_ID::PAUSE2;

			registry.texts.get(pause_text).content = "ESC";

			// Hide pause
			if (registry.renderRequests.has(pause_screen))
			{

			}
		}
	}

	// DURING PAUSE FUNCTIONS //
	// restart game
	if (action == GLFW_PRESS && key == GLFW_KEY_R)
	{
		if (isPaused)
		{
			isPaused = false;
			// Hide pause
			//if (registry.renderRequests.has(pause_screen))
			//{
			//	registry.renderRequests.remove(pause_screen);
			//}
			visited_levels.erase(current_level);
			switch_level(current_level);
		}
	}
	// toggle volume
	if (action == GLFW_PRESS && key == GLFW_KEY_M)
	{
		isMuted = !isMuted;
		if (isMuted)
		{
			setVolume(0);
			std::cout << "Volume: MUTED\n";
		}
		else
		{
			setVolume(MAX_VOLUME);
			std::cout << "Volume: UNMUTED\n";
		}
	}
	// quit game
	if (action == GLFW_PRESS && key == GLFW_KEY_Q)
	{
		if (isPaused)
		{
			// resets high score??
			high_score = 0;
			save_high_score();
			glfwSetWindowShouldClose(window, GLFW_TRUE);
		}
	}
	// enable debug
	if (action == GLFW_PRESS && key == GLFW_KEY_D)
	{
		if (isPaused)
		{
			renderer->debug = !renderer->debug;
		}
	}

	// FPS toggle
	if (action == GLFW_PRESS && key == GLFW_KEY_SEMICOLON)
	{
		showFPS = !showFPS; 
		if (showFPS)
			std::cout << "FPS counter: ON\n";
		else
			std::cout << "FPS counter: OFF\n";
	}

	if (action == GLFW_PRESS && key == GLFW_KEY_D)
	{
        p.direction = 1;
		p.is_moving_right = true;
		p.is_moving_left = false;
	}
	else if (action == GLFW_RELEASE && key == GLFW_KEY_D)
	{
		p.is_moving_right = false;
		// if player was wall sliding on the wall to the right
		// when they release D, let go of the wall and stop wall sliding/disable wall jump
		if (p.is_wall_sliding)
		{
			p.slide_timer = 100.0f;
		}
	}

	if (action == GLFW_PRESS && key == GLFW_KEY_A)
	{
        p.direction = -1;
		p.is_moving_left = true;
		p.is_moving_right = false;
	}
	else if (action == GLFW_RELEASE && key == GLFW_KEY_A)
	{
		p.is_moving_left = false;
		if (p.is_wall_sliding)
		{
			p.slide_timer = 100.0f;
		}
	}

	// if player is wall sliding, they can jump OFF the wall in the opposite direction of sliding
	// this makes wall jumping too trivial when just pressing space makes you wall jump automatically.
	if (action == GLFW_PRESS && key == GLFW_KEY_SPACE) {
		if (p.is_jumping && !p.is_wall_jumping) { 
			if (m.blockLeft && !m.blockDown ) {
				m.velocity.x = 350;
				m.velocity.y = -300;
				p.is_wall_jumping = true;
				playSound(jump);
			}
			else if (m.blockRight && !m.blockDown ) {
				m.velocity.x = -350;
				m.velocity.y = -300;
				p.is_wall_jumping = true;
				playSound(jump);
			}
		}
	}

	if (action == GLFW_PRESS && key == GLFW_KEY_SPACE &&
        (!p.is_jumping || p.is_wall_sliding || (p.is_moving_left && m.blockLeft && !m.blockDown) || (p.is_moving_right && m.blockRight && !m.blockDown)))
    {

        p.is_jumping = true;
        playSound(jump);
        
        // with wall slide timer, give bigger boost for more precise timing of wall jump -- higher in the timer is bigger boost

        if (p.is_wall_sliding || (p.is_moving_left && m.blockLeft && !m.blockDown) || (p.is_moving_right && m.blockRight && !m.blockDown))
        {
            p.is_wall_jumping = true;
            p.is_wall_sliding = false;

            if (p.is_moving_left || (m.blockLeft && p.slide_timer > 0))
            {
                m.velocity.x = 350;
            }
            else if (p.is_moving_right || (m.blockRight && p.slide_timer > 0))
            {
                m.velocity.x = -350;
            }

            m.velocity.y = -300;
		}
		else
		{
			m.velocity.y = -400;
		}

	} 

    if (action == GLFW_PRESS && key == GLFW_KEY_R && p.current_item.type != NONE) {
        switch (p.current_item.type) {
            case HOURGLASS:
				if (registry.deathPits.entities.size() < 1) {
					break;
				}

                registry.deathPits.get(registry.deathPits.entities[0]).freeze_time = p.current_item.item.hg.freeze_time;

                playSound(hourglass);
                p.current_item.type = NONE; // consume item

                break;
            case JUMPER: {
                p.is_jumping = true;
                m.velocity.y = -600;
                playSound(jumper);
				
				// Spawn cloud burst when using the jumper
				vec2 feet = {inSpace.position.x, inSpace.position.y + (abs(inSpace.scale.y) / 2) - 5};
				createParticleEmitter(renderer, feet, 200, 15, 120, false, true, 80, {0, 50}, {1, 1, 1, 1}, 300, 5);
                p.current_item.type = NONE; // consume item
                break;
			}
            case FIREBALL:
                p.current_item.item.fb.shots--;
                if (p.current_item.item.fb.shots == 0) {
                    p.current_item.type = NONE;
                }
                playSound(fireball);
                createFireball(
                    renderer,
                    {
                        inSpace.position.x + (p.direction * abs(inSpace.scale.x)),
                        inSpace.position.y
                    },
                    {
                        200 * p.direction,
                        0
                    }
                );
                break;
            default:
                break;
        }
        set_player_color(p, player);

    }

	if (action == GLFW_PRESS && key == GLFW_KEY_F && p.on_door) {
		auto &doorRegistry = registry.levelDoors;
		//std::cout<<doorRegistry.components.size()<<std::endl;
		for (uint i = 0; i < doorRegistry.components.size(); i++) {
			LevelDoor &tempLevelDoor = registry.levelDoors.components[i];
			if (tempLevelDoor.id == p.door_id) { // if this door IS the colliding door with player, then change level

				//registry.renderRequests.get(registry.levelDoors.entities[i]).used_texture = TEXTURE_ASSET_ID::DOOR_OPEN;

				std::cout << "Door to level " << tempLevelDoor.next_level << "!\n";
				
				tempLevelDoor.open = true;

				registry.renderRequests.get(registry.levelDoors.entities[i]).used_texture = TEXTURE_ASSET_ID::DOOR_OPEN;
				playSound(door);

				registry.list_all_components();
				//switch_level(tempLevelDoor.next_level);

			}
		}
	}

	//if (action == GLFW_PRESS && key == GLFW_KEY_P) {
	//	fireworks(1);
	//}
}

void WorldSystem::on_mouse_move(vec2 mouse_position)
{
	//  std::cout << registry.motions.get(player).velocity.y << std::endl;
}

void WorldSystem::on_mouse_click(int button, int action, int mods)
{
    // Only handle left mouse button clicks when paused
    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS && isPaused)
    {
        // Get current mouse position
        double xpos, ypos;
        glfwGetCursorPos(window, &xpos, &ypos);
        
        // Divide window into thirds horizontally
        float left_third = 0;
        float middle_third_x = window_width_px / 3.0f;
        float right_third_x = (2.0f * window_width_px) / 3.0f;
        float far_right = window_width_px;
        
        // Divide window into thirds vertically
        // GLFW mouse Y=0 is at TOP of window, increases downward
        float top = 0;
        float top_third_y = window_height_px / 3.0f;
        float middle_third_y = (2.0f * window_height_px) / 3.0f;
        float bottom = window_height_px;
        
        // Check which button was clicked
        // Top-middle: Resume (O icon) - position 1 (lowest Y values, near top of screen)
        if (xpos >= middle_third_x && xpos <= right_third_x && 
            ypos >= top && ypos <= top_third_y)
        {
            // Resume game
            isPaused = false;
            registry.renderRequests.get(pause_screen).used_texture = TEXTURE_ASSET_ID::PAUSE2;
            registry.texts.get(pause_text).content = "ESC";
            std::cout << "Resume clicked\n";
        }
        // Middle-left: Restart (M icon) - position 2
        else if (xpos >= left_third && xpos <= middle_third_x && 
                 ypos >= top_third_y && ypos <= middle_third_y)
        {
            // Restart level
            isPaused = false;
            visited_levels.erase(current_level);
            switch_level(current_level);
            std::cout << "Restart clicked\n";
        }
        // Middle-middle: Music toggle (note icon) - position 3
        else if (xpos >= middle_third_x && xpos <= right_third_x && 
                 ypos >= top_third_y && ypos <= middle_third_y)
        {
            // Toggle music
            isMuted = !isMuted;
            if (isMuted)
            {
                setVolume(0);
                std::cout << "Music: MUTED\n";
            }
            else
            {
                setVolume(32);
                std::cout << "Music: UNMUTED\n";
            }
        }
        // Middle-right: Quit (X icon) - position 4
        else if (xpos >= right_third_x && xpos <= far_right && 
                 ypos >= top_third_y && ypos <= middle_third_y)
        {
            // Quit game
            high_score = 0;
            save_high_score();
            glfwSetWindowShouldClose(window, GLFW_TRUE);
            std::cout << "Quit clicked\n";
        }
    }
}

void WorldSystem::update_camera(float elapsed_ms_since_last_update)
{
	if (registry.camera.has(camera) && registry.inspaces.has(player))
	{
		Camera& cam = registry.camera.get(camera);
		InSpace& player_space = registry.inspaces.get(player);

		if (cam.is_panning) {
			// linger a bit
			if (cam.pan_cooldown_ms > 0.f) {
				cam.pan_cooldown_ms -= elapsed_ms_since_last_update;
				return;
			}
			do_camera_pan(cam, elapsed_ms_since_last_update);
			return;
		}

		// LERP FOLLOW
		vec2 target_pos = {
			player_space.position.x,
			player_space.position.y - (window_height_px / 8)
		};

		cam.position.y += (target_pos.y - cam.position.y) * cam.smoothFactor;

		if (registry.pauseScreens.components.size() > 0) {
			Entity e = registry.pauseScreens.entities[0];
			InSpace& is = registry.inspaces.get(e);

			is.position.y = cam.position.y;
		}
	}
}

void WorldSystem::do_camera_pan(Camera& cam, float elapsed_ms_since_last_update)
{
	cam.pan_timer_ms += elapsed_ms_since_last_update;

	float t = min(1.f, cam.pan_timer_ms / cam.pan_duration_ms);
	float eased_t = (t < 0.5f) ? 2.f * t * t : 1.f - 2.f * (1.f - t) * (1.f - t);

	cam.position.x = cam.pan_start_position.x + (cam.pan_target_position.x - cam.pan_start_position.x) * eased_t;
	cam.position.y = cam.pan_start_position.y + (cam.pan_target_position.y - cam.pan_start_position.y) * eased_t;

	if (registry.pauseScreens.components.size() > 0) {
		Entity e = registry.pauseScreens.entities[0];
		InSpace& is = registry.inspaces.get(e);

		is.position.y = cam.position.y;
	}

	if (cam.pan_timer_ms >= cam.pan_duration_ms)
	{
		if (current_level >= 2)
        {
            if (!cam.shown_pit)
            {
                vec2 player_pos = registry.inspaces.get(player).position;
                vec2 start_pos = cam.position;
                // Pan down half a screen to show pit
                vec2 pit_pos = {640, start_pos.y + (window_height_px / 2)};
                start_camera_pan(start_pos, pit_pos, 1500.f);
                cam.pan_cooldown_ms = cam.pan_cooldown;
                cam.shown_pit = true;
                return;
            }
            else if (cam.shown_pit && !cam.returned_from_pit)
            {
                vec2 player_pos = registry.inspaces.get(player).position;
                vec2 target_pos = {640, player_pos.y - CAMERA_OFFSET};
                vec2 current_pos = cam.position;
                // Pan back up to player
                start_camera_pan(current_pos, target_pos, 1500.f);
				cam.pan_cooldown_ms = cam.pan_cooldown;
                cam.returned_from_pit = true;

				playSound(SOUNDS::roar);

                return;
            }
        }
		cam.is_panning = false;
		cam.pan_timer_ms = 0.f;
	}
}

void WorldSystem::start_camera_pan(vec2 start_pos, vec2 target_pos, float duration_ms)
{
	if (registry.camera.has(camera))
	{
		Camera& cam = registry.camera.get(camera);
		cam.is_panning = true;
		cam.pan_timer_ms = 0.f;
		cam.pan_duration_ms = duration_ms;
		cam.pan_start_position = start_pos;
		cam.pan_target_position = target_pos;
		cam.pan_cooldown_ms = 0;
		cam.position = start_pos; // Set camera to start position immediately
	}
}

void WorldSystem::tutorialText() {

	if (registry.players.entities.size() < 1) {
		return;
	}

	InSpace& is = registry.inspaces.get(registry.players.entities[0]);

	if (is.position.x < window_width_px / 2 - 30) {
		if (is.position.y > 550) {
			if (tutorialSection != 1) {
				tutorialSection = 1;
				for (Entity e : tutorialTexts) {
					registry.remove_all_components_of(e);
				}
				tutorialTexts.clear();

				tutorialTexts.push_back(createBakedText("Press A to go left", 0.8, { 100, 625 }, { 1, 1, 1 }));
				tutorialTexts.push_back(createBakedText("Press D to go right", 0.8, { 125, 600 }, { 1, 1, 1 }));
			}
		}
		else {
			if (tutorialSection != 4) {
				tutorialSection = 4;
				for (Entity e : tutorialTexts) {
					registry.remove_all_components_of(e);
				}
				tutorialTexts.clear();

				tutorialTexts.push_back(createBakedText("Motes increase score!", 0.8, { 250, 1000 }, { 1, 1, 1 }));
				tutorialTexts.push_back(createBakedText("f to enter, good luck!", 0.8, { 75, 1100 }, { 1, 1, 1 }));
			}
		}

	}
	else {
		if (is.position.y > 550) {
			if (tutorialSection != 2) {
				tutorialSection = 2;
				for (Entity e : tutorialTexts) {
					registry.remove_all_components_of(e);
				}
				tutorialTexts.clear();

				tutorialTexts.push_back(createBakedText("Press space to jump.", 0.8, { 750, 625 }, { 1, 1, 1 }));
				tutorialTexts.push_back(createBakedText("Hold d against", 0.8, {1050, 750}, {1, 1, 1}));
				tutorialTexts.push_back(createBakedText("a wall to slide,", 0.8, { 1050, 725 }, { 1, 1, 1 }));
				tutorialTexts.push_back(createBakedText("then press space", 0.8, { 1050, 700 }, { 1, 1, 1 }));
				tutorialTexts.push_back(createBakedText("to wall jump up.", 0.8, { 1050, 675 }, { 1, 1, 1 }));
			}
		}
		else {
			if (tutorialSection != 3) {
				tutorialSection = 3;
				for (Entity e : tutorialTexts) {
					registry.remove_all_components_of(e);
				}
				tutorialTexts.clear();

				tutorialTexts.push_back(createBakedText("Let go of d and press space then A", 0.8, { 800, 1225 }, { 1, 1, 1 }));
				tutorialTexts.push_back(createBakedText("to wall jump to the side", 0.8, { 900, 1200 }, { 1, 1, 1 }));

				tutorialTexts.push_back(createBakedText("left walls work the same,", 0.8, { 400, 1225 }, { 1, 1, 1 }));
				tutorialTexts.push_back(createBakedText("Try landing on top of the crab!", 0.8, { 400, 1200 }, { 1, 1, 1 }));
			}
		}

	}
}

void WorldSystem::updateSlimeDestination(Entity slime, Entity terrain, int blockDir) {

	Motion& sMotion = registry.motions.get(slime);
	Slime& s = registry.slimes.get(slime);
	Terrain& t = registry.terrains.get(terrain);

	switch (blockDir) {
		case 0: // bottom wall
			if (s.state == SlimeState::HORIZONTAL_LEFT) {
				s.destination = { t.upLeft.x, t.upLeft.y };
			} else if (s.state == SlimeState::HORIZONTAL_RIGHT) {
				s.destination = { t.bottomRight.x, t.upLeft.y };
			}
			break;
		case 1: // left wall
			if (s.state == SlimeState::CLIMBING_UP) {
				s.destination = { t.bottomRight.x, t.upLeft.y };
			} else if (s.state == SlimeState::CLIMBING_DOWN) {
				s.destination = { t.bottomRight.x, t.bottomRight.y };
			}
			break;
		case 2: // right wall
			if (s.state == SlimeState::CLIMBING_UP) {
				s.destination = { t.upLeft.x, t.upLeft.y };
			} else if (s.state == SlimeState::CLIMBING_DOWN) {
				s.destination = { t.upLeft.x, t.bottomRight.y };
			}
			break;
	}
}

void WorldSystem::load_high_score() {
	std::string filepath = data_path() + "/highscore.txt";
	std::ifstream file(filepath);
	if (file.is_open()) {
		file >> high_score;
		file.close();
		printf("Loaded high score: %u\n", high_score);
	} else {
		high_score = 0;
		printf("No high score file found, starting with 0\n");
	}
}

void WorldSystem::save_high_score() {
	std::string filepath = data_path() + "/highscore.txt";
	std::ofstream file(filepath);
	if (file.is_open()) {
		file << high_score;
		file.close();
		printf("Saved high score: %u\n", high_score);
	} else {
		fprintf(stderr, "Failed to save high score to %s\n", filepath.c_str());
	}
}