#pragma once
#include <vector>

#include "tiny_ecs.hpp"
#include "components.hpp"

class ECSRegistry
{
	// Callbacks to remove a particular or all entities in the system
	std::vector<ContainerInterface *> registry_list;

public:
	ComponentContainer<FireProj> fireProj;
	ComponentContainer<PauseScreen> pauseScreens;
	ComponentContainer<Motion> motions;
	ComponentContainer<Collision> collisions;
	ComponentContainer<Player> players;
	ComponentContainer<Mesh *> meshPtrs;
	ComponentContainer<RenderRequest> renderRequests;
	ComponentContainer<ScreenState> screenStates;
	ComponentContainer<Deadly> deadlys;
	ComponentContainer<Crab> crabs;
	ComponentContainer<DebugComponent> debugComponents;
	ComponentContainer<vec3> colors;
	ComponentContainer<InSpace> inspaces;
	ComponentContainer<Terrain> terrains;
	ComponentContainer<Key> keys;
	ComponentContainer<Gate> gates;
	ComponentContainer<Bat> bats;
	ComponentContainer<Door> doors;
	ComponentContainer<ButtonComponent> buttons;
	ComponentContainer<DeathTimer> deathtimers;
	ComponentContainer<Camera> camera;
	ComponentContainer<LevelDoor> levelDoors; // !!! There should be only one or two doors per level - 2 in intermediary rooms
	ComponentContainer<Aggro> aggros;
	ComponentContainer<Animation> animations;
	ComponentContainer<Background> backgrounds;
	ComponentContainer<Coin> coins;
	ComponentContainer<Text> texts;
	ComponentContainer<CMesh> meshes;
	ComponentContainer<Rocket> rockets;
	ComponentContainer<Golem> golems;
	ComponentContainer<BakedText> bakedtexts;
	ComponentContainer<DeathPit> deathPits;
	ComponentContainer<ParticleEmitter> particleEmitters;
	ComponentContainer<Particle> particles;
	ComponentContainer<Item> items;
  	ComponentContainer<Slime> slimes;
	ComponentContainer<Peashooter> peashooters;
	ComponentContainer<Pea> peas;
	ComponentContainer<Checkpoint> checkpoints;
	ComponentContainer<Cage> cages;
	ComponentContainer<Dialogue> dias;
	ComponentContainer<Cloud> clouds;
	ComponentContainer<Star> stars;
	ComponentContainer<Opacity> opacities;
	ComponentContainer<Turtle> turtles;

	// constructor that adds all containers for looping over them
	// IMPORTANT: Don't forget to add any newly added containers!
	ECSRegistry()
	{
		registry_list.push_back(&dias);
		registry_list.push_back(&cages);
		registry_list.push_back(&fireProj);
		registry_list.push_back(&items);
		registry_list.push_back(&bakedtexts);
		registry_list.push_back(&bats);
		registry_list.push_back(&motions);
		registry_list.push_back(&collisions);
		registry_list.push_back(&players);
		registry_list.push_back(&meshPtrs);
		registry_list.push_back(&renderRequests);
		registry_list.push_back(&screenStates);
		registry_list.push_back(&deadlys);
		registry_list.push_back(&debugComponents);
		registry_list.push_back(&colors);
		registry_list.push_back(&rockets);
		registry_list.push_back(&inspaces);
		registry_list.push_back(&terrains);
		registry_list.push_back(&keys);
		registry_list.push_back(&gates);
		registry_list.push_back(&deathtimers);
		registry_list.push_back(&pauseScreens);
		registry_list.push_back(&camera);
		registry_list.push_back(&levelDoors);
		registry_list.push_back(&aggros);
		registry_list.push_back(&animations);
		registry_list.push_back(&backgrounds);
		registry_list.push_back(&coins);
		registry_list.push_back(&texts);
		registry_list.push_back(&meshes);
		registry_list.push_back(&golems);
		registry_list.push_back(&deathPits);
		registry_list.push_back(&particleEmitters);
		registry_list.push_back(&particles);
		registry_list.push_back(&slimes);
		registry_list.push_back(&peashooters);
		registry_list.push_back(&peas);
		registry_list.push_back(&checkpoints);
		registry_list.push_back(&clouds);
		registry_list.push_back(&stars);
		registry_list.push_back(&opacities);
		registry_list.push_back(&turtles);

	}

	void clear_all_components()
	{
		for (ContainerInterface *reg : registry_list)
			reg->clear();
	}

	void clear_level_components()
	{
		while (motions.entities.size() > 0)
			remove_all_components_of(motions.entities.back());
		while (terrains.entities.size() > 0)
			remove_all_components_of(terrains.entities.back());
		while (inspaces.entities.size() > 0)
			remove_all_components_of(inspaces.entities.back());

		crabs.clear();
		doors.clear();
		buttons.clear();
		bakedtexts.clear();
		turtles.clear();

		/* motions.clear();
		collisions.clear();
		players.clear();
		deadlys.clear();
		crabs.clear();
		//inspaces.clear();
		terrains.clear();
		keys.clear();
		gates.clear();
		doors.clear();
		buttons.clear();
		levelDoors.clear();
		aggros.clear();
		animations.clear();
		backgrounds.clear();
		camera.clear();
		deathtimers.clear();
		//pauseScreens.clear();
		//debugComponents.clear();
		//colors.clear();
		//renderRequests.clear();
		meshPtrs.clear(); */
	}

	void list_all_components()
	{
		printf("Debug info on all registry entries:\n");
		for (ContainerInterface *reg : registry_list)
			if (reg->size() > 0)
				printf("%4d components of type %s\n", (int)reg->size(), typeid(*reg).name());
	}

	void list_all_components_of(Entity e)
	{
		printf("Debug info on components of entity %u:\n", (unsigned int)e);
		for (ContainerInterface *reg : registry_list)
			if (reg->has(e))
				printf("type %s\n", typeid(*reg).name());
	}

	void remove_all_components_of(Entity e)
	{
		for (ContainerInterface *reg : registry_list)
			reg->remove(e);
	}
};

extern ECSRegistry registry;