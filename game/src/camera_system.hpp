#pragma once

class CameraSystem
{
public:
	void step(float deltaTime);

private:
	const float DEATH_TIMER_MS = 1000.0f;
};