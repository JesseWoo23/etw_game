// internal
#include "world_system.hpp"
#include "render_system.hpp"
#include <SDL.h>

#include <iostream>
#include "tiny_ecs_registry.hpp"
#include "world_system.hpp"


void RenderSystem::drawTexturedMesh(Entity entity,
									const mat3 &projection)
{
	InSpace &inspace = registry.inspaces.get(entity);
	// Transformation code, see Rendering and Transformation in the template
	// specification for more info Incrementally updates transformation matrix,
	// thus ORDER IS IMPORTANT
	Transform transform;
	transform.translate(inspace.position);
	transform.rotate(inspace.angle);
	transform.scale(inspace.scale);
	// !!! TODO A1: add rotation to the chain of transformations, mind the order
	// of transformations

	assert(registry.renderRequests.has(entity));

	const RenderRequest &render_request = registry.renderRequests.get(entity);
	
	const GLuint used_effect_enum = (GLuint)render_request.used_effect;
	assert(used_effect_enum != (GLuint)EFFECT_ASSET_ID::EFFECT_COUNT);
	const GLuint program = (GLuint)effects[used_effect_enum];

	// Setting shaders
	glUseProgram(program);
	gl_has_errors();

	assert(render_request.used_geometry != GEOMETRY_BUFFER_ID::GEOMETRY_COUNT);
	const GLuint vbo = vertex_buffers[(GLuint)render_request.used_geometry];
	const GLuint ibo = index_buffers[(GLuint)render_request.used_geometry];

	// Setting vertex and index buffers
	glBindBuffer(GL_ARRAY_BUFFER, vbo);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ibo);
	gl_has_errors();

	// Input data location as in the vertex buffer
	// std::cout << (int) render_request.used_effect << std::endl;

	if (render_request.used_effect == EFFECT_ASSET_ID::TEXTURED)
	{
		GLint in_position_loc = glGetAttribLocation(program, "in_position");
		GLint in_texcoord_loc = glGetAttribLocation(program, "in_texcoord");
		gl_has_errors();
		assert(in_texcoord_loc >= 0);

		glEnableVertexAttribArray(in_position_loc);
		glVertexAttribPointer(in_position_loc, 3, GL_FLOAT, GL_FALSE,
							  sizeof(TexturedVertex), (void *)0);
		gl_has_errors();

		glEnableVertexAttribArray(in_texcoord_loc);
		glVertexAttribPointer(
			in_texcoord_loc, 2, GL_FLOAT, GL_FALSE, sizeof(TexturedVertex),
			(void *)sizeof(
				vec3)); // note the stride to skip the preceeding vertex position

		// Enabling and binding texture to slot 0
		glActiveTexture(GL_TEXTURE0);
		gl_has_errors();

		assert(registry.renderRequests.has(entity));
		
		GLuint texture_id =
			texture_gl_handles[(GLuint)registry.renderRequests.get(entity).used_texture];

		glBindTexture(GL_TEXTURE_2D, texture_id);
		gl_has_errors();
	}else if (render_request.used_effect == EFFECT_ASSET_ID::WALL_TEXTURE)
	{
		GLint in_position_loc = glGetAttribLocation(program, "in_position");
		GLint in_texcoord_loc = glGetAttribLocation(program, "in_texcoord");
		gl_has_errors();
		assert(in_texcoord_loc >= 0);

		glEnableVertexAttribArray(in_position_loc);
		glVertexAttribPointer(in_position_loc, 3, GL_FLOAT, GL_FALSE,
							  sizeof(TexturedVertex), (void *)0);
		gl_has_errors();

		glEnableVertexAttribArray(in_texcoord_loc);
		glVertexAttribPointer(
			in_texcoord_loc, 2, GL_FLOAT, GL_FALSE, sizeof(TexturedVertex),
			(void *)sizeof(vec3));
		gl_has_errors();

		// Enabling and binding texture to slot 0
		glActiveTexture(GL_TEXTURE0);
		gl_has_errors();

		assert(registry.renderRequests.has(entity));
		GLuint texture_id =
			texture_gl_handles[(GLuint)registry.renderRequests.get(entity).used_texture];

		glBindTexture(GL_TEXTURE_2D, texture_id);
        GLint tile_scale_loc = glGetUniformLocation(program, "tile_scale");
        vec2 tile_scale = inspace.scale / 100.0f;
        glUniform2fv(tile_scale_loc, 1, (float *)&tile_scale);
		gl_has_errors();
    } else if (render_request.used_effect == EFFECT_ASSET_ID::ALPHA_TEXTURED)
	{
		GLint in_position_loc = glGetAttribLocation(program, "in_position");
		GLint in_texcoord_loc = glGetAttribLocation(program, "in_texcoord");
		gl_has_errors();
		assert(in_texcoord_loc >= 0);

		glEnableVertexAttribArray(in_position_loc);
		glVertexAttribPointer(in_position_loc, 3, GL_FLOAT, GL_FALSE,
							  sizeof(TexturedVertex), (void *)0);
		gl_has_errors();

		glEnableVertexAttribArray(in_texcoord_loc);
		glVertexAttribPointer(
			in_texcoord_loc, 2, GL_FLOAT, GL_FALSE, sizeof(TexturedVertex),
			(void *)sizeof(vec3));

		// Enabling and binding texture to slot 0
		glActiveTexture(GL_TEXTURE0);
		gl_has_errors();

		assert(registry.renderRequests.has(entity));

		GLuint texture_id =
			texture_gl_handles[(GLuint)registry.renderRequests.get(entity).used_texture];

		glBindTexture(GL_TEXTURE_2D, texture_id);
		gl_has_errors();
	} else if (render_request.used_effect == EFFECT_ASSET_ID::COLOURED)
	{
		GLint in_position_loc = glGetAttribLocation(program, "in_position");
		GLint in_color_loc = glGetAttribLocation(program, "in_color");
		gl_has_errors();

		glEnableVertexAttribArray(in_position_loc);
		glVertexAttribPointer(in_position_loc, 3, GL_FLOAT, GL_FALSE,
							  sizeof(ColoredVertex), (void *)0);
		gl_has_errors();

		glEnableVertexAttribArray(in_color_loc);
		glVertexAttribPointer(in_color_loc, 3, GL_FLOAT, GL_FALSE,
							  sizeof(ColoredVertex), (void *)sizeof(vec3));
		gl_has_errors();

		// std::cout << in_position_loc << " " << in_color_loc << std::endl;
		// std::cout << "test" << std::endl;
	}
	else
	{
		assert(false && "Type of render request not supported");
	}

	// Getting uniform locations for glUniform* calls
	GLint color_uloc = glGetUniformLocation(program, "fcolor");
	const vec3 color = registry.colors.has(entity) ? registry.colors.get(entity) : vec3(1);
	glUniform3fv(color_uloc, 1, (float *)&color);
	gl_has_errors();

	// Set alpha uniform for ALPHA_TEXTURED shader
	if (render_request.used_effect == EFFECT_ASSET_ID::ALPHA_TEXTURED) {
		GLint alpha_uloc = glGetUniformLocation(program, "falpha");
		const float alpha = registry.opacities.has(entity) ? registry.opacities.get(entity).alpha : 1.0f;
		glUniform1f(alpha_uloc, alpha);
		gl_has_errors();
	}

	// std::cout << color_uloc << std::endl;

	// Get number of indices from index buffer, which has elements uint16_t
	GLint size = 0;
	glGetBufferParameteriv(GL_ELEMENT_ARRAY_BUFFER, GL_BUFFER_SIZE, &size);
	gl_has_errors();

	GLsizei num_indices = size / sizeof(uint16_t);
	// GLsizei num_triangles = num_indices / 3;

	GLint currProgram;
	glGetIntegerv(GL_CURRENT_PROGRAM, &currProgram);
	// Setting uniform values to the currently bound program
	GLuint transform_loc = glGetUniformLocation(currProgram, "transform");
	glUniformMatrix3fv(transform_loc, 1, GL_FALSE, (float *)&transform.mat);
	GLuint projection_loc = glGetUniformLocation(currProgram, "projection");
	glUniformMatrix3fv(projection_loc, 1, GL_FALSE, (float *)&projection);
	gl_has_errors();
	// Drawing of num_indices/3 triangles specified in the index buffer
	glDrawElements(GL_TRIANGLES, num_indices, GL_UNSIGNED_SHORT, nullptr);
	gl_has_errors();
}

void RenderSystem::renderText(std::string text, float x, float y, float scale, const glm::vec3& color, const glm::mat4& trans)
{
	// Enable blending for text rendering
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	glUseProgram(m_font_shaderProgram);

	// Set the texture sampler to use texture unit 0
	GLint text_sampler_location = glGetUniformLocation(m_font_shaderProgram, "text");
	glUniform1i(text_sampler_location, 0);

	GLint textColor_location = glGetUniformLocation(m_font_shaderProgram, "textColor");
	glUniform3f(textColor_location, color.x, color.y, color.z);

	glm::mat4 projection = glm::ortho(0.0f, static_cast<float>(window_width_px), 0.0f, static_cast<float>(window_height_px));
    GLint projection_location = glGetUniformLocation(m_font_shaderProgram, "projection");
    glUniformMatrix4fv(projection_location, 1, GL_FALSE, glm::value_ptr(projection));

	GLint transform_location = glGetUniformLocation(m_font_shaderProgram, "transform");
	glUniformMatrix4fv(transform_location, 1, GL_FALSE, glm::value_ptr(trans));

	glActiveTexture(GL_TEXTURE0);
	glBindVertexArray(m_font_VAO);

	// iterate through all characters
	std::string::const_iterator c;
	for (c = text.begin(); c != text.end(); c++)
	{
		Character ch = m_ftCharacters[*c];

		float xpos = x + ch.Bearing.x * scale;
		float ypos = y - (ch.Size.y - ch.Bearing.y) * scale;

		float w = ch.Size.x * scale;
		float h = ch.Size.y * scale;
		// update VBO for each character
		float vertices[6][4] = {
			{ xpos,     ypos + h,   0.0f, 0.0f },
			{ xpos,     ypos,       0.0f, 1.0f },
			{ xpos + w, ypos,       1.0f, 1.0f },

			{ xpos,     ypos + h,   0.0f, 0.0f },
			{ xpos + w, ypos,       1.0f, 1.0f },
			{ xpos + w, ypos + h,   1.0f, 0.0f }
		};

		// render glyph texture over quad
		glBindTexture(GL_TEXTURE_2D, ch.TextureID);

		// update content of VBO memory
		glBindBuffer(GL_ARRAY_BUFFER, m_font_VBO);
		glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);

		// render quad
		glDrawArrays(GL_TRIANGLES, 0, 6);

		// not advance cursors for next glyph (note that advance is number of 1/64 pixels)
		x += (ch.Advance >> 6) * scale; // bitshift by 6 to get value in pixels (2^6 = 64)
	}

	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(m_default_VAO);
	glBindTexture(GL_TEXTURE_2D, 0);
}

// draw the intermediate texture to the screen, with some distortion to simulate
// water
void RenderSystem::drawToScreen()
{
	// Setting shaders
	// get the water texture, sprite mesh, and program
	glUseProgram(effects[(GLuint)EFFECT_ASSET_ID::WATER]);
	gl_has_errors();
	// Clearing backbuffer
	int w, h;
	glfwGetFramebufferSize(window, &w, &h); // Note, this will be 2x the resolution given to glfwCreateWindow on retina displays
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
	glViewport(0, 0, w, h);
	glDepthRange(0, 10);
	glClearColor(1.f, 0, 0, 1.0);
	glClearDepth(1.f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	gl_has_errors();
	// Enabling alpha channel for textures
	glDisable(GL_BLEND);
	// glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glDisable(GL_DEPTH_TEST);

	// Draw the screen texture on the quad geometry
	glBindBuffer(GL_ARRAY_BUFFER, vertex_buffers[(GLuint)GEOMETRY_BUFFER_ID::SCREEN_TRIANGLE]);
	glBindBuffer(
		GL_ELEMENT_ARRAY_BUFFER,
		index_buffers[(GLuint)GEOMETRY_BUFFER_ID::SCREEN_TRIANGLE]); // Note, GL_ELEMENT_ARRAY_BUFFER associates
																	 // indices to the bound GL_ARRAY_BUFFER
	gl_has_errors();
	const GLuint water_program = effects[(GLuint)EFFECT_ASSET_ID::WATER];

	// Set clock
	GLuint time_uloc = glGetUniformLocation(water_program, "time");
	GLuint dead_timer_uloc = glGetUniformLocation(water_program, "darken_screen_factor");
	glUniform1f(time_uloc, (float)(glfwGetTime() * 10.0f));
	if (registry.players.entities.size() > 0) {
		glUniform1f(dead_timer_uloc, registry.players.components[0].deathProximity);
	}
	else {
		glUniform1f(dead_timer_uloc, 0);
	}

	gl_has_errors();
	// Set the vertex position and vertex texture coordinates (both stored in the
	// same VBO)
	GLint in_position_loc = glGetAttribLocation(water_program, "in_position");
	glEnableVertexAttribArray(in_position_loc);
	glVertexAttribPointer(in_position_loc, 3, GL_FLOAT, GL_FALSE, sizeof(vec3), (void *)0);
	gl_has_errors();

	// Bind our texture in Texture Unit 0
	glActiveTexture(GL_TEXTURE0);

	glBindTexture(GL_TEXTURE_2D, off_screen_render_buffer_color);
	gl_has_errors();
	// Draw
	glDrawElements(
		GL_TRIANGLES, 3, GL_UNSIGNED_SHORT,
		nullptr); // one triangle = 3 vertices; nullptr indicates that there is
				  // no offset from the bound index buffer
	gl_has_errors();
}

void RenderSystem::renderBakedText(std::string text, float x, float y, float scale, 
                               const glm::vec3& color, const glm::mat4& trans, const mat3* projection_2D = nullptr)
{
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glUseProgram(m_font_shaderProgram);

    GLint text_sampler_location = glGetUniformLocation(m_font_shaderProgram, "text");
    glUniform1i(text_sampler_location, 0);

    GLint textColor_location = glGetUniformLocation(m_font_shaderProgram, "textColor");
    glUniform3f(textColor_location, color.x, color.y, color.z);

    glm::mat4 projection = glm::mat4(
        (*projection_2D)[0][0], (*projection_2D)[0][1], 0.0f, (*projection_2D)[0][2],
        (*projection_2D)[1][0], (*projection_2D)[1][1], 0.0f, (*projection_2D)[1][2],
        0.0f, 0.0f, 1.0f, 0.0f,
        (*projection_2D)[2][0], (*projection_2D)[2][1], 0.0f, (*projection_2D)[2][2]
    );
float H = float(720); // e.g. window height

// translate down by H, flip Y, translate back
glm::mat4 translateDown = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, H, 0.0f));
glm::mat4 translateUp   = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, -H, 0.0f));
glm::mat4 flipY = glm::scale(glm::mat4(1.0f), glm::vec3(1.0f, -1.0f, 1.0f));

// Flip about the horizontal line y = H/2 or about bottom (use H as shown)
glm::mat4 flipAboutBottom = translateDown * flipY * translateUp;

// Combine with your transform (apply flip in world space)
glm::mat4 finalTransform = flipAboutBottom * trans;
    // Set BOTH uniforms
    GLint projection_location = glGetUniformLocation(m_font_shaderProgram, "projection");
    glUniformMatrix4fv(projection_location, 1, GL_FALSE, glm::value_ptr(projection));
    
    GLint transform_location = glGetUniformLocation(m_font_shaderProgram, "transform");
    glUniformMatrix4fv(transform_location, 1, GL_FALSE, glm::value_ptr(finalTransform));

    glActiveTexture(GL_TEXTURE0);
    glBindVertexArray(m_font_VAO);

	// iterate through all characters
	std::string::const_iterator c;
	for (c = text.begin(); c != text.end(); c++)
	{
		Character ch = m_ftCharacters[*c];

		float xpos = x + ch.Bearing.x * scale;
		float ypos = y - (ch.Size.y - ch.Bearing.y) * scale;

		float w = ch.Size.x * scale;
		float h = ch.Size.y * scale;
		// update VBO for each character
		float vertices[6][4] = {
			{ xpos,     ypos + h,   0.0f, 0.0f },
			{ xpos,     ypos,       0.0f, 1.0f },
			{ xpos + w, ypos,       1.0f, 1.0f },

			{ xpos,     ypos + h,   0.0f, 0.0f },
			{ xpos + w, ypos,       1.0f, 1.0f },
			{ xpos + w, ypos + h,   1.0f, 0.0f }
		};

		// render glyph texture over quad
		glBindTexture(GL_TEXTURE_2D, ch.TextureID);

		// update content of VBO memory
		glBindBuffer(GL_ARRAY_BUFFER, m_font_VBO);
		glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);

		// render quad
		glDrawArrays(GL_TRIANGLES, 0, 6);

		// not advance cursors for next glyph (note that advance is number of 1/64 pixels)
		x += (ch.Advance >> 6) * scale; // bitshift by 6 to get value in pixels (2^6 = 64)
	}

	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(m_default_VAO);
	glBindTexture(GL_TEXTURE_2D, 0);
}

// Render our game world
// http://www.opengl-tutorial.org/intermediate-tutorials/tutorial-14-render-to-texture/
void RenderSystem::draw()
{
	// Getting size of window
	int w, h;
	glfwGetFramebufferSize(window, &w, &h); // Note, this will be 2x the resolution given to glfwCreateWindow on retina displays

	// First render to the custom framebuffer
	glBindFramebuffer(GL_FRAMEBUFFER, frame_buffer);
	gl_has_errors();
	// Clearing backbuffer
	glViewport(0, 0, w, h);
	glDepthRange(0.00001, 10);
	glClearColor(GLfloat(172 / 255), GLfloat(216 / 255), GLfloat(255 / 255), 1.0);
	glClearDepth(10.f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glDisable(GL_DEPTH_TEST); // native OpenGL does not work with a depth buffer
							  // and alpha blending, one would have to sort
							  // sprites back to front
	gl_has_errors();

	mat3 projection_2D = createProjectionMatrix();
	// Draw all textured meshes that have a position and size component

	for (Entity e : registry.backgrounds.entities) {
		if (registry.renderRequests.has(e)) {
			drawTexturedMesh(e, projection_2D);
		}
	}
	for (Entity e : registry.levelDoors.entities) {
		if (registry.renderRequests.has(e)) {
			drawTexturedMesh(e, projection_2D);
		}
	}
	for (Entity entity : registry.renderRequests.entities)
	{
		if (registry.cages.has(entity) || registry.players.has(entity) || registry.deathPits.has(entity) || registry.pauseScreens.has(entity)
			|| registry.levelDoors.has(entity) || registry.backgrounds.has(entity)) {
			continue;
		}
		// if (!registry.motions.has(entity))
		//	continue;
		//  Note, its not very efficient to access elements indirectly via the entity
		//  albeit iterating through all Sprites in sequence. A good point to optimize
		drawTexturedMesh(entity, projection_2D);
	}

	for (Entity e : registry.players.entities) {
		if (registry.renderRequests.has(e)) {
			drawTexturedMesh(e, projection_2D);
		}
	}
	for (Entity e : registry.cages.entities) {
		if (registry.renderRequests.has(e)) {
			drawTexturedMesh(e, projection_2D);
		}
	}
	for (Entity e : registry.dias.entities) {
		if (registry.renderRequests.has(e)) {
			drawTexturedMesh(e, projection_2D);
		}
	}
	for (Entity e : registry.deathPits.entities) {
		if (registry.renderRequests.has(e)) {
			drawTexturedMesh(e, projection_2D);
		}
	}

	for (Entity e : registry.bakedtexts.entities) {
		if (!registry.bakedtexts.has(e)) {
			continue;
		}
		BakedText& text = registry.bakedtexts.get(e);
        glm::mat4 worldTrans = glm::mat4(1.0f);
        renderBakedText(text.content, text.position.x, text.position.y, 
                    text.scale, text.color, worldTrans, &projection_2D);
	}

	renderParticles(projection_2D);

	drawKey();

	for (Entity e : registry.pauseScreens.entities) {
		if (registry.renderRequests.has(e)) {
			drawTexturedMesh(e, projection_2D);
		}
	}

	// Truely render to the screen
	drawToScreen();

	// FPS counter
	frameCount++;
	double currentTime = glfwGetTime();
	if (currentTime - lastTime >= 1.0) {
		fps = double(frameCount) / (currentTime - lastTime);
		frameCount = 0;
		lastTime = currentTime;

		for (Entity e : registry.texts.entities) {
			if (registry.texts.has(e)) {
				Text &text = registry.texts.get(e);
				if (text.content.find("FPS:") != std::string::npos) {
					text.content = "FPS: " + std::to_string(int(fps));
					break;
				}
			}
		}
	}

	// Render all text
	glm::mat4 trans = glm::mat4(1.0f);
	for (Entity e : registry.texts.entities) {
		if (!registry.texts.has(e)) {
			continue;
		}
		Text& text = registry.texts.get(e);
		bool isFPS = text.content.find("FPS:") != std::string::npos;
		if (isFPS && !showFPS){
			continue;
		}

		renderText(text.content, text.position.x, text.position.y, text.scale, text.color, trans);
	}

	if (debug != false) 
	{
		drawGridOverlay();
	}


	// flicker-free display with a double buffer
	glfwSwapBuffers(window);
	gl_has_errors();
}

mat3 RenderSystem::createProjectionMatrix()
{
	float left = 0.f;
	float top = 0.f;
	float right = (float)window_width_px;
	float bottom = (float)window_height_px;

	vec2 camera_pos = {right / 2, bottom / 2};
	float zoom = 1.f;

	if (registry.camera.size() > 0)
	{
		camera_pos = registry.camera.components[0].position;
		zoom = registry.camera.components[0].zoom;
	}

	float sx = 2.f / (right - left) * zoom;
	float sy = 2.f / (top - bottom) * zoom;
	float tx = -(camera_pos.x * sx);
	float ty = -(camera_pos.y * sy);

	return {{sx, 0.f, 0.f}, {0.f, sy, 0.f}, {tx, ty, 1.f}};
}

void RenderSystem::renderParticles(const mat3& projection)
{
	auto& particles = registry.particles.components;

	if (particles.empty()) {
		return;
	}

	//glDisable(GL_DEPTH_TEST);
	//glEnable(GL_BLEND);
	//glDisable(GL_CULL_FACE);
	//glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	//std::cout << particles.size() << std::endl;

	glUseProgram(m_particle_shaderProgram);

	//std::cout << "TEST1" << std::endl;

	glBindVertexArray(m_particle_VAO);

	glBindBuffer(GL_ARRAY_BUFFER, m_particle_VBO);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 0, (void*) 0);
	glVertexAttribDivisor(0, 0);

	glBindBuffer(GL_ARRAY_BUFFER, m_particle_instanceVBO);
	glBufferSubData(GL_ARRAY_BUFFER, 0, particles.size() * sizeof(Particle), particles.data());

	//std::cout << "TEST2" << std::endl;

	GLint projection_location = glGetUniformLocation(m_particle_shaderProgram, "projection");
	glUniformMatrix3fv(projection_location, 1, GL_FALSE, glm::value_ptr(projection));

	glDrawArraysInstanced(GL_TRIANGLES, 0, 6, particles.size());

	//std::cout << "TEST3" << std::endl;

	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(m_default_VAO);
	glBindTexture(GL_TEXTURE_2D, 0);
}

void RenderSystem::drawGridOverlay()
{
    const float spacing = 100.0f;
    const float label_spacing = 500.0f; // labels every 500 world pixels

    mat3 proj = createProjectionMatrix();

    float right_px = (float)window_width_px;
    float bottom_px = (float)window_height_px;
    vec2 camera_pos = { right_px / 2.f, bottom_px / 2.f };
    float zoom = 1.f;
    if (registry.camera.size() > 0) {
        camera_pos = registry.camera.components[0].position;
        zoom = registry.camera.components[0].zoom;
    }

    float half_world_w = (right_px / (2.0f * zoom));
    float half_world_h = (bottom_px / (2.0f * zoom));

    float left = camera_pos.x - half_world_w;
    float right = camera_pos.x + half_world_w;
    float top = camera_pos.y - half_world_h;
    float bottom = camera_pos.y + half_world_h;

    const GLuint program = effects[(GLuint)EFFECT_ASSET_ID::COLOURED];
    glUseProgram(program);
    gl_has_errors();

    GLint color_uloc = glGetUniformLocation(program, "fcolor");
    vec3 white = {1.f, 1.f, 1.f};
    glUniform3fv(color_uloc, 1, (float *)&white);

    mat3 identity = {{1.f, 0.f, 0.f}, {0.f, 1.f, 0.f}, {0.f, 0.f, 1.f}};
    GLint transform_loc = glGetUniformLocation(program, "transform");
    glUniformMatrix3fv(transform_loc, 1, GL_FALSE, (float *)&identity);

    GLint projection_loc = glGetUniformLocation(program, "projection");
    glUniformMatrix3fv(projection_loc, 1, GL_FALSE, (float *)&proj);
    gl_has_errors();

    std::vector<ColoredVertex> verts;

    int nx = int((right - left) / spacing) + 4;
    int ny = int((bottom - top) / spacing) + 4;
    verts.reserve((nx + ny) * 2);

    float startX = std::floor(left / spacing) * spacing;
    for (float x = startX; x <= right + spacing; x += spacing) {
        verts.push_back({vec3{ x, top, 0.f }, white});
        verts.push_back({vec3{ x, bottom, 0.f }, white});
    }

    float startY = std::floor(top / spacing) * spacing;
    for (float y = startY; y <= bottom + spacing; y += spacing) {
        verts.push_back({vec3{ left, y, 0.f }, white});
        verts.push_back({vec3{ right, y, 0.f }, white});
    }

    if (verts.empty()) return;

    GLuint tmpVBO = 0;
    glGenBuffers(1, &tmpVBO);
    glBindBuffer(GL_ARRAY_BUFFER, tmpVBO);
    glBufferData(GL_ARRAY_BUFFER, verts.size() * sizeof(ColoredVertex), verts.data(), GL_STREAM_DRAW);

    GLint in_position_loc = glGetAttribLocation(program, "in_position");
    GLint in_color_loc = glGetAttribLocation(program, "in_color");
    glEnableVertexAttribArray(in_position_loc);
    glVertexAttribPointer(in_position_loc, 3, GL_FLOAT, GL_FALSE, sizeof(ColoredVertex), (void *)0);
    glEnableVertexAttribArray(in_color_loc);
    glVertexAttribPointer(in_color_loc, 3, GL_FLOAT, GL_FALSE, sizeof(ColoredVertex), (void *)sizeof(vec3));
    gl_has_errors();

    glDisable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glDrawArrays(GL_LINES, 0, (GLsizei)verts.size());
    gl_has_errors();

    glm::mat4 worldTrans = glm::mat4(1.0f);
    glm::vec3 labelColor = glm::vec3(1.0f, 1.0f, 1.0f);
    float textScale = 1.0f;

    float startLabelX = std::floor(left / label_spacing) * label_spacing;
    for (float x = startLabelX; x <= right + label_spacing; x += label_spacing) {
        std::string sx = std::to_string((int)std::round(x));
        renderBakedText(sx, x + 4.0f, 550, textScale, labelColor, worldTrans, &proj);
    }

    float startLabelY = std::floor(top / label_spacing) * label_spacing;
    for (float y = startLabelY; y <= bottom + label_spacing; y += label_spacing) {
        std::string sy = std::to_string((int)std::round(y));
		float flippedY = 2.0f * float(window_height_px) - (y - 4.0f);
        renderBakedText(sy, left + 6.0f, flippedY, textScale, labelColor, worldTrans, &proj);
    }

    glDisableVertexAttribArray(in_position_loc);
    glDisableVertexAttribArray(in_color_loc);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glDeleteBuffers(1, &tmpVBO);
}

void RenderSystem::drawKey() {

	if (registry.players.entities.size() < 1) {
		return;
	}

	Player& player = registry.players.components[0];

	if (!player.has_key) {
		return;
	}

	//std::cout << "Drawing key" << std::endl;

	InSpace is = registry.inspaces.get(registry.players.entities[0]);

	Transform transform;
	transform.translate({ 75, window_height_px - 75});
	transform.scale({ 100, 100 });


	mat3 projection = {
		2.f / 1280.f, 0, 0,
		0, -2.f / 720.f, 0,
		-1, 1, 1
	};

	const GLuint used_effect_enum = (GLuint) EFFECT_ASSET_ID::TEXTURED;
	const GLuint program = (GLuint)effects[used_effect_enum];

	glUseProgram(program);
	gl_has_errors();

	const GLuint vbo = vertex_buffers[(GLuint) GEOMETRY_BUFFER_ID::SPRITE];
	const GLuint ibo = index_buffers[(GLuint) GEOMETRY_BUFFER_ID::SPRITE];

	// Setting vertex and index buffers
	glBindBuffer(GL_ARRAY_BUFFER, vbo);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ibo);
	gl_has_errors();

	GLint in_position_loc = glGetAttribLocation(program, "in_position");
	GLint in_texcoord_loc = glGetAttribLocation(program, "in_texcoord");
	gl_has_errors();
	assert(in_texcoord_loc >= 0);

	glEnableVertexAttribArray(in_position_loc);
	glVertexAttribPointer(in_position_loc, 3, GL_FLOAT, GL_FALSE,
		sizeof(TexturedVertex), (void*)0);
	gl_has_errors();

	glEnableVertexAttribArray(in_texcoord_loc);
	glVertexAttribPointer(
		in_texcoord_loc, 2, GL_FLOAT, GL_FALSE, sizeof(TexturedVertex),
		(void*)sizeof(
			vec3)); // note the stride to skip the preceeding vertex position

	// Enabling and binding texture to slot 0
	glActiveTexture(GL_TEXTURE0);
	gl_has_errors();

	GLuint texture_id =
		texture_gl_handles[(GLuint) TEXTURE_ASSET_ID::KEY];

	glBindTexture(GL_TEXTURE_2D, texture_id);
	gl_has_errors();

	// Getting uniform locations for glUniform* calls
	GLint color_uloc = glGetUniformLocation(program, "fcolor");
	const vec3 color = player.keyCol;
	glUniform3fv(color_uloc, 1, (float*)&color);
	gl_has_errors();

	// std::cout << color_uloc << std::endl;

	// Get number of indices from index buffer, which has elements uint16_t
	GLint size = 0;
	glGetBufferParameteriv(GL_ELEMENT_ARRAY_BUFFER, GL_BUFFER_SIZE, &size);
	gl_has_errors();

	GLsizei num_indices = size / sizeof(uint16_t);
	// GLsizei num_triangles = num_indices / 3;

	GLint currProgram;
	glGetIntegerv(GL_CURRENT_PROGRAM, &currProgram);
	// Setting uniform values to the currently bound program
	GLuint transform_loc = glGetUniformLocation(currProgram, "transform");
	glUniformMatrix3fv(transform_loc, 1, GL_FALSE, (float*)&transform.mat);
	GLuint projection_loc = glGetUniformLocation(currProgram, "projection");
	glUniformMatrix3fv(projection_loc, 1, GL_FALSE, (float*)&projection);
	gl_has_errors();
	// Drawing of num_indices/3 triangles specified in the index buffer
	glDrawElements(GL_TRIANGLES, num_indices, GL_UNSIGNED_SHORT, nullptr);
	gl_has_errors();
}