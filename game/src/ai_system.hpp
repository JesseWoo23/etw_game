#pragma once

#include <vector>

#include "tiny_ecs_registry.hpp"
#include "common.hpp"

class AISystem
{
public:
	using ConditionFunc = std::function<bool(Motion&)>;
	using ActionFunc = std::function<void(Motion&)>;

	struct BehaviorNode {
		ConditionFunc condition;
		ActionFunc action;
	};

	std::unordered_map<std::string, ConditionFunc> conditionMap = {
	{"crab.blockRight", [](Motion& m) { return m.blockRight; }},
	{"crab.blockLeft",  [](Motion& m) { return m.blockLeft; }},
	};

	std::unordered_map<std::string, std::function<void(Motion&)>> actionMap = {
		{ "changeDir(crab)", [](Motion& m) { changeDir(m); } },
	};

	void step(float elapsed_ms);
};