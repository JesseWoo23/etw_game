#pragma once

#include <vector>
#include <map>

#include "tiny_ecs_registry.hpp"
#include "common.hpp"

class AISystem
{

	bool blockLeft(Entity e);
	bool blockRight(Entity e);
	bool atLedge(Entity e);
	bool seePlayerRight(Entity e);
	bool seePlayerLeft(Entity e);

	void turnLeft(Entity e);
	void turnRight(Entity e);
	void changeXDir(Entity e);
	void setSpeed(Entity e);
	void noAction(Entity e);

	enum class CONDITION {
		BlockLeft = 1,
		BlockRight = BlockLeft + 1,
		AtLedge = BlockRight + 1,
		SeePlayerRight = AtLedge + 1,
		SeePlayerLeft = SeePlayerRight + 1
	};

	enum class ACTION {
		TurnLeft = 1,
		TurnRight = TurnLeft + 1,
		ChangeXDir = TurnRight + 1,
		SetSpeed = ChangeXDir + 1,
		NoAction = SetSpeed + 1
	};

	std::map<CONDITION, std::function<bool(Entity)>> conditionMap;
	std::map<ACTION, std::function<void(Entity)>> actionMap;

	struct DecisionTree {
		std::function<bool(Entity)> condition = nullptr;
		std::function<void(Entity)> action = nullptr;

		std::unique_ptr<DecisionTree> trueBranch = nullptr;
		std::unique_ptr<DecisionTree> falseBranch = nullptr;

		void traverse(Entity e) const {
			if (condition) {
				bool result = condition(e);
				if (result && trueBranch) {
					trueBranch->traverse(e);
				}
				else if (!result && falseBranch) {
					falseBranch->traverse(e);
				}
			}
			else if (action) {
				action(e);
			}
		}
	};

	DecisionTree AggroCrabTree;
	std::unique_ptr<AISystem::DecisionTree> AISystem::makeCrabDecisionTree();

public:
	void step(float elapsed_ms);

	void init();
};