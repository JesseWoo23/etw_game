#pragma once

#include <vector>
#include <map>
#include <memory>
#include <iostream>

#include "tiny_ecs_registry.hpp"
#include "common.hpp"
#include "world_init.hpp"
#include "render_system.hpp"

class AISystem
{
private:

	bool blockLeft(Entity e);
	bool blockRight(Entity e);
	bool atLedge(Entity e);
	bool seePlayerRight(Entity e);
	bool seePlayerLeft(Entity e);
	bool reachDestination(Entity e);
	bool shouldClimbUp(Entity e);
	bool shouldClimbDown(Entity e);
	bool shouldMoveLeft(Entity e);
	bool shouldMoveRight(Entity e);

	void turnLeft(Entity e);
	void turnRight(Entity e);
	void changeXDir(Entity e);
	void shootPea(Entity e);
	void climbUp(Entity e);
	void climbDown(Entity e);
	void moveLeft(Entity e);
	void moveRight(Entity e);

	void setSpeed(Entity e, float speed);

	enum class CONDITION {
		BlockLeft = 1,
		BlockRight = BlockLeft + 1,
		AtLedge = BlockRight + 1,
		SeePlayerRight = AtLedge + 1,
		SeePlayerLeft = SeePlayerRight + 1,
		ReachDestination = SeePlayerLeft + 1,
		ShouldClimbUp = ReachDestination + 1,
		ShouldClimbDown = ShouldClimbUp + 1,
		ShouldMoveLeft = ShouldClimbDown + 1,
		ShouldMoveRight = ShouldMoveLeft + 1,
		NoCondition = ShouldMoveRight + 1
	};

	enum class ACTION {
		TurnLeft = 1,
		TurnRight = TurnLeft + 1,
		ChangeXDir = TurnRight + 1,
		ShootPea = ChangeXDir + 1,
		ClimbUp = ShootPea + 1,
		ClimbDown = ClimbUp + 1,
		MoveLeft = ClimbDown + 1,
		MoveRight = MoveLeft + 1,
		NoAction = MoveRight + 1,
	};

	enum class FACTION {
		SetSpeed = 1,
		NoAction = SetSpeed + 1
	};

	RenderSystem* renderer;

	std::map<CONDITION, std::function<bool(Entity)>> conditionMap;
	std::map<ACTION, std::function<void(Entity)>> actionMap;
	std::map<FACTION, std::function<void(Entity, float)>> fActionMap;

	struct DecisionTree {
		CONDITION condition = CONDITION::NoCondition;
		ACTION action = ACTION::NoAction;
		FACTION faction = FACTION::NoAction;
		float f = 0;

		std::unique_ptr<DecisionTree> trueBranch = nullptr;
		std::unique_ptr<DecisionTree> falseBranch = nullptr;
		std::unique_ptr<DecisionTree> followUpBranch = nullptr;

		void evaluate(Entity e, 
			const std::map<CONDITION, std::function<bool(Entity)>>& condMap,
			const std::map<ACTION, std::function<void(Entity)>>& actMap,
			const std::map<FACTION, std::function<void(Entity, float)>>& fActMap) const {
			if (condition != CONDITION::NoCondition) {
				bool result = condMap.at(condition)(e);
				if (result && trueBranch) {
					trueBranch->evaluate(e, condMap, actMap, fActMap);
				}
				else if (!result && falseBranch) {
					falseBranch->evaluate(e, condMap, actMap, fActMap);
				}

			}
			else if (action != ACTION::NoAction) {
				actMap.at(action)(e);
				if (followUpBranch != nullptr) {
					followUpBranch->evaluate(e, condMap, actMap, fActMap);
				}
				return;
			}
			else if (faction != FACTION::NoAction) {
				fActMap.at(faction)(e, f);
				if (followUpBranch != nullptr) {
					followUpBranch->evaluate(e, condMap, actMap, fActMap);
				}
				return;
			}
		}
	};

	std::unique_ptr<AISystem::DecisionTree> AggroCrabTree;
	std::unique_ptr<AISystem::DecisionTree> makeAggroCrabDecisionTree();

	std::unique_ptr<AISystem::DecisionTree> CrabTree;
	std::unique_ptr<AISystem::DecisionTree> makeCrabDecisionTree();

	std::unique_ptr<AISystem::DecisionTree> GolemTree;
	std::unique_ptr<AISystem::DecisionTree> makeGolemDecisionTree();

	std::unique_ptr<AISystem::DecisionTree> SlimeTree;
	std::unique_ptr<AISystem::DecisionTree> makeSlimeDecisionTree();

	std::unique_ptr<AISystem::DecisionTree> PeashooterTree;
	std::unique_ptr<AISystem::DecisionTree> makePeashooterDecisionTree();

	std::unique_ptr<DecisionTree> TurtleTree;
	std::unique_ptr<AISystem::DecisionTree> makeTurtleDecisionTree();


	void enemyBehaviour(float elapsed_ms);
	
public:
	void step(float elapsed_ms);
	void init(RenderSystem* renderer_arg);
};