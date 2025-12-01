#include "world_init.hpp"
#include "world_system.hpp"
#include "tiny_ecs_registry.hpp"
#include <iostream>
#include "load_level.hpp"
#include "json.hpp"
#include <fstream>
using json = nlohmann::json;

void loadLevel(WorldSystem* world, RenderSystem *renderer, int level_id, std::string level_path)
{
  //  world->coins = 0;
    // Load the level from the file
    json j;
    try {
        std::ifstream level_file(level_path);
        std::cout << "Level file: " << level_file.is_open() << std::endl;
        
        if (!level_file.is_open()) {
            std::cout << "Failed to open file: " << level_path << std::endl;
            return; 
        }
        
        std::string content((std::istreambuf_iterator<char>(level_file)),
                           std::istreambuf_iterator<char>());
        level_file.close();
        
        if (content.empty()) {
            std::cout << "File is empty: " << level_path << std::endl;
            return;
        }
        
        std::cout << "File content length: " << content.length() << std::endl;
        
        j = json::parse(content);
        
    } catch (const json::parse_error& e) {
        std::cout << "message: " << e.what() << '\n'
                  << "exception id: " << e.id << '\n'
                  << "byte position of error: " << e.byte << std::endl;
        return;
    } catch (const std::exception& e) {
        std::cout << "Error reading file: " << e.what() << std::endl;
        return;
    }
    
    if (j.is_array()) {
        std::cout << "Processing " << j.size() << " objects:" << std::endl;
        
        for (size_t i = 0; i < j.size(); i++) {
            auto& obj = j[i];
            auto first_pair = obj.begin();
            std::string first_key = first_pair.key();
            json first_value = first_pair.value();

            if (first_key == "Terrain") {
                vec2 upLeft = {first_value["upLeft"][0], first_value["upLeft"][1]};
                vec2 bottomRight = {first_value["bottomRight"][0], first_value["bottomRight"][1]};
                
                createTerrain(renderer, upLeft, bottomRight);
                std::cout << "Terrain " << i << " created" << std::endl;
            }
            else if (first_key == "AggroCrab") {
                vec2 position = {first_value["position"][0], first_value["position"][1]};
                createAggroCrab(renderer, position);
                std::cout << "Aggro Crab " << i << " created" << std::endl;
            }
            else if (first_key == "LevelDoor") {
                vec2 position = {first_value["position"][0], first_value["position"][1]};
                vec3 color = {first_value["color"][0], first_value["color"][1], first_value["color"][2]};
                int next_level = first_value["next_level"];
                int door_id = first_value["door_id"];
                createLevelDoor(renderer, position, color, next_level, door_id);
                std::cout << "Level Door " << i << " created" << std::endl;
            }   
            else if (first_key == "KillerBrick") {
                vec2 upLeft = {first_value["upLeft"][0], first_value["upLeft"][1]};
                vec2 bottomRight = {first_value["bottomRight"][0], first_value["bottomRight"][1]};
                createKillerBrick(renderer, upLeft, bottomRight);
                std::cout << "Killer Brick " << i << " created" << std::endl;
            } else if (first_key == "Button") {
                vec2 position = {first_value["position"][0], first_value["position"][1]};
                int id = first_value["id"];
                vec3 color = {first_value["color"][0], first_value["color"][1], first_value["color"][2]};
                createButton(renderer, position, id, color);
                std::cout << "Button " << i << " created" << std::endl;
            } else if (first_key == "Door") {
                vec2 upLeft = {first_value["upLeft"][0], first_value["upLeft"][1]};
                vec2 bottomRight = {first_value["bottomRight"][0], first_value["bottomRight"][1]};
                int button_id = first_value["button_id"];
                vec3 color = {first_value["color"][0], first_value["color"][1], first_value["color"][2]};
                float open_speed = first_value["open_speed"];
                float close_speed = first_value["close_speed"];
                createDoor(renderer, upLeft, bottomRight, button_id, color, open_speed, close_speed);
                std::cout << "Door " << i << " created" << std::endl;
            } else if (first_key == "Key") {
                vec2 position = {first_value["position"][0], first_value["position"][1]};
                int id = first_value["id"];
                vec3 color = {first_value["color"][0], first_value["color"][1], first_value["color"][2]};
                createKey(renderer, position, id, color);
                std::cout << "Key " << i << " created" << std::endl;
            } else if (first_key == "Gate") {
                vec2 upLeft = {first_value["upLeft"][0], first_value["upLeft"][1]};
                vec2 bottomRight = {first_value["bottomRight"][0], first_value["bottomRight"][1]};
                int key_id = first_value["key_id"];
                vec3 color = {first_value["color"][0], first_value["color"][1], first_value["color"][2]};
                createGate(renderer, upLeft, bottomRight, key_id, color);
                std::cout << "Gate " << i << " created" << std::endl;
            } else if (first_key == "Crab") {
                vec2 position = {first_value["position"][0], first_value["position"][1]};
                createCrab(renderer, position);
                std::cout << "Crab " << i << " created" << std::endl;
            } else if (first_key == "Coin") {
                vec2 position = {first_value["position"][0], first_value["position"][1]};
                createCoin(renderer, position);
                world->coins++;
                std::cout << "Coin " << i << " created" << std::endl;
            } else if (first_key == "Text") {
                std::string content = first_value["content"];
                float scale = first_value["scale"];
                vec2 position = { first_value["position"][0], first_value["position"][1] };
                vec3 color = { first_value["color"][0], first_value["color"][1], first_value["color"][2] };
                createBakedText(content, scale, position, color);
                std::cout << "Baked text " << i << " created" << std::endl;
            } else if (first_key == "Golem") {
                vec2 position = {first_value["position"][0], first_value["position"][1]};
                createGolem(renderer, position);
                std::cout << "Golem " << i << " created" << std::endl;
            } else if (first_key == "Item") {
                vec2 position = { first_value["position"][0], first_value["position"][1] };
                ItemType type;
                if (first_value["type"] == "HOURGLASS") {
                    type = HOURGLASS;
                } else if (first_value["type"] == "FIREBALL") {
                    type = FIREBALL;
                } else if (first_value["type"] == "JUMPER") {
                    type = JUMPER;
                }  else {
                    type = NONE;
                }
                createItem(renderer, position, type);
                std::cout << "Item" << i << " created" << std::endl;
            } else if (first_key == "Slime") {
                vec2 position = {first_value["position"][0], first_value["position"][1]};
                createSlime(renderer, position);
                std::cout << "Slime " << i << " created" << std::endl;
            } else if (first_key == "Rocket") {
                vec2 start = {first_value["start"][0], first_value["start"][1]};
                float end = first_value["end"];
                float acceleration = first_value["acceleration"];
                float up_speed = first_value["up_speed"];
                float down_speed = first_value["down_speed"];
                createRocket(renderer, start, end, acceleration, up_speed, down_speed);
                std::cout << "Rocket " << i << " created" << std::endl;
            } else if (first_key == "Bat") {
                vec2 start = {first_value["start"][0], first_value["start"][1]};
                vec2 end = {first_value["end"][0], first_value["end"][1]};
                vec2 hit = {first_value["hit"][0], first_value["hit"][1]};
                createBat(renderer, start, end, hit);
                std::cout << "Bat " << i << " created" << std::endl;
            } else if (first_key == "Peashooter") {
                vec2 position = {first_value["position"][0], first_value["position"][1]};
                createPeashooter(renderer, position);
                std::cout << "Peashooter" << i << " created" << std::endl;

            } else if (first_key == "Turtle") {
                vec2 position = {first_value["position"][0], first_value["position"][1]};
                createTurtle(renderer, position);
                std::cout << "Turtle" << i << " created" << std::endl;

            } else if (first_key == "Checkpoint") {
                vec2 ul = { first_value["upLeft"][0], first_value["upLeft"][1] };
                vec2 br = { first_value["bottomRight"][0], first_value["bottomRight"][1] };
                vec2 respawn_point = { first_value["respawn_point"][0], first_value["respawn_point"][1] };
                int id = first_value["id"];
                createCheckpoint(renderer, ul, br, respawn_point, id);
                std::cout << "Checkpoint " << id << " created" << std::endl;
            } else if (first_key == "Cloud") {
                vec2 position = { first_value["position"][0], first_value["position"][1] };
                createCloud(renderer, position, 1.0f);
                std::cout << "Cloud " << i << " created" << std::endl;
            } else if (first_key == "Star") {
                vec2 position = { first_value["position"][0], first_value["position"][1] };
                createStar(renderer, position, 0.f);
                std::cout << "Cloud " << i << " created" << std::endl;
            } else {
                std::cout << "Unknown object type: " << first_key << " at index " << i << std::endl;
            }
        }
    } else {
        std::cout << "JSON is not an array" << std::endl;
    }
}

void loadHallway(WorldSystem* world, RenderSystem *renderer, int previous_level, int next_level) {

    float scoreFraction = 0.0f;
    if (world->coins != 0) {
        scoreFraction = float(world->score) / float(world->coins);
    }

    char grade;
    if (scoreFraction >= 1.0f) {
        grade = 'A';
    } else if (scoreFraction >= 0.8f) {
        grade = 'B';
    } else if (scoreFraction >= 0.6f) {
        grade = 'C';
    } else if (scoreFraction >= 0.4f) {
        grade = 'D';
    } else {
        grade = 'F';
    }

    Entity gt = createBakedText("Grade: " + std::string(1, grade), 5.0, { 350, 900 }, { 1.0, 1.0, 1.0 });

    if (grade == 'A') {
        createParticleEmitter(renderer, { 200, 400 }, 5000, 1000, 100, true, true, 125, { 0, -10 }, { 1, 0, 0, 0.9 }, 1000, 3);
        createParticleEmitter(renderer, { 200, 400 }, 5000, 1000, 75, true, true, 100, { 0, -10 }, { 1, 1, 0, 0.9 }, 1000, 3);
        createParticleEmitter(renderer, { 200, 400 }, 5000, 1000, 50, true, true, 50, { 0, -10 }, { 1, 1, 1, 0.9 }, 1500, 3);

        createParticleEmitter(renderer, { 1100, 400 }, 5000, 1000, 100, true, true, 125, { 0, -10 }, { 1, 0, 0, 0.9 }, 1000, 3);
        createParticleEmitter(renderer, { 1100, 400 }, 5000, 1000, 75, true, true, 100, { 0, -10 }, { 1, 1, 0, 0.9 }, 1000, 3);
        createParticleEmitter(renderer, { 1100, 400 }, 5000, 1000, 50, true, true, 50, { 0, -10 }, { 1, 1, 1, 0.9 }, 1500, 3);

        world->gradeText = gt;
        world->agrade = true;
        world->fireworks = 5000.0f;
    }
    else {
        world->agrade = false;
    }

    createTerrain(renderer, { 0, -100}, { 1280, 250 });
    createTerrain(renderer, { 0, 670 }, { 1280, 1300 });
    createTerrain(renderer, { 0, -100 }, { 50, 670 });
    createTerrain(renderer, { 1230, -100 }, { 1280, 670 });
    createTerrain(renderer, { 0, -500 }, { 1280, -100 });

    createBakedText("Try Level " + std::to_string(previous_level - 1) + " Again?", 1, { 100, 700 }, { 1, 1, 1 });
    if (next_level == -1000) {
        createBakedText("Escape", 1, { 1000, 700 }, { 1, 1, 1 });
    } else {
        if (next_level < -10){
            createBakedText("Go to Level " + std::to_string(next_level + 501), 1, { 950, 700 }, { 1, 1, 1 });
        } else {
            createBakedText("Go to Level " + std::to_string(next_level - 1), 1, { 950, 700 }, { 1, 1, 1 });
        }
    }
    createLevelDoor(renderer, vec2(200, 630), vec3(1.0f, 1.0f, 1.0f), previous_level, 4); 
    createLevelDoor(renderer, vec2(1050, 630), vec3(1.0f, 1.0f, 1.0f), next_level, 5);
}

void loadFinalGradeRoom(WorldSystem* world, RenderSystem *renderer) {

    float time_factor = 0.0f; // 0 = day, 1 = night

    if (world->total_game_time_ms < 420000.0f) {
        time_factor = 0.0f; // Very fast - full day
    } else if (world->total_game_time_ms > 900000.0f) {
        time_factor = 1.0f; // Very slow - full night
    } else {
        time_factor = (world->total_game_time_ms - 420000.0f) / (900000.0f - 420000.0f);
    }

    float r = 0.7f - (0.6f * time_factor); 
	float g = 0.8f - (0.7f * time_factor);
	float b = 1.0f - (0.7f * time_factor);

    // Day: lighter blue (0.7, 0.8, 1.0)
    // Night: darker blue (0.1, 0.1, 0.3)
	for (Entity bg : registry.backgrounds.entities) {
		if (registry.colors.has(bg)) {
			vec3& bg_color = registry.colors.get(bg);
			bg_color.r = r;
			bg_color.g = g;
			bg_color.b = b;
		}
	}

    float cloud_opacity = 1.0f - time_factor;
    float star_opacity = (world->total_game_time_ms < 700000.f) ? 0.f : time_factor;

    createTerrain(renderer, { 0, 670}, { 1280, 1080 });
    createTerrain(renderer, { -20, -500 }, { 0, 1000 });
    createTerrain(renderer, { 1280, -500 }, { 1300, 1000 });
    createBlueSkyTerrain(renderer, { -20, -520 }, { 1300, -500 }, { r, g, b });

    createLevelDoor(renderer, vec2(200, 630), vec3(1.0f, 1.0f, 1.0f), -1002, -1); 
    createBakedText("Restart?", 1, { 135, 730 }, { 1, 1, 1 });

    createLevelDoor(renderer, vec2(1050, 630), vec3(1.0f, 1.0f, 1.0f), -1001, -2);
    createBakedText("Quit", 1, { 1020, 730 }, { 1, 1, 1 });


    createCloud(renderer, { 200, -200}, cloud_opacity);
    createCloud(renderer, { 450, -100}, cloud_opacity);
    createCloud(renderer, { 700, 150}, cloud_opacity);
    createCloud(renderer, { 1020, 200}, cloud_opacity);

    createStar(renderer, { 200, 100 }, star_opacity);
    createStar(renderer, { 400, 300 }, star_opacity);
    createStar(renderer, { 700, 350 }, star_opacity);
    createStar(renderer, { 1000, -10 }, star_opacity);

    createBakedText("Final Grade: " + std::to_string(world->total_score), 1.5f, { 480, 1100 }, { 1.0, 1.0, 1.0 });

    world->load_high_score();
    if (world->total_score > world->high_score) {

        createBakedText("High Score!!", 1.0f, { 550, 1060 }, { 1.0, 0.0, 0.0 });

        createParticleEmitter(renderer, { 350, -50 }, 5000, 1000, 100, true, true, 125, { 0, -10 }, { 1, 0, 0, 0.9 }, 1000, 3);
        createParticleEmitter(renderer, { 350, -50 }, 5000, 1000, 75, true, true, 100, { 0, -10 }, { 1, 1, 0, 0.9 }, 1000, 3);
        createParticleEmitter(renderer, { 350, -50 }, 5000, 1000, 50, true, true, 50, { 0, -10 }, { 1, 1, 1, 0.9 }, 1500, 3);

        createParticleEmitter(renderer, { 750, 50 }, 5000, 1000, 100, true, true, 125, { 0, -10 }, { 1, 0, 0, 0.9 }, 1000, 3);
        createParticleEmitter(renderer, { 750, 50 }, 5000, 1000, 75, true, true, 100, { 0, -10 }, { 1, 1, 0, 0.9 }, 1000, 3);
        createParticleEmitter(renderer, { 750, 50 }, 5000, 1000, 50, true, true, 50, { 0, -10 }, { 1, 1, 1, 0.9 }, 1500, 3);

        createParticleEmitter(renderer, { 250, 250 }, 5000, 1000, 100, true, true, 125, { 0, -10 }, { 1, 0, 0, 0.9 }, 1000, 3);
        createParticleEmitter(renderer, { 250, 250 }, 5000, 1000, 75, true, true, 100, { 0, -10 }, { 1, 1, 0, 0.9 }, 1000, 3);
        createParticleEmitter(renderer, { 250, 250 }, 5000, 1000, 50, true, true, 50, { 0, -10 }, { 1, 1, 1, 0.9 }, 1500, 3);

        createParticleEmitter(renderer, { 1100, 400 }, 5000, 1000, 100, true, true, 125, { 0, -10 }, { 1, 0, 0, 0.9 }, 1000, 3);
        createParticleEmitter(renderer, { 1100, 400 }, 5000, 1000, 75, true, true, 100, { 0, -10 }, { 1, 1, 0, 0.9 }, 1000, 3);
        createParticleEmitter(renderer, { 1100, 400 }, 5000, 1000, 50, true, true, 50, { 0, -10 }, { 1, 1, 1, 0.9 }, 1500, 3);
        world->fireworks = 5000.0f;
        world->agrade = true;
        world->high_score = world->total_score;
        world->save_high_score();
    } else {
        createBakedText("High Score: " + std::to_string(world->high_score), 1.0f, { 540, 1060 }, { 1.0, 1.0, 0.0 });
    }

    int minutes = static_cast<int>(world->total_game_time_ms) / 60000;
    int seconds = (static_cast<int>(world->total_game_time_ms) % 60000) / 1000;

    std::string minutes_str = (minutes > 10) ? std::to_string(minutes) : "0" + std::to_string(minutes);
    std::string seconds_str = (seconds > 10) ? std::to_string(seconds) : "0" + std::to_string(seconds);

    createBakedText("Time: " + minutes_str + ":" + seconds_str, 1.5f, { 510, 1000 }, { 1.0, 1.0, 1.0 });
}
