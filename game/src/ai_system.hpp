#pragma once

#include <vector>
#include <map>
#include <memory>
#include <iostream>

#include "tiny_ecs_registry.hpp"
#include "common.hpp"

class AISystem
{
private:

	bool blockLeft(Entity e);
	bool blockRight(Entity e);
	bool atLedge(Entity e);
	bool seePlayerRight(Entity e);
	bool seePlayerLeft(Entity e);

	void turnLeft(Entity e);
	void turnRight(Entity e);
	void changeXDir(Entity e);
	void setSpeed(Entity e);

	enum class CONDITION {
		BlockLeft = 1,
		BlockRight = BlockLeft + 1,
		AtLedge = BlockRight + 1,
		SeePlayerRight = AtLedge + 1,
		SeePlayerLeft = SeePlayerRight + 1,
		NoCondition = SeePlayerLeft + 1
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
		CONDITION condition = CONDITION::NoCondition;
		ACTION action = ACTION::NoAction;

		std::unique_ptr<DecisionTree> trueBranch = nullptr;
		std::unique_ptr<DecisionTree> falseBranch = nullptr;

		void evaluate(Entity e, 
			const std::map<CONDITION, std::function<bool(Entity)>>& condMap,
			const std::map<ACTION, std::function<void(Entity)>>& actMap) const {
			if (condition != CONDITION::NoCondition) {
				bool result = condMap.at(condition)(e);
				//std::cout << "Condition " << static_cast<int>(condition) << " = " << result << std::endl;
				if (result && trueBranch) {
					trueBranch->evaluate(e, condMap, actMap);
				}
				else if (!result && falseBranch) {
					falseBranch->evaluate(e, condMap, actMap);
				}

			}
			else if (action != ACTION::NoAction) {
				actMap.at(action)(e);
				//std::cout << (int) action << std::endl;
				return;
			}
		}
	};

	std::unique_ptr<AISystem::DecisionTree> AggroCrabTree;
	std::unique_ptr<AISystem::DecisionTree> makeAggroCrabDecisionTree();

	std::unique_ptr<AISystem::DecisionTree> CrabTree;
	std::unique_ptr<AISystem::DecisionTree> makeCrabDecisionTree();

	void enemyBehaviour(float elapsed_ms);
	
public:
	void step(float elapsed_ms);
	void init();
};