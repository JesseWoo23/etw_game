// internal
#include "ai_system.hpp"
#include <iostream>
#include <fstream>
#include <string>

bool AISystem::blockLeft(Entity e) {
	if (registry.motions.has(e)) {
		return registry.motions.get(e).blockLeft;
	}
	else {
		return false;
	}
}

bool AISystem::blockRight(Entity e) {
	if (registry.motions.has(e)) {
		return registry.motions.get(e).blockRight;
	}
	else {
		return false;
	}
}

bool AISystem::atLedge(Entity e) {
	return false;
}

bool AISystem::seePlayerRight(Entity e) {
	if (registry.aggros.has(e)) {
		return registry.aggros.get(e).seeRight;
	}
	else {
		return false;
	}
}

bool AISystem::seePlayerLeft(Entity e) {
	if (registry.aggros.has(e)) {
		return registry.aggros.get(e).seeLeft;
	}
	else {
		return false;
	}
}

bool AISystem::reachDestination(Entity e) {
	if (!registry.slimes.has(e) || !registry.slimes.has(e) || !registry.motions.has(e)) {
		return false;
	}

	InSpace& in = registry.inspaces.get(e);
	Slime& s = registry.slimes.get(e);
	Motion& m = registry.motions.get(e);

	float l = in.position.x + (in.scale.x / 2.f - 1);
	float r = in.position.x - (in.scale.x / 2.f - 1);
	float t = in.position.y - (in.scale.y / 2.f - 1);
	float b = in.position.y + (in.scale.y / 2.f - 1);


	switch (s.state) {
		case SlimeState::HORIZONTAL_LEFT:
			return l <= s.destination.x || m.blockLeft;
		case SlimeState::HORIZONTAL_RIGHT:
			return r >= s.destination.x || m.blockRight;
		case SlimeState::CLIMBING_UP:
			return t <= s.destination.y || m.blockUp;
		case SlimeState::CLIMBING_DOWN:
			return b >= s.destination.y || m.blockDown;
		default:
			return false;
	}
}

bool AISystem::shouldClimbUp(Entity e) {
	if (!registry.slimes.has(e) || !registry.motions.has(e)) {
		return false;
	}

	Motion& m = registry.motions.get(e);
	Slime& s = registry.slimes.get(e);

	bool isHorizontal = s.state == SlimeState::HORIZONTAL_LEFT || s.state == SlimeState::HORIZONTAL_RIGHT;
	
	return isHorizontal && (m.blockLeft || m.blockRight);
}

bool AISystem::shouldClimbDown(Entity e) {
	if (!registry.slimes.has(e)) { return false; }
	return registry.slimes.get(e).state == SlimeState::CLIMBING_UP;
}

bool AISystem::shouldMoveLeft(Entity e) {
	if (!registry.slimes.has(e) || !registry.motions.has(e)) {
		return false;
	}

	Motion& m = registry.motions.get(e);
	Slime& s = registry.slimes.get(e);
	
	return s.state == SlimeState::CLIMBING_DOWN && s.wall_side == 2;
}

bool AISystem::shouldMoveRight(Entity e) {
	if (!registry.slimes.has(e) || !registry.motions.has(e)) {
		return false;
	}

	Motion& m = registry.motions.get(e);
	Slime& s = registry.slimes.get(e);
	
	return s.state == SlimeState::CLIMBING_DOWN && s.wall_side == 1;
}

void AISystem::turnLeft(Entity e) {
	if (registry.peashooters.has(e) && registry.inspaces.has(e)) {
		registry.inspaces.get(e).scale.x = -abs(registry.inspaces.get(e).scale.x);

	} else if (registry.turtles.has(e) && registry.inspaces.has(e)) {
		// Flip turtle sprite to face left
		registry.inspaces.get(e).scale.x = -abs(registry.inspaces.get(e).scale.x);
		if (registry.motions.has(e)) {
			registry.motions.get(e).velocity.x = -abs(registry.motions.get(e).velocity.x);
		}

	} else if (registry.motions.has(e)) {
		registry.motions.get(e).velocity.x = -abs(registry.motions.get(e).velocity.x);
	}
}

void AISystem::turnRight(Entity e) {
	if (registry.peashooters.has(e) && registry.inspaces.has(e)) {
		registry.inspaces.get(e).scale.x = abs(registry.inspaces.get(e).scale.x);
	
	} else if (registry.turtles.has(e) && registry.inspaces.has(e)) {
		// Flip turtle sprite to face right
		registry.inspaces.get(e).scale.x = abs(registry.inspaces.get(e).scale.x);
		if (registry.motions.has(e)) {
			registry.motions.get(e).velocity.x = abs(registry.motions.get(e).velocity.x);
		}

	} else if (registry.motions.has(e)) {
		registry.motions.get(e).velocity.x = abs(registry.motions.get(e).velocity.x);
	}
}

void AISystem::changeXDir(Entity e) {
	if (registry.motions.has(e)) {
		registry.motions.get(e).velocity.x *= -1;
	}
}

void AISystem::shootPea(Entity e) {
	if (registry.peashooters.has(e) && registry.players.size() > 0 && registry.motions.get(e).stunned == 0) {
		Peashooter& ps = registry.peashooters.get(e);
		if (ps.shoot_timer_ms > 0.f) { return; }
		InSpace& psIs = registry.inspaces.get(e);
		
		Entity player = registry.players.entities[0];
		InSpace& playerIs = registry.inspaces.get(player);
		Aggro& a = registry.aggros.get(e);

		vec2 toPlayer = playerIs.position - psIs.position;
		vec2 shootDir = glm::normalize(toPlayer);
		vec2 velocity = shootDir * 90.0f;
		vec2 startPos;

		if (a.seeLeft) {
			startPos = { psIs.position.x - 45, psIs.position.y - 5 };
		}
		else {
			startPos = { psIs.position.x + 45, psIs.position.y - 5 };
		}

		createPea(this->renderer, startPos, velocity);

		ps.shoot_timer_ms = 2000.f;
	}
}

void AISystem::climbUp(Entity e) {
	if (!registry.slimes.has(e) || !registry.motions.has(e) || !registry.inspaces.has(e)) {
		return;
	}

	Slime& s = registry.slimes.get(e);
	Motion& m = registry.motions.get(e);
	InSpace& is = registry.inspaces.get(e);

	m.velocity = { 0, -60 };
	s.state = SlimeState::CLIMBING_UP;
	if (m.blockLeft) { s.wall_side = 1; is.angle = M_PI / 2; is.position.x -= is.scale.y / 2.f - 10; }
	if (m.blockRight) { s.wall_side = 2; is.angle = - M_PI / 2; is.position.x += is.scale.y / 2.f - 10;}
}

void AISystem::climbDown(Entity e) {
	if (!registry.slimes.has(e) || !registry.motions.has(e) || !registry.inspaces.has(e)) {
		return;
	}

	Slime& s = registry.slimes.get(e);
	Motion& m = registry.motions.get(e);

	m.velocity = { 0, 60 };
	s.state = SlimeState::CLIMBING_DOWN;
}

void AISystem::moveLeft(Entity e) {
	if (!registry.slimes.has(e) || !registry.motions.has(e) || !registry.inspaces.has(e)) {
		return;
	}

	Slime& s = registry.slimes.get(e);
	Motion& m = registry.motions.get(e);
	InSpace& is = registry.inspaces.get(e);

	m.velocity = { -60, 0 };
	is.angle = 0;
	s.state = SlimeState::HORIZONTAL_LEFT;
}

void AISystem::moveRight(Entity e) {
	if (!registry.slimes.has(e) || !registry.motions.has(e) || !registry.inspaces.has(e)) {
		return;
	}

	Slime& s = registry.slimes.get(e);
	Motion& m = registry.motions.get(e);
	InSpace& is = registry.inspaces.get(e);

	m.velocity = { 60, 0 };
	is.angle = 0;
	s.state = SlimeState::HORIZONTAL_RIGHT;
}

void AISystem::setSpeed(Entity e, float speed) {
	if (registry.motions.has(e)) {
		registry.motions.get(e).velocity.x = speed;
	}
}

bool wallBlock(InSpace player, InSpace enemy, std::vector<InSpace>& terrains) {
	for (const InSpace& wall : terrains) {
		glm::vec2 wPos = wall.position;
		float wScale = (std::abs(wall.scale.y) / 2.0f);

		float wallTop = wPos.y - wScale;
		float wallBottom = wPos.y + wScale;

		if (!(wallTop - 3 <= (enemy.position.y - (std::abs(enemy.scale.y) / 2.0f)) &&
			wallBottom + 3 >= (enemy.position.y + (std::abs(enemy.scale.y) / 2.0f)))) {
			continue;
		}

		float left = std::min(player.position.x, enemy.position.x);
		float right = std::max(player.position.x, enemy.position.x);

		if (wPos.x <= right && wPos.x >= left) {
			return true;
		}
	}

	return false;
}

void aggrosVisionCheck() {
	if (registry.players.entities.size() > 0) {
		Entity player = registry.players.entities[0];
		InSpace& playerIs = registry.inspaces.get(player);

		// List terrains once
		std::vector<InSpace> terrains;
		for (Entity e : registry.terrains.entities) {
			if (!registry.crabs.has(e) && !registry.golems.has(e) && !registry.peashooters.has(e)) {
				terrains.push_back(registry.inspaces.get(e));
			}
		}

		// Optional - check performance with and without this
		//std::sort(terrains.begin(), terrains.end(), [](const InSpace& a, const InSpace& b) {
		//	return a.position.y > b.position.y;
		//	});

		for (Entity e : registry.aggros.entities) {
			InSpace& enemyIs = registry.inspaces.get(e);

			bool verticalCheck;
			if (registry.peashooters.has(e)) {
				// For peashooter: use angular vision (45 degrees up/down)
				glm::vec2 toPlayer = playerIs.position - enemyIs.position;
				float horizontalDist = toPlayer.x;
				float verticalDist = toPlayer.y; 

				float maxVerticalOffset = std::abs(horizontalDist) * 1.0f;  // tan(45) = 1.0

				verticalCheck = std::abs(verticalDist) <= maxVerticalOffset;
			} else {
				verticalCheck = playerIs.position.y < (enemyIs.position.y + (std::abs(enemyIs.scale.y) / 2.0f)) &&
					playerIs.position.y > (enemyIs.position.y - (std::abs(enemyIs.scale.y) / 2.0f));
			}

			if (verticalCheck) {

				if (!wallBlock(playerIs, enemyIs, terrains)) {
					if (playerIs.position.x > enemyIs.position.x) {
						registry.aggros.get(e).seeRight = true;
						registry.aggros.get(e).seeLeft = false;
						//std::cout << "Player right" << std::endl;
					}
					else {
						registry.aggros.get(e).seeLeft = true;
						registry.aggros.get(e).seeRight = false;
						//std::cout << "Player left" << std::endl;
					}

				}
				else {
					registry.aggros.get(e).seeRight = false;
					registry.aggros.get(e).seeLeft = false;
				}
			}
			else {
				registry.aggros.get(e).seeRight = false;
				registry.aggros.get(e).seeLeft = false;
			}
		}
	}
}

void updateShootTimer(Entity e, float elapsed_ms) {
	if (registry.peashooters.has(e)) {
		Peashooter& ps = registry.peashooters.get(e);
		ps.shoot_timer_ms = max(0.f, ps.shoot_timer_ms - elapsed_ms);
	}
}

void AISystem::enemyBehaviour(float elapsed_ms) {
	auto& crabs_registry = registry.crabs;
	for (uint i = 0; i < crabs_registry.size(); i++)
	{
		Entity entity = registry.crabs.entities[i];

		if (registry.aggros.has(entity)) {
			AggroCrabTree->evaluate(entity, conditionMap, actionMap, fActionMap);
		}
		else {
			CrabTree->evaluate(entity, conditionMap, actionMap, fActionMap);
		}
	}

	for (Entity entity : registry.golems.entities)
	{
		GolemTree->evaluate(entity, conditionMap, actionMap, fActionMap);
	}

	for (Entity entity : registry.slimes.entities)
	{
		SlimeTree->evaluate(entity, conditionMap, actionMap, fActionMap);
	}

	for (Entity entity : registry.peashooters.entities)
	{
		updateShootTimer(entity, elapsed_ms);
		PeashooterTree->evaluate(entity, conditionMap, actionMap, fActionMap);
	}


	for (Entity entity : registry.turtles.entities)
	{	
		TurtleTree->evaluate(entity, conditionMap, actionMap, fActionMap);
	}
}

std::unique_ptr<AISystem::DecisionTree> AISystem::makeAggroCrabDecisionTree() {

	auto root = std::make_unique<AISystem::DecisionTree>();
	root->condition = CONDITION::SeePlayerLeft;
	
	auto branch2 = std::make_unique<AISystem::DecisionTree>();
	branch2->action = ACTION::TurnLeft;
	root->trueBranch = std::move(branch2);

	auto branch3 = std::make_unique<AISystem::DecisionTree>();
	branch3->condition = CONDITION::SeePlayerRight;

	auto branch4 = std::make_unique<AISystem::DecisionTree>();
	branch4->action = ACTION::TurnRight;
	branch3->trueBranch = std::move(branch4);

	auto branch5 = std::make_unique<AISystem::DecisionTree>();
	branch5->condition = CONDITION::BlockLeft;

	auto branch6 = std::make_unique<AISystem::DecisionTree>();
	branch6->action = ACTION::TurnRight;
	branch5->trueBranch = std::move(branch6);

	auto branch7 = std::make_unique<AISystem::DecisionTree>();
	branch7->condition = CONDITION::BlockRight;

	auto branch8 = std::make_unique<AISystem::DecisionTree>();
	branch8->action = ACTION::TurnLeft;
	branch7->trueBranch = std::move(branch8);
	
	auto branch9 = std::make_unique<AISystem::DecisionTree>();
	branch7->falseBranch = std::move(branch9);

	branch5->falseBranch = std::move(branch7);
	branch3->falseBranch = std::move(branch5);
	root->falseBranch = std::move(branch3);

	return root;
}

std::unique_ptr<AISystem::DecisionTree> AISystem::makeGolemDecisionTree() {
	auto root = std::make_unique<AISystem::DecisionTree>();
	root->condition = CONDITION::SeePlayerLeft;

	auto branch0 = std::make_unique<AISystem::DecisionTree>();
	branch0->faction = FACTION::SetSpeed;
	branch0->f = 40.0f;

	auto branch1 = std::make_unique<AISystem::DecisionTree>();
	branch1->action = ACTION::TurnLeft;
	branch0->followUpBranch = std::move(branch1);
	root->trueBranch = std::move(branch0);

	auto branch2 = std::make_unique<AISystem::DecisionTree>();
	branch2->condition = CONDITION::SeePlayerRight;

	auto branch3= std::make_unique<AISystem::DecisionTree>();
	branch3->faction = FACTION::SetSpeed;
	branch3->f = 40.0f;

	auto branch4 = std::make_unique<AISystem::DecisionTree>();
	branch4->action = ACTION::TurnRight;
	branch3->followUpBranch = std::move(branch1);
	branch2->trueBranch = std::move(branch3);

	auto branch5 = std::make_unique<AISystem::DecisionTree>();
	branch5->faction = FACTION::SetSpeed;
	branch5->f = 0;
	branch2->falseBranch = std::move(branch5);

	root->falseBranch = std::move(branch2);

	return root;
}

std::unique_ptr<AISystem::DecisionTree> AISystem::makeCrabDecisionTree() {
	auto root = std::make_unique<AISystem::DecisionTree>();
	root->condition = CONDITION::BlockLeft;

	auto branch0 = std::make_unique<AISystem::DecisionTree>();
	branch0->action = ACTION::TurnRight;
	root->trueBranch = std::move(branch0);

	auto branch1 = std::make_unique<AISystem::DecisionTree>();
	branch1->condition = CONDITION::BlockRight;

	auto branch2 = std::make_unique<AISystem::DecisionTree>();
	branch2->action = ACTION::TurnLeft;
	branch1->trueBranch = std::move(branch2);

	auto branch3 = std::make_unique<AISystem::DecisionTree>();
	branch1->falseBranch = std::move(branch3);

	root->falseBranch = std::move(branch1);

	return root;
}

std::unique_ptr<AISystem::DecisionTree> AISystem::makeSlimeDecisionTree() {
	auto root = std::make_unique<AISystem::DecisionTree>();
	root->condition = CONDITION::ReachDestination;

	auto doNothingBranch = std::make_unique<AISystem::DecisionTree>();
	root->falseBranch = std::move(doNothingBranch);

	auto shouldClimbUpBranch = std::make_unique<AISystem::DecisionTree>();
	shouldClimbUpBranch->condition = CONDITION::ShouldClimbUp;

	auto climbUpBranch = std::make_unique<AISystem::DecisionTree>();
	climbUpBranch->action = ACTION::ClimbUp;
	shouldClimbUpBranch->trueBranch = std::move(climbUpBranch);

	auto shouldClimbDownBranch = std::make_unique<AISystem::DecisionTree>();
	shouldClimbDownBranch->condition = CONDITION::ShouldClimbDown;
	
	auto climbDownBranch = std::make_unique<AISystem::DecisionTree>();
	climbDownBranch->action = ACTION::ClimbDown;
	shouldClimbDownBranch->trueBranch = std::move(climbDownBranch);

	auto shouldMoveLeftBranch = std::make_unique<AISystem::DecisionTree>();
	shouldMoveLeftBranch->condition = CONDITION::ShouldMoveLeft;

	auto moveLeftBranch = std::make_unique<AISystem::DecisionTree>();
	moveLeftBranch->action = ACTION::MoveLeft;
	shouldMoveLeftBranch->trueBranch = std::move(moveLeftBranch);

	auto shouldMoveRightBranch = std::make_unique<AISystem::DecisionTree>();
	shouldMoveRightBranch->condition = CONDITION::ShouldMoveRight;

	auto moveRightBranch = std::make_unique<AISystem::DecisionTree>();
	moveRightBranch->action = ACTION::MoveRight;
	shouldMoveRightBranch->trueBranch = std::move(moveRightBranch);

	auto invalidBranch = std::make_unique<AISystem::DecisionTree>();
	shouldMoveRightBranch->falseBranch = std::move(invalidBranch);

	shouldMoveLeftBranch->falseBranch = std::move(shouldMoveRightBranch);
	shouldClimbDownBranch->falseBranch = std::move(shouldMoveLeftBranch);
	shouldClimbUpBranch->falseBranch = std::move(shouldClimbDownBranch);
	root->trueBranch = std::move(shouldClimbUpBranch);

	return root;
}

std::unique_ptr<AISystem::DecisionTree> AISystem::makePeashooterDecisionTree() {

	auto root = std::make_unique<AISystem::DecisionTree>();
	root->condition = CONDITION::SeePlayerLeft;

	auto turnLeftBranch = std::make_unique<AISystem::DecisionTree>();
	turnLeftBranch->action = ACTION::TurnLeft;

	auto shootPeaBranch1 = std::make_unique<AISystem::DecisionTree>();
	shootPeaBranch1->action = ACTION::ShootPea;
	turnLeftBranch->followUpBranch = std::move(shootPeaBranch1);
	root->trueBranch = std::move(turnLeftBranch);

	auto checkRightBranch = std::make_unique<AISystem::DecisionTree>();
	checkRightBranch->condition = CONDITION::SeePlayerRight;

	auto turnRightBranch = std::make_unique<AISystem::DecisionTree>();
	turnRightBranch->action = ACTION::TurnRight;

	auto shootPeaBranch2 = std::make_unique<AISystem::DecisionTree>();
	shootPeaBranch2->action = ACTION::ShootPea;
	turnRightBranch->followUpBranch = std::move(shootPeaBranch2);
	checkRightBranch->trueBranch = std::move(turnRightBranch);

	auto doNothingBranch = std::make_unique<AISystem::DecisionTree>();
	checkRightBranch->falseBranch = std::move(doNothingBranch);

	root->falseBranch = std::move(checkRightBranch);

	return root;
}

std::unique_ptr<AISystem::DecisionTree> AISystem::makeTurtleDecisionTree() {
	auto root = std::make_unique<AISystem::DecisionTree>();
	root->condition = CONDITION::BlockLeft;

	auto branch0 = std::make_unique<AISystem::DecisionTree>();
	branch0->action = ACTION::TurnRight;
	root->trueBranch = std::move(branch0);

	auto branch1 = std::make_unique<AISystem::DecisionTree>();
	branch1->condition = CONDITION::BlockRight;

	auto branch2 = std::make_unique<AISystem::DecisionTree>();
	branch2->action = ACTION::TurnLeft;
	branch1->trueBranch = std::move(branch2);

	auto branch3 = std::make_unique<AISystem::DecisionTree>();
	branch1->falseBranch = std::move(branch3);

	root->falseBranch = std::move(branch1);

	return root;
}

void AISystem::step(float elapsed_ms)
{
	aggrosVisionCheck();
	enemyBehaviour(elapsed_ms);

	(void)elapsed_ms; // placeholder to silence unused warning until implemented
}

void AISystem::init(RenderSystem* renderer_arg) {
	this->renderer = renderer_arg;

	conditionMap = {
		{ CONDITION::BlockLeft,      [this](Entity e) { return blockLeft(e); } },
		{ CONDITION::BlockRight,     [this](Entity e) { return blockRight(e); } },
		{ CONDITION::AtLedge,        [this](Entity e) { return atLedge(e); } },
		{ CONDITION::SeePlayerRight, [this](Entity e) { return seePlayerRight(e); } },
		{ CONDITION::SeePlayerLeft,  [this](Entity e) { return seePlayerLeft(e); } },
		{ CONDITION::ReachDestination,  [this](Entity e) { return reachDestination(e); } },
		{ CONDITION::ShouldClimbUp,     [this](Entity e) { return shouldClimbUp(e); } },
		{ CONDITION::ShouldClimbDown,   [this](Entity e) { return shouldClimbDown(e); } },
		{ CONDITION::ShouldMoveLeft,    [this](Entity e) { return shouldMoveLeft(e); } },
		{ CONDITION::ShouldMoveRight,   [this](Entity e) { return shouldMoveRight(e); } }
	};

	actionMap = {
		{ ACTION::TurnLeft,   [this](Entity e) { turnLeft(e); } },
		{ ACTION::TurnRight,  [this](Entity e) { turnRight(e); } },
		{ ACTION::ChangeXDir, [this](Entity e) { changeXDir(e); } },
		{ ACTION::ShootPea,   [this](Entity e) { shootPea(e); } },
		{ ACTION::ClimbUp,    [this](Entity e) { climbUp(e); } },
		{ ACTION::ClimbDown,  [this](Entity e) { climbDown(e); } },
		{ ACTION::MoveLeft,   [this](Entity e) { moveLeft(e); } },
		{ ACTION::MoveRight,  [this](Entity e) { moveRight(e); } }
	};

	fActionMap = {
	{ FACTION::SetSpeed,   [this](Entity e, float speed) { setSpeed(e, speed); } },
	};

	AggroCrabTree = makeAggroCrabDecisionTree();
	CrabTree = makeCrabDecisionTree();
	GolemTree = makeGolemDecisionTree();
	SlimeTree = makeSlimeDecisionTree();
	PeashooterTree = makePeashooterDecisionTree();
	TurtleTree = makeTurtleDecisionTree();
}