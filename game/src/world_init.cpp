#include "world_init.hpp"
#include "tiny_ecs_registry.hpp"
#include <iostream>

std::vector<Triangle> loadMesh(std::string obj_path) {
	std::vector<vec3> vertices;
	std::vector<Triangle> triangles;

	FILE* file = fopen(obj_path.c_str(), "r");
	if (file == NULL) {
		std::cerr << "Impossible to open the file ! Are you in the right path ? See Tutorial 1 for details" << std::endl;
		getchar();
		return triangles;
	}

	std::string line;

	while (1) {
		char lineHeader[128];
		// read the first word of the line
		int res = fscanf(file, "%s", lineHeader);
		if (res == EOF)
			break;

		if (strcmp(lineHeader, "v") == 0) {
			vec3 vertex;
			int matches = fscanf(file, "%f %f %f\n", &vertex.x, &vertex.y, &vertex.z);
			vertices.push_back(vertex);
		}
		else if (strcmp(lineHeader, "f") == 0) {
			std::string vertex1, vertex2, vertex3;
			unsigned int vertexIndex[3], normalIndex[3], uvIndex[3];

			int matches = fscanf(file, "%d %d %d\n", &vertexIndex[0], &vertexIndex[1], &vertexIndex[2]);

			Triangle t;
			t.v0 = vertices[vertexIndex[0]];
			t.v1 = vertices[vertexIndex[1]];
			t.v2 = vertices[vertexIndex[2]];

			triangles.push_back(t);
		}
		else {
			// Probably a comment, eat up the rest of the line
			char stupidBuffer[1000];
			fgets(stupidBuffer, 1000, file);
		}
	}
	fclose(file);
	return triangles;
}

Entity createRocket(RenderSystem *renderer, vec2 start, float end, float acceleration, float up_speed, float down_speed)
{
	// Reserve en entity
	auto entity = Entity();

	Mesh &mesh = renderer->getMesh(GEOMETRY_BUFFER_ID::SPRITE);
	registry.meshPtrs.emplace(entity, &mesh);

	auto &motion = registry.motions.emplace(entity);
	motion.velocity = {0, -up_speed};

	auto &inspace = registry.inspaces.emplace(entity);
	inspace.angle = 0.f;
	inspace.position = {start.x + ROCKET_WIDTH / 2, start.y + ROCKET_HEIGHT / 2};
	inspace.scale = vec2({-ROCKET_WIDTH, ROCKET_HEIGHT});

	auto &terrain = registry.terrains.emplace(entity);
	terrain.bottomRight = {start.x + ROCKET_WIDTH, start.y + ROCKET_HEIGHT};
	terrain.upLeft = {start.x, start.y};

	auto &rocket = registry.rockets.emplace(entity);
    rocket.start_y = start.y;
    rocket.end_y = end;
    rocket.acceleration = acceleration;
    rocket.up_speed = -up_speed;
    rocket.down_speed = down_speed;
    rocket.final_speed = -(((start.y - end) * acceleration) + up_speed) / 40;

	registry.renderRequests.insert(
		entity,
		{TEXTURE_ASSET_ID::ROCKET,
		 EFFECT_ASSET_ID::TEXTURED,
		 GEOMETRY_BUFFER_ID::SPRITE});

	return entity;
}

Entity createKillerBrick(RenderSystem *renderer, vec2 ul, vec2 br)
{
   	// Reserve en entity
	auto entity = Entity();

	// Store a reference to the potentially re-used mesh object
	Mesh &mesh = renderer->getMesh(GEOMETRY_BUFFER_ID::TERRAIN);
	registry.meshPtrs.emplace(entity, &mesh);

	float midX = (ul.x + br.x) / 2;
	float midY = (ul.y + br.y) / 2;

	auto &inspace = registry.inspaces.emplace(entity);
	inspace.angle = 0.f;
	inspace.position = {midX, midY};

	auto &terrain = registry.terrains.emplace(entity);
	terrain.bottomRight = br;
	terrain.upLeft = ul;

    registry.deadlys.emplace(entity);

	// Setting initial values, scale is negative to make it face the opposite way
	inspace.scale = vec2({br.x - ul.x, br.y - ul.y});
    registry.colors.emplace(entity, vec3(1.0, 0.0, 0.0));
	// std::cout << inspace.scale.x << " " << inspace.scale.y << std::endl;

	registry.renderRequests.insert(
		entity,
		{TEXTURE_ASSET_ID::HAZARD_1,
		 EFFECT_ASSET_ID::WALL_TEXTURE,
		 GEOMETRY_BUFFER_ID::SPRITE});

	auto& anim = registry.animations.emplace(entity);
	anim.frames = { TEXTURE_ASSET_ID::HAZARD_1,
					TEXTURE_ASSET_ID::HAZARD_2,
					TEXTURE_ASSET_ID::HAZARD_3 };
	anim.frame_duration_ms = 300.0f;
	anim.timer_ms = 0.f;
	anim.current_frame = 0;
	anim.looping = true;

	return entity;
}

Entity createTerrain(RenderSystem *renderer, vec2 ul, vec2 br)
{
	// Reserve en entity
	auto entity = Entity();

	// Store a reference to the potentially re-used mesh object
	Mesh &mesh = renderer->getMesh(GEOMETRY_BUFFER_ID::TERRAIN);
	registry.meshPtrs.emplace(entity, &mesh);

	float midX = (ul.x + br.x) / 2;
	float midY = (ul.y + br.y) / 2;

	auto &inspace = registry.inspaces.emplace(entity);
	inspace.angle = 0.f;
	inspace.position = {midX, midY};

	auto &terrain = registry.terrains.emplace(entity);
	terrain.bottomRight = br;
	terrain.upLeft = ul;

	// Setting initial values, scale is negative to make it face the opposite way
	inspace.scale = vec2({br.x - ul.x, br.y - ul.y});

	// std::cout << inspace.scale.x << " " << inspace.scale.y << std::endl;

	registry.renderRequests.insert(
		entity,
		{TEXTURE_ASSET_ID::DUNGEON,
		 EFFECT_ASSET_ID::WALL_TEXTURE,
		 GEOMETRY_BUFFER_ID::SPRITE});

	return entity;
}
// door_id should be unique per door, only 2 door_id UNLESS we want trap levels 
Entity createLevelDoor(RenderSystem *renderer, vec2 position, vec3 color, int next_level, int door_id ) // can also be int for level number
{
	// Reserve en entity
	auto entity = Entity();

	// Store a reference to the potentially re-used mesh object
	Mesh &mesh = renderer->getMesh(GEOMETRY_BUFFER_ID::SPRITE);
	registry.meshPtrs.emplace(entity, &mesh);

	auto &c = registry.colors.emplace(entity);
	c.r = color.r;
	c.g = color.g;
	c.b = color.b;

	auto &levelDoor = registry.levelDoors.emplace(entity);
	levelDoor.next_level = next_level;
	levelDoor.id = door_id;

	auto &inspace = registry.inspaces.emplace(entity);
	inspace.angle = 0.f;
	inspace.position = position;

	inspace.scale = vec2({DOOR_WIDTH, DOOR_HEIGHT});
	registry.renderRequests.insert(
		entity,
		{TEXTURE_ASSET_ID::DOOR_CLOSED,
		 EFFECT_ASSET_ID::TEXTURED,
		 GEOMETRY_BUFFER_ID::SPRITE});

	return entity;
}

Entity createCrab(RenderSystem *renderer, vec2 position)
{
	// Reserve en entity
	auto entity = Entity();

	// Store a reference to the potentially re-used mesh object
	Mesh& mesh = renderer->getMesh(GEOMETRY_BUFFER_ID::SPRITE);
	registry.meshPtrs.emplace(entity, &mesh);
	//auto &c = registry.colors.emplace(entity);
	//c.r = 1.0f;
	//c.g = 0;
	//c.b = 0;

	// Initialize the position, scale, and physics components
	auto &motion = registry.motions.emplace(entity);
	auto &is = registry.inspaces.emplace(entity);
	is.angle = 0.f;
	motion.velocity = {-80, 0};
	is.position = position;

	auto &terrain = registry.terrains.emplace(entity);
	terrain.bottomRight = {position.x + (std::abs(CRAB_WIDTH) / 2), position.y + (std::abs(CRAB_HEIGHT) / 2)};
	terrain.upLeft = {position.x - (std::abs(CRAB_WIDTH) / 2), position.y - (std::abs(CRAB_HEIGHT) / 2)};

	registry.crabs.emplace(entity);

	// Setting initial values, scale is negative to make it face the opposite way
	is.scale = vec2({CRAB_WIDTH, CRAB_HEIGHT});

	registry.renderRequests.insert(
		entity,
		{ TEXTURE_ASSET_ID::CRAB_1,
		 EFFECT_ASSET_ID::TEXTURED,
		 GEOMETRY_BUFFER_ID::SPRITE });

	auto& anim = registry.animations.emplace(entity);
	anim.frames = { TEXTURE_ASSET_ID::CRAB_1,
					TEXTURE_ASSET_ID::CRAB_2 };
	anim.frame_duration_ms = 150.f;
	anim.timer_ms = 0.f;
	anim.current_frame = 0;
	anim.looping = true;

	CMesh& cm = registry.meshes.emplace(entity);

	cm.triangles = loadMesh(mesh_path("crab.obj"));

	return entity;
}

Entity createAggroCrab(RenderSystem* renderer, vec2 position)
{
	// Reserve en entity
	auto entity = Entity();

	// Store a reference to the potentially re-used mesh object
	Mesh& mesh = renderer->getMesh(GEOMETRY_BUFFER_ID::SPRITE);
	registry.meshPtrs.emplace(entity, &mesh);
	auto& c = registry.colors.emplace(entity);
	c.r = 1.0f;
	c.g = 1.0;
	c.b = 1.0f;

	// Initialize the position, scale, and physics components
	auto& motion = registry.motions.emplace(entity);
	auto& is = registry.inspaces.emplace(entity);
	is.angle = 0.f;
	motion.velocity = { -80, 0 };
	is.position = position;

	auto& terrain = registry.terrains.emplace(entity);
	terrain.bottomRight = { position.x + (std::abs(CRAB_WIDTH) / 2), position.y + (std::abs(CRAB_HEIGHT) / 2) };
	terrain.upLeft = { position.x - (std::abs(CRAB_WIDTH) / 2), position.y - (std::abs(CRAB_HEIGHT) / 2) };

	registry.crabs.emplace(entity);
	registry.aggros.emplace(entity);

	// Setting initial values, scale is negative to make it face the opposite way
	is.scale = vec2({ CRAB_WIDTH, CRAB_HEIGHT });

	registry.renderRequests.insert(
		entity,
		{ TEXTURE_ASSET_ID::ACRAB_1,
		 EFFECT_ASSET_ID::TEXTURED,
		 GEOMETRY_BUFFER_ID::SPRITE });

	auto& anim = registry.animations.emplace(entity);
	anim.frames = { TEXTURE_ASSET_ID::ACRAB_1,
					TEXTURE_ASSET_ID::ACRAB_2 };
	anim.frame_duration_ms = 150.f;
	anim.timer_ms = 0.f;
	anim.current_frame = 0;
	anim.looping = true;

	CMesh& cm = registry.meshes.emplace(entity);

	cm.triangles = loadMesh(mesh_path("crab.obj"));

	return entity;
}

Entity createTurtle(RenderSystem *renderer, vec2 position)
{
	auto entity = Entity();

	Mesh& mesh = renderer->getMesh(GEOMETRY_BUFFER_ID::SPRITE);
	registry.meshPtrs.emplace(entity, &mesh);

	auto &motion = registry.motions.emplace(entity);
	auto &is = registry.inspaces.emplace(entity);

	is.angle = 0.f;
	motion.velocity = {-80, 0};
	is.position = position;

	auto &terrain = registry.terrains.emplace(entity);
	terrain.bottomRight = {position.x + (std::abs(TURTLE_WIDTH) / 2), position.y + (std::abs(TURTLE_HEIGHT) / 2)};
	terrain.upLeft = {position.x - (std::abs(TURTLE_WIDTH) / 2), position.y - (std::abs(TURTLE_HEIGHT) / 2)};

	// Add turtle component - starts in safe state
	Turtle& turtle = registry.turtles.emplace(entity);
	turtle.is_dangerous = false;
	turtle.state_timer_ms = turtle.safe_duration_ms;

	// Setting initial values
	is.scale = vec2({TURTLE_WIDTH, TURTLE_HEIGHT});

	registry.renderRequests.insert(
		entity,
		{ TEXTURE_ASSET_ID::TURTLE_SAFE_1,
		 EFFECT_ASSET_ID::TEXTURED,
		 GEOMETRY_BUFFER_ID::SPRITE });

	auto& anim = registry.animations.emplace(entity);
	anim.frames = { TEXTURE_ASSET_ID::TURTLE_SAFE_1,
					TEXTURE_ASSET_ID::TURTLE_SAFE_2,
					TEXTURE_ASSET_ID::TURTLE_SAFE_3
					};
	anim.frame_duration_ms = 150.f;
	anim.timer_ms = 0.f;
	anim.current_frame = 0;
	anim.looping = true;

	CMesh& cm = registry.meshes.emplace(entity);
	Triangle t1, t2;
	// Use normalized coordinates (-1 to 1), will be scaled by entity scale
	t1.v0 = vec3(-1.0f, -1.0f, 0.0f);
	t1.v1 = vec3(1.0f, -1.0f, 0.0f);
	t1.v2 = vec3(1.0f, 1.0f, 0.0f);

	t2.v0 = vec3(-1.0f, -1.0f, 0.0f);
	t2.v1 = vec3(1.0f, 1.0f, 0.0f);
	t2.v2 = vec3(-1.0f, 1.0f, 0.0f);

	cm.triangles.push_back(t1);
	cm.triangles.push_back(t2);

	return entity;
}

Entity createPlayer(RenderSystem *renderer, vec2 position)
{
	// Reserve en entity
	auto entity = Entity();
	Mesh &mesh = renderer->getMesh(GEOMETRY_BUFFER_ID::SPRITE);
	registry.meshPtrs.emplace(entity, &mesh);

	// Initialize the position, scale, and physics components
	auto &motion = registry.motions.emplace(entity);
	auto &inspace = registry.inspaces.emplace(entity);
	inspace.angle = 0.f;
	motion.velocity = {0, 0};
	inspace.position = position;

    
	auto &c = registry.colors.emplace(entity);
	c.r = 1.0f;
	c.g = 1.0f;
	c.b = 1.0f;

	// Setting initial values
	inspace.scale = vec2({GLOBAL_PIXEL_SCALE, GLOBAL_PIXEL_SCALE});

	Player& player = registry.players.emplace(entity);
    player.current_item = { NONE, {} };
	registry.renderRequests.insert(
		entity,
		{TEXTURE_ASSET_ID::PLAYER_IDLE,
		 EFFECT_ASSET_ID::TEXTURED,
		 GEOMETRY_BUFFER_ID::SPRITE});

	auto &anim = registry.animations.emplace(entity);
	anim.frames = { TEXTURE_ASSET_ID::PLAYER_RUN1,
					TEXTURE_ASSET_ID::PLAYER_RUN2 };
	anim.frame_duration_ms = 100.f;
	anim.timer_ms = 0.f;
	anim.current_frame = 0;
	anim.looping = true;

	ParticleEmitter& wallSlideEmitter = registry.particleEmitters.emplace(entity);

	wallSlideEmitter.lifespan = 9999999.f;  // lives as long as the player
	wallSlideEmitter.rate = 0.f;            // off by default
	wallSlideEmitter.radius = 10.f;
	wallSlideEmitter.fromPoint = false;
	wallSlideEmitter.spread = true;
	wallSlideEmitter.spreadPower = 20.f;
	wallSlideEmitter.pvelocity = {0.f, 80.f};  // downward drift
	wallSlideEmitter.pcolour = {0.75f, 0.75f, 0.75f, 0.8f}; // dusty light grey
	wallSlideEmitter.plifespan = 250.f;
	wallSlideEmitter.psize = 5.f;
	wallSlideEmitter.accum = 0.f;

	return entity;
}

Entity createCamera(vec2 position, float zoom)
{
	auto entity = Entity();
	registry.camera.emplace(entity);

	auto &camera = registry.camera.get(entity);
	camera.position = position;
	camera.zoom = zoom;
	camera.zoom_timer_ms = 0.f;

	return entity;
}

Entity createKey(RenderSystem *renderer, vec2 position, int id, vec3 color)
{
	auto entity = Entity();

	Mesh &mesh = renderer->getMesh(GEOMETRY_BUFFER_ID::SPRITE);
	registry.meshPtrs.emplace(entity, &mesh);

	auto &inspace = registry.inspaces.emplace(entity);
	inspace.angle = 0.f;
	inspace.position = position;
	inspace.scale = vec2({100.f, 100.f});

	auto &key = registry.keys.emplace(entity);
	key.color = color;
	key.id = id;

	registry.colors.emplace(entity, color);

	registry.renderRequests.insert(
		entity,
		{TEXTURE_ASSET_ID::KEY,
		 EFFECT_ASSET_ID::TEXTURED,
		 GEOMETRY_BUFFER_ID::SPRITE});

	return entity;
}

Entity createButton(RenderSystem *renderer, vec2 position, int id, vec3 color)
{
	auto entity = Entity();

	Mesh &mesh = renderer->getMesh(GEOMETRY_BUFFER_ID::SPRITE);
	registry.meshPtrs.emplace(entity, &mesh);

	auto &inspace = registry.inspaces.emplace(entity);
	inspace.angle = 0.f;
	inspace.position = position;
	inspace.scale = vec2({BUTTON_WIDTH, BUTTON_HEIGHT});

	auto &button = registry.buttons.emplace(entity);
	button.color = color;
	button.id = id;

	registry.colors.emplace(entity, color);

	registry.renderRequests.insert(
		entity,
		{TEXTURE_ASSET_ID::BUTTON_UP,
		 EFFECT_ASSET_ID::TEXTURED,
		 GEOMETRY_BUFFER_ID::SPRITE});

	return entity;
}

Entity createDoor(RenderSystem *renderer, vec2 ul, vec2 br, int button_id, vec3 color, float open_speed, float close_speed)
{
	auto entity = Entity();

	Mesh &mesh = renderer->getMesh(GEOMETRY_BUFFER_ID::TERRAIN);
	registry.meshPtrs.emplace(entity, &mesh);

	float midX = (ul.x + br.x) / 2;
	float midY = (ul.y + br.y) / 2;

	auto &inspace = registry.inspaces.emplace(entity);
	inspace.angle = 0.f;
	inspace.position = {midX, midY};
	inspace.scale = {br.x - ul.x, br.y - ul.y};

	auto &door = registry.doors.emplace(entity);
	door.is_locked = true;
	door.button_id = button_id;
    door.open_speed = open_speed;
    door.close_speed = close_speed;
    door.midY = midY;
    door.offset = ul.y;
    door.length = br.y - ul.y;
	// Add terrain component to make it a physical barrier
	auto &terrain = registry.terrains.emplace(entity);
	terrain.upLeft = ul;
	terrain.bottomRight = br;

	registry.colors.emplace(entity, color);

	Motion& m = registry.motions.emplace(entity);
	m.velocity = { 0, 0 };

	registry.renderRequests.insert(
		entity,
		{TEXTURE_ASSET_ID::DOOR,
		 EFFECT_ASSET_ID::WALL_TEXTURE,
		 GEOMETRY_BUFFER_ID::SPRITE});

	return entity;
}

Entity createGate(RenderSystem *renderer, vec2 ul, vec2 br, int key_id, vec3 color)
{
	auto entity = Entity();

	Mesh &mesh = renderer->getMesh(GEOMETRY_BUFFER_ID::SPRITE);
	registry.meshPtrs.emplace(entity, &mesh);

	float midX = (ul.x + br.x) / 2;
	float midY = (ul.y + br.y) / 2;

	auto &inspace = registry.inspaces.emplace(entity);
	inspace.angle = 0.f;
	inspace.position = {midX, midY};
	inspace.scale = {br.x - ul.x, br.y - ul.y};

	auto &gate = registry.gates.emplace(entity);
	gate.is_locked = true;
	gate.key_id = key_id;

	// Add terrain component to make it a physical barrier
	auto &terrain = registry.terrains.emplace(entity);
	terrain.upLeft = ul;
	terrain.bottomRight = br;

	registry.colors.emplace(entity, color);

	registry.renderRequests.insert(
		entity,
		{TEXTURE_ASSET_ID::KEY_DOOR,
		 EFFECT_ASSET_ID::WALL_TEXTURE,
		 GEOMETRY_BUFFER_ID::SPRITE});

	return entity;
}

Entity createPauseScreen(RenderSystem *renderer, vec2 position)
{
	auto entity = Entity();
  
	InSpace &inspace = registry.inspaces.emplace(entity);
	inspace.position = position;
	inspace.angle = 0.f;
	inspace.scale = vec2({1280, 640});

	registry.pauseScreens.emplace(entity);

	registry.renderRequests.insert(
		entity,
		{ TEXTURE_ASSET_ID::PAUSE2,
		 EFFECT_ASSET_ID::TEXTURED,
		 GEOMETRY_BUFFER_ID::SPRITE });

	return entity;
}

Entity createBackground(RenderSystem* renderer, float parallax, float darken, float height, float width)
{
	auto entity = Entity();

	Mesh& mesh = renderer->getMesh(GEOMETRY_BUFFER_ID::TERRAIN);
	registry.meshPtrs.emplace(entity, &mesh);

	InSpace& inspace = registry.inspaces.emplace(entity);
	inspace.position = { window_width_px / 2.0f, (window_height_px / 2.0f) - (window_height_px / 8)};
	inspace.angle = 0.f;
	inspace.scale = vec2({ width, height});

	Background& b = registry.backgrounds.emplace(entity);
	b.parallax = parallax;

	registry.colors.emplace(entity, vec3(darken, darken, darken));

	registry.renderRequests.insert(
		entity,
		{ TEXTURE_ASSET_ID::BACKGROUND,
		 EFFECT_ASSET_ID::WALL_TEXTURE,
		 GEOMETRY_BUFFER_ID::SPRITE });

	return entity;
}

Entity createItem(RenderSystem* renderer, vec2 position, enum ItemType type)
{
   	auto entity = Entity();

	Mesh& mesh = renderer->getMesh(GEOMETRY_BUFFER_ID::SPRITE);
	registry.meshPtrs.emplace(entity, &mesh);

	InSpace& inspace = registry.inspaces.emplace(entity);
	inspace.angle = 0.f;
	inspace.position = position;
	inspace.scale = vec2({40.f,40.f});

	Item& item = registry.items.emplace(entity);
    item.base_y = position.y;
    TEXTURE_ASSET_ID texture_id;
	item.type = type;
    if (type == HOURGLASS) {
        item.item.hg.freeze_time = 2000.f;
        texture_id = TEXTURE_ASSET_ID::HOURGLASS;
    } else if (type == FIREBALL) {
        item.item.fb.shots = 3;
        texture_id = TEXTURE_ASSET_ID::CIRCLET;
    } else if (type == JUMPER) {
        texture_id = TEXTURE_ASSET_ID::JUMPER;
    }

	registry.renderRequests.insert(
		entity,
		{ texture_id,
		 EFFECT_ASSET_ID::TEXTURED,
		 GEOMETRY_BUFFER_ID::SPRITE });

	return entity; 
}

Entity createCoin(RenderSystem* renderer, vec2 position)
{
	auto entity = Entity();

	Mesh& mesh = renderer->getMesh(GEOMETRY_BUFFER_ID::SPRITE);
	registry.meshPtrs.emplace(entity, &mesh);

	InSpace& inspace = registry.inspaces.emplace(entity);
	inspace.angle = 0.f;
	inspace.position = { position.x + 5, position.y + 5};
	inspace.scale = vec2({30, 30});

	Coin& coin = registry.coins.emplace(entity);
	coin.base_y = position.y;  // Store the initial Y position as the base

	registry.renderRequests.insert(
		entity,
		{ TEXTURE_ASSET_ID::COIN,
		 EFFECT_ASSET_ID::TEXTURED,
		 GEOMETRY_BUFFER_ID::SPRITE });

	return entity;
}

Entity createBat(RenderSystem* renderer, vec2 start, vec2 end, vec2 hit)
{
	// Reserve en entity
	auto entity = Entity();

	// Store a reference to the potentially re-used mesh object
	Mesh &mesh = renderer->getMesh(GEOMETRY_BUFFER_ID::TERRAIN);
	registry.meshPtrs.emplace(entity, &mesh);
	//auto &c = registry.colors.emplace(entity);
	//c.r = 1.0f;
	//c.g = 0;
	//c.b = 0;

	// Initialize the position, scale, and physics components
	auto &motion = registry.motions.emplace(entity);
	auto &is = registry.inspaces.emplace(entity);
	is.angle = 0.f;
	motion.velocity = {-80, 0};
	is.position = start;

	auto &terrain = registry.terrains.emplace(entity);
	terrain.bottomRight = {start.x + (std::abs(CRAB_WIDTH) / 2), start.y + (std::abs(CRAB_HEIGHT) / 2)};
	terrain.upLeft = {start.x - (std::abs(CRAB_WIDTH) / 2), start.y - (std::abs(CRAB_HEIGHT) / 2)};

	Bat& bat = registry.bats.emplace(entity);
    bat.a = start;
    bat.b = end;
    bat.c = hit;

	// Setting initial values, scale is negative to make it face the opposite way
	is.scale = vec2({CRAB_WIDTH, CRAB_HEIGHT});

	registry.renderRequests.insert(
		entity,
		{ TEXTURE_ASSET_ID::BAT_1,
		 EFFECT_ASSET_ID::TEXTURED,
		 GEOMETRY_BUFFER_ID::SPRITE });

	auto& anim = registry.animations.emplace(entity);
	anim.frames = { TEXTURE_ASSET_ID::BAT_1,
					TEXTURE_ASSET_ID::BAT_2 };

	anim.frame_duration_ms = 150.f;
	anim.timer_ms = 0.f;
	anim.current_frame = 0;
	anim.looping = true;


	CMesh& cm = registry.meshes.emplace(entity);
	cm.triangles = loadMesh(mesh_path("bat.obj"));

	//std::cout << cm.triangles.size() << std::endl;

	return entity;
}

Entity createText(const std::string& content, float scale, vec2 position, vec3 color)
{
	auto entity = Entity();

	// create a Text component
	Text& text = registry.texts.emplace(entity);
	text.content = content;
	text.scale = scale;
	text.position = position;
	text.color = color;

	return entity;
}

Entity createCage(RenderSystem* renderer, vec2 player)
{
	auto tentity = Entity();

	// create a Text component
	BakedText& text = registry.bakedtexts.emplace(tentity);
	text.content = "The wizard's gone!";
	text.scale = 0.65f;
	text.position = { player.x + 15, player.y + 52 };
	//text.color = color;

    registry.dias.emplace(tentity);


	auto centity = Entity();


	Mesh& cmesh = renderer->getMesh(GEOMETRY_BUFFER_ID::SPRITE);
	registry.meshPtrs.emplace(centity, &cmesh);

	InSpace& cinspace = registry.inspaces.emplace(centity);
	cinspace.angle = 0.f;
	cinspace.position = { player.x + 105, player.y - 10 };
	cinspace.scale = vec2({210, 90});
    registry.dias.emplace(centity);
    auto& cmotion = registry.motions.emplace(centity);
    cmotion.velocity = {0, 0};
	registry.renderRequests.insert(
		centity,
		{ TEXTURE_ASSET_ID::DIALOGUE,
		 EFFECT_ASSET_ID::TEXTURED,
		 GEOMETRY_BUFFER_ID::SPRITE });



	auto entity = Entity();



	Mesh& mesh = renderer->getMesh(GEOMETRY_BUFFER_ID::SPRITE);
	registry.meshPtrs.emplace(entity, &mesh);

	InSpace& inspace = registry.inspaces.emplace(entity);
	inspace.angle = 0.f;
	inspace.position = { player.x, player.y };
	inspace.scale = vec2({80, 80});

    auto& motion = registry.motions.emplace(entity);
    motion.velocity = {0, 0};
    Cage& cage = registry.cages.emplace(entity);
	registry.renderRequests.insert(
		entity,
		{ TEXTURE_ASSET_ID::CAGE,
		 EFFECT_ASSET_ID::TEXTURED,
		 GEOMETRY_BUFFER_ID::SPRITE });

	auto& anim = registry.animations.emplace(entity);
	anim.frames = { TEXTURE_ASSET_ID::CAGE,
					TEXTURE_ASSET_ID::CAGE2,
                TEXTURE_ASSET_ID::CAGE3,
            TEXTURE_ASSET_ID::CAGE4,
        TEXTURE_ASSET_ID::CAGE5 };

	anim.frame_duration_ms = 20.f;
	anim.timer_ms = 0.f;
	anim.current_frame = 0;
	anim.looping = false;
	return entity;
}

Entity createGolem(RenderSystem* renderer, vec2 position)
{
	// Reserve en entity
	auto entity = Entity();

	// Store a reference to the potentially re-used mesh object
	Mesh& mesh = renderer->getMesh(GEOMETRY_BUFFER_ID::SPRITE);
	registry.meshPtrs.emplace(entity, &mesh);
	auto& c = registry.colors.emplace(entity);
	c.r = 1.0f;
	c.g = 1.0f;
	c.b = 1.0f;

	// Initialize the position, scale, and physics components
	auto& motion = registry.motions.emplace(entity);
	auto& is = registry.inspaces.emplace(entity);
	is.angle = 0.f;
	motion.velocity = { -40, 0 };
	is.position = position;

	auto& terrain = registry.terrains.emplace(entity);
	terrain.bottomRight = { position.x + (std::abs(GOLEM_WIDTH) / 2), position.y + (std::abs(GOLEM_HEIGHT) / 2) };
	terrain.upLeft = { position.x - (std::abs(GOLEM_WIDTH) / 2), position.y - (std::abs(GOLEM_HEIGHT) / 2) };

	registry.aggros.emplace(entity);
	registry.golems.emplace(entity);

	// Setting initial values, scale is negative to make it face the opposite way
	is.scale = vec2({ GOLEM_WIDTH, GOLEM_HEIGHT });

	registry.renderRequests.insert(
		entity,
		{ TEXTURE_ASSET_ID::GOLEM_WALK1,
		 EFFECT_ASSET_ID::TEXTURED,
		 GEOMETRY_BUFFER_ID::SPRITE });

	auto& anim = registry.animations.emplace(entity);
	anim.frames = { TEXTURE_ASSET_ID::GOLEM_WALK1,
					TEXTURE_ASSET_ID::GOLEM_WALK2 };
	anim.frame_duration_ms = 150.f;
	anim.timer_ms = 0.f;
	anim.current_frame = 0;
	anim.looping = true;

	return entity;
}

Entity createBakedText(const std::string& content, float scale, vec2 position, vec3 color)
{
	auto entity = Entity();

	// create a Text component
	BakedText& text = registry.bakedtexts.emplace(entity);
	text.content = content;
	text.scale = scale;
	text.position = position;
	text.color = color;

	return entity;
}

Entity createDeathPit(RenderSystem *renderer, float y, float speed)
{
	auto entity = Entity();
	Mesh &mesh = renderer->getMesh(GEOMETRY_BUFFER_ID::TERRAIN);
	registry.meshPtrs.emplace(entity, &mesh);
	auto &inspace = registry.inspaces.emplace(entity);
	auto &deathpit = registry.deathPits.emplace(entity);
	deathpit.speed = speed;
	auto &motion = registry.motions.emplace(entity);
	motion.velocity = {0, speed};

	float height = window_height_px * 2;

	inspace.position = {window_width_px / 2, y - 550};
	inspace.scale = vec2({ (float)window_width_px, (float)window_height_px });

	auto& c = registry.colors.emplace(entity);

	c = { 1, 1, 1 };

	registry.renderRequests.insert(
		entity,
		{ TEXTURE_ASSET_ID::PIT1,
		 EFFECT_ASSET_ID::TEXTURED,
		 GEOMETRY_BUFFER_ID::SPRITE });

	auto& anim = registry.animations.emplace(entity);
	anim.frames = { TEXTURE_ASSET_ID::PIT1,
					TEXTURE_ASSET_ID::PIT2};
	anim.frame_duration_ms = 1000.0f;
	anim.timer_ms = 0.f;
	anim.current_frame = 0;
	anim.looping = true;

	return entity;
}

Entity createParticleEmitter(RenderSystem* renderer, vec2 position, float lifespan, float radius, float rate, bool fromPoint, bool spread, float spreadPower, vec2 pvelocity, vec4 pcolour, float plifespan, float psize) {
	auto entity = Entity();

	ParticleEmitter& pe = registry.particleEmitters.emplace(entity);
	pe.position = position;
	pe.lifespan = lifespan;
	pe.radius = radius;
	pe.rate = rate;
	pe.accum = 0;
	pe.fromPoint = fromPoint;
	pe.spread = spread;
	pe.spreadPower = spreadPower;
	pe.pvelocity = pvelocity;
	pe.pcolour = pcolour;
	pe.plifespan = plifespan;
	pe.psize = psize;


	return entity;
}

Entity createParticle(RenderSystem* renderer, vec2 position, vec2 velocity, vec4 colour, float lifespan, float size) {
	auto entity = Entity();

	Particle& p = registry.particles.emplace(entity);

	p.position = position;
	p.velocity = velocity;
	p.colour = colour;
	p.lifespan = lifespan;
	p.size = size;

	return entity;
}

Entity createTitleScreen(RenderSystem* renderer, vec2 position)
{
    auto entity = Entity();

    Mesh &mesh = renderer->getMesh(GEOMETRY_BUFFER_ID::SPRITE);
    registry.meshPtrs.emplace(entity, &mesh);

    InSpace &inspace = registry.inspaces.emplace(entity);
    inspace.angle = 0.f;
    inspace.position = position;
    inspace.scale = vec2({ (float)window_width_px, (float)window_height_px });

    registry.renderRequests.insert(
        entity,
        {TEXTURE_ASSET_ID::TITLE_SCREEN,
         EFFECT_ASSET_ID::TEXTURED,
         GEOMETRY_BUFFER_ID::SPRITE});

    return entity;
}

Entity createSlime(RenderSystem *renderer, vec2 position)
{
	// Reserve en entity
	auto entity = Entity();

	// Store a reference to the potentially re-used mesh object
	Mesh& mesh = renderer->getMesh(GEOMETRY_BUFFER_ID::SPRITE);
	registry.meshPtrs.emplace(entity, &mesh);
	//auto& c = registry.colors.emplace(entity);
	//c.r = 0.0f;
	//c.g = 1.0f;
	//c.b = 0.0f;

	// Initialize the position, scale, and physics components
	auto& motion = registry.motions.emplace(entity);
	auto& is = registry.inspaces.emplace(entity);
	is.angle = 0.f;
	motion.velocity = { -60, 0 };
	is.position = position;

	auto& terrain = registry.terrains.emplace(entity);
	terrain.bottomRight = { position.x + (std::abs(SLIME_WIDTH) / 2), position.y + (std::abs(SLIME_HEIGHT) / 2) };
	terrain.upLeft = { position.x - (std::abs(SLIME_WIDTH) / 2), position.y - (std::abs(SLIME_HEIGHT) / 2) };

	auto& slime = registry.slimes.emplace(entity);
	slime.state = SlimeState::HORIZONTAL_LEFT;
	slime.destination = { position.x - 100, position.y }; // Initial destination to the left

	// Setting initial values, scale is negative to make it face the opposite way
	is.scale = vec2({ SLIME_WIDTH, SLIME_HEIGHT });

	registry.renderRequests.insert(
		entity,
		{ TEXTURE_ASSET_ID::SLIME_1,
		 EFFECT_ASSET_ID::TEXTURED,
		 GEOMETRY_BUFFER_ID::SPRITE });

	auto& anim = registry.animations.emplace(entity);
	anim.frames = { TEXTURE_ASSET_ID::SLIME_1,
					TEXTURE_ASSET_ID::SLIME_2 };
	anim.frame_duration_ms = 150.f;
	anim.timer_ms = 0.f;
	anim.current_frame = 0;
	anim.looping = true;

	return entity;
}

Entity createPeashooter(RenderSystem *renderer, vec2 position)
{
	// Reserve en entity
	auto entity = Entity();

	// Store a reference to the potentially re-used mesh object
	Mesh& mesh = renderer->getMesh(GEOMETRY_BUFFER_ID::SPRITE);
	registry.meshPtrs.emplace(entity, &mesh);
	//auto& c = registry.colors.emplace(entity);
	//c.r = 0.0f;
	//c.g = 1.0f;
	//c.b = 0.0f;

	// Initialize the position, scale, and physics components
	auto& motion = registry.motions.emplace(entity);
	auto& is = registry.inspaces.emplace(entity);
	is.angle = 0.f;
	motion.velocity = { 0, 0 }; // stationary
	is.position = position;

	auto& terrain = registry.terrains.emplace(entity);
	terrain.bottomRight = { position.x + (std::abs(PEASHOOTER_WIDTH) / 2), position.y + (std::abs(PEASHOOTER_HEIGHT) / 2) };
	terrain.upLeft = { position.x - (std::abs(PEASHOOTER_WIDTH) / 2), position.y - (std::abs(PEASHOOTER_HEIGHT) / 2) };

	registry.aggros.emplace(entity);
	registry.peashooters.emplace(entity);

	is.scale = vec2({ PEASHOOTER_WIDTH, PEASHOOTER_HEIGHT });

	registry.renderRequests.insert(
		entity,
		{ TEXTURE_ASSET_ID::PEASHOOTER_1,
		 EFFECT_ASSET_ID::TEXTURED,
		 GEOMETRY_BUFFER_ID::SPRITE });

	auto& anim = registry.animations.emplace(entity);
	anim.frames = { TEXTURE_ASSET_ID::PEASHOOTER_1,
					TEXTURE_ASSET_ID::PEASHOOTER_2 };
	anim.frame_duration_ms = 300.f;
	anim.timer_ms = 0.f;
	anim.current_frame = 0;
	anim.looping = true;

	return entity;
}

Entity createFireball(RenderSystem *renderer, vec2 position, vec2 velocity)
{
	auto entity = Entity();

	// Store a reference to the potentially re-used mesh object
	Mesh& mesh = renderer->getMesh(GEOMETRY_BUFFER_ID::SPRITE);
	registry.meshPtrs.emplace(entity, &mesh);
	
	auto& motion = registry.motions.emplace(entity);
	motion.velocity = velocity;

	auto& is = registry.inspaces.emplace(entity);
	is.angle = 0.f;
	is.position = position;
	is.scale = { 20, 20 };
	
    registry.fireProj.emplace(entity);
	registry.renderRequests.insert(
		entity,
		{TEXTURE_ASSET_ID::FIREBALL,
		EFFECT_ASSET_ID::TEXTURED,
		GEOMETRY_BUFFER_ID::SPRITE });

	ParticleEmitter& pe = registry.particleEmitters.emplace(entity);
	
	pe.lifespan = 9999999.f;
	pe.rate = 0.f;                  // OFF initially
	pe.radius = 10.f;               
	pe.fromPoint = false;
	pe.spread = true;
	pe.spreadPower = 80.f;
	pe.pvelocity = {0.f, 0.f};      
	pe.pcolour = {0.8f, 0.1f, 1.f, 0.9f};
	pe.plifespan = 250.f;      
	pe.psize = 3.f;
	pe.accum = 0.f;

	return entity;
}

Entity createPea(RenderSystem *renderer, vec2 position, vec2 velocity)
{
	auto entity = Entity();

	// Store a reference to the potentially re-used mesh object
	Mesh& mesh = renderer->getMesh(GEOMETRY_BUFFER_ID::SPRITE);
	registry.meshPtrs.emplace(entity, &mesh);
	
	auto& motion = registry.motions.emplace(entity);
	motion.velocity = velocity;

	auto& is = registry.inspaces.emplace(entity);
	is.angle = 0.f;
	is.position = position;
	is.scale = { PEA_WIDTH, PEA_HEIGHT };

	registry.peas.emplace(entity);

	registry.renderRequests.insert(
		entity,
		{ TEXTURE_ASSET_ID::PEA,
		EFFECT_ASSET_ID::TEXTURED,
		GEOMETRY_BUFFER_ID::SPRITE });
	
	return entity;
}

Entity createCheckpoint(RenderSystem *renderer, vec2 ul, vec2 br, vec2 respawn_point, int id)
{
	auto entity = Entity();

	float midX = (ul.x + br.x) / 2;
	float midY = (ul.y + br.y) / 2;

	auto &inspace = registry.inspaces.emplace(entity);
	inspace.angle = 0.f;
	inspace.position = {midX, midY};

	auto &checkpoint = registry.checkpoints.emplace(entity);
	checkpoint.respawn_point = respawn_point;
	checkpoint.id = id;

	inspace.scale = vec2({br.x - ul.x, br.y - ul.y});

	if (renderer->debug == true)
	{
		registry.renderRequests.insert(
		entity,
		{TEXTURE_ASSET_ID::DEATHPIT,
			EFFECT_ASSET_ID::TEXTURED,
			GEOMETRY_BUFFER_ID::SPRITE});
			
	}

	return entity;
}

Entity createBlueSkyBackground(RenderSystem* renderer, float parallax, float darken, float height, float width)
{
	auto entity = Entity();

	Mesh& mesh = renderer->getMesh(GEOMETRY_BUFFER_ID::TERRAIN);
	registry.meshPtrs.emplace(entity, &mesh);

	InSpace& inspace = registry.inspaces.emplace(entity);
	inspace.position = { window_width_px / 2.0f, (window_height_px / 2.0f) - (window_height_px / 8)};
	inspace.angle = 0.f;
	inspace.scale = vec2({ width, height});

	Background& b = registry.backgrounds.emplace(entity);
	b.parallax = parallax;

	registry.colors.emplace(entity, vec3(darken, darken, darken));

	registry.renderRequests.insert(
		entity,
		{ TEXTURE_ASSET_ID::BLUE_SKY_BACKGROUND,
		 EFFECT_ASSET_ID::WALL_TEXTURE,
		 GEOMETRY_BUFFER_ID::SPRITE });

	return entity;
}

Entity createCloud(RenderSystem* renderer, vec2 position, float alpha)
{
	auto entity = Entity();

	Mesh& mesh = renderer->getMesh(GEOMETRY_BUFFER_ID::SPRITE);
	registry.meshPtrs.emplace(entity, &mesh);

	InSpace& inspace = registry.inspaces.emplace(entity);
	inspace.position = position;
	inspace.angle = 0.f;
	inspace.scale = vec2({CLOUD_WIDTH, CLOUD_HEIGHT});

	// Add Cloud component
	registry.clouds.emplace(entity);

	// Add color component (keep white for texture color)
	registry.colors.emplace(entity, vec3(1.0f, 1.0f, 1.0f));

	// Add opacity component (start fully visible - will be modified based on completion time)
	Opacity& opacity = registry.opacities.emplace(entity);
	opacity.alpha = alpha;

	registry.renderRequests.insert(
		entity,
		{ TEXTURE_ASSET_ID::CLOUD,
		 EFFECT_ASSET_ID::ALPHA_TEXTURED,
		 GEOMETRY_BUFFER_ID::SPRITE });

	return entity;
}

Entity createStar(RenderSystem* renderer, vec2 position, float alpha)
{
	auto entity = Entity();

	Mesh& mesh = renderer->getMesh(GEOMETRY_BUFFER_ID::SPRITE);
	registry.meshPtrs.emplace(entity, &mesh);

	InSpace& inspace = registry.inspaces.emplace(entity);
	inspace.position = position;
	inspace.angle = 0.f;
	inspace.scale = vec2({STAR_WIDTH, STAR_HEIGHT});

	// Add Star component
	registry.stars.emplace(entity);

	// Add color component (keep white for texture color)
	registry.colors.emplace(entity, vec3(1.0f, 1.0f, 1.0f));

	// Add opacity component (start invisible - will be modified based on completion time)
	Opacity& opacity = registry.opacities.emplace(entity);
	opacity.alpha = alpha;

	registry.renderRequests.insert(
		entity,
		{ TEXTURE_ASSET_ID::STAR,
		 EFFECT_ASSET_ID::ALPHA_TEXTURED,
		 GEOMETRY_BUFFER_ID::SPRITE });

	return entity;
}

Entity createBlueSkyTerrain(RenderSystem* renderer, vec2 ul, vec2 br, vec3 color)
{
	// Reserve en entity
	auto entity = Entity();

	// Store a reference to the potentially re-used mesh object
	Mesh &mesh = renderer->getMesh(GEOMETRY_BUFFER_ID::TERRAIN);
	registry.meshPtrs.emplace(entity, &mesh);

	float midX = (ul.x + br.x) / 2;
	float midY = (ul.y + br.y) / 2;

	auto &inspace = registry.inspaces.emplace(entity);
	inspace.angle = 0.f;
	inspace.position = {midX, midY};

	auto &terrain = registry.terrains.emplace(entity);
	terrain.bottomRight = br;
	terrain.upLeft = ul;

	// Setting initial values, scale is negative to make it face the opposite way
	inspace.scale = vec2({br.x - ul.x, br.y - ul.y});

	registry.colors.emplace(entity, color);

	registry.renderRequests.insert(
		entity,
		{TEXTURE_ASSET_ID::BLUE_SKY_BACKGROUND,
		 EFFECT_ASSET_ID::WALL_TEXTURE,
		 GEOMETRY_BUFFER_ID::SPRITE});

	return entity;
}