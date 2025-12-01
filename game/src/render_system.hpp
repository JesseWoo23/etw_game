#pragma once

#include <array>
#include <utility>

#include "common.hpp"
#include "components.hpp"
#include "tiny_ecs.hpp"

// fonts
#include <../ext/freetype/include/ft2build.h>
#include <../ext/freetype/include/freetype/freetype.h>
#include <map>

struct Character {
	unsigned int    TextureID;  // ID handle of the glyph texture
	glm::ivec2      Size;       // Size of glyph
	glm::ivec2      Bearing;    // Offset from baseline to left/top of glyph
	unsigned int    Advance;    // Horizontal offset to advance to next glyph
	char 			character;
};

// System responsible for setting up OpenGL and for rendering all the
// visual entities in the game
class RenderSystem {
	/**
	 * The following arrays store the assets the game will use. They are loaded
	 * at initialization and are assumed to not be modified by the render loop.
	 *
	 * Whenever possible, add to these lists instead of creating dynamic state
	 * it is easier to debug and faster to execute for the computer.
	 */
	std::array<GLuint, texture_count> texture_gl_handles;
	std::array<ivec2, texture_count> texture_dimensions;

	// Make sure these paths remain in sync with the associated enumerators.
	// Associated id with .obj path
	const std::vector < std::pair<GEOMETRY_BUFFER_ID, std::string>> mesh_paths =
	{	
		std::pair<GEOMETRY_BUFFER_ID, std::string>(GEOMETRY_BUFFER_ID::TERRAIN, mesh_path("block.obj"))
		  // specify meshes of other assets here
	};

	const std::array<std::string, 7> wall_paths = {
		textures_path("dungeon_wall.png"),
		textures_path("door.png"),
		textures_path("dungeon_backwall.png"),
		textures_path("hazard1.png"),
		textures_path("hazard2.png"),
		textures_path("hazard3.png"),
		textures_path("key_door.png"),
	};

	// Make sure these paths remain in sync with the associated enumerators.
	const std::array<std::string, texture_count> texture_paths = {
		textures_path("green_fish.png"),
		textures_path("eel.png"),
		textures_path("key.png"),
		textures_path("green_fish.png"), // placeholder for gate, will use colored geometry
		textures_path("pause.png"),
		textures_path("button.png"),
		textures_path("player_idle.png"),
		textures_path("player_run1.png"),
		textures_path("player_run2.png"),
		textures_path("player_jump.png"),
		textures_path("player_wall.png"),
		textures_path("dungeon_wall.png"),
		textures_path("door.png"),
		textures_path("dungeon_backwall.png"),
		textures_path("crab_walk1.png"),
		textures_path("crab_walk2.png"),
		textures_path("coin.png"),
		textures_path("bat1.png"),
		textures_path("bat2.png"),
		textures_path("acrab_walk1.png"),
		textures_path("acrab_walk2.png"),
		textures_path("rocket.png"),
		textures_path("hazard1.png"),
		textures_path("hazard2.png"),
		textures_path("hazard3.png"),
		textures_path("button_up.png"),
		textures_path("button_down.png"),
		textures_path("door_open.png"),
		textures_path("door_closed.png"),
		textures_path("golem_walk1.png"),
		textures_path("golem_walk2.png"),
		textures_path("golem_rest.png"),
		textures_path("key_door.png"),
		textures_path("deathpit.png"),
        textures_path("hourglass.png"),    
        textures_path("jumper.png"),
		textures_path("title_screen.png"),
		textures_path("slime1.png"),
		textures_path("slime2.png"),
		textures_path("peashooter1.png"),
		textures_path("peashooter2.png"),
		textures_path("pea.png"),
        textures_path("circlet.png"),
        textures_path("fireball.png"),
        textures_path("cage.png"),
        textures_path("cage2.png"),
        textures_path("cage3.png"),
        textures_path("cage4.png"),
        textures_path("cage5.png"),
		textures_path("deathpit1.png"),
		textures_path("deathpit2.png"),
		textures_path("pause_default.png"),
        textures_path("dialogue.png"),
		textures_path("blue_sky.png"),
		textures_path("cloud.png"),
		textures_path("star.png"),
		textures_path("peashooter_stun1.png"),
		textures_path("peashooter_stun2.png"),
		textures_path("acrab_stun1.png"),
		textures_path("acrab_stun2.png"),
		textures_path("crab_stun1.png"),
		textures_path("crab_stun2.png"),
		textures_path("bats1.png"),
		textures_path("bats2.png"),
    textures_path("turtle_safe_1.png"),
		textures_path("turtle_safe_2.png"),
		textures_path("turtle_safe_3.png"),
		textures_path("turtle_dangerous_1.png"),
		textures_path("turtle_dangerous_2.png"),
		textures_path("turtle_dangerous_3.png")
	};

	std::array<GLuint, effect_count> effects;
	// Make sure these paths remain in sync with the associated enumerators.
	const std::array<std::string, effect_count> effect_paths = {
		shader_path("coloured"),
		shader_path("textured"),
		shader_path("water"),
		shader_path("wall_texture"),
		shader_path("alpha_textured")
    };

	std::array<GLuint, geometry_count> vertex_buffers;
	std::array<GLuint, geometry_count> index_buffers;
	std::array<Mesh, geometry_count> meshes;

public:
	// Initialize the window
	bool init(GLFWwindow* window);

	template <class T>
	void bindVBOandIBO(GEOMETRY_BUFFER_ID gid, std::vector<T> vertices, std::vector<uint16_t> indices);

	void initializeGlTextures();

	void initializeGlEffects();

	void initializeGlMeshes();
	Mesh& getMesh(GEOMETRY_BUFFER_ID id) { return meshes[(int)id]; };

	void initializeGlGeometryBuffers();
	// Initialize the screen texture used as intermediate render target
	// The draw loop first renders to this texture, then it is used for the wind
	// shader
	bool initScreenTexture();

	bool fontInit(const std::string& font_filename, unsigned int font_default_size);

	// Destroy resources associated to one or all entities created by the system
	~RenderSystem();

	// Draw all entities
	void draw();

	mat3 createProjectionMatrix();
    void renderBakedText(std::string text, float x, float y, float scale, 
                                const glm::vec3& color, const glm::mat4& trans, 
                                const mat3* projection_2D);
	void renderText(std::string text, float x, float y, float scale, const glm::vec3& color, const glm::mat4& trans);

	void initParticleSystem();

	void renderParticles(const mat3& projection);

	void drawGridOverlay();

	bool debug = false;

private:
	// Internal drawing functions for each entity type
	void drawTexturedMesh(Entity entity, const mat3& projection);
	void drawToScreen();

	// Window handle
	GLFWwindow* window;

	// Screen texture handles
	GLuint frame_buffer;
	GLuint off_screen_render_buffer_color;
	GLuint off_screen_render_buffer_depth;

	// font elements
	GLuint m_font_shaderProgram;
	GLuint m_font_VAO;
	GLuint m_font_VBO;
	std::map<char, Character> m_ftCharacters;

	// Default VAO for regular geometry rendering
	GLuint m_default_VAO;

	Entity screen_state_entity;
	
	//FPS Counter Init
	double lastTime = 0.0;
    int frameCount = 0;
    double fps = 0.0;

	// particles
	GLuint m_particle_shaderProgram;
	GLuint m_particle_VAO;
	GLuint m_particle_VBO;
	GLuint m_particle_instanceVBO;

	void drawKey();
};

bool loadEffectFromFile(
	const std::string& vs_path, const std::string& fs_path, GLuint& out_program);

std::string readShaderFile(const std::string& filename);