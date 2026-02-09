#include <time/time.h>

namespace engineTime {
	int fps = 0;
	int frameCount = 0;

	float deltaTime = 0.0f;
	float lastFrame = 0.0f;
	float timeAccumulator = 0.0f;
}


float engineTime::computeDeltaTime() {

	float currentFrame = glfwGetTime();

	deltaTime = currentFrame - lastFrame;
	lastFrame = currentFrame;

	frameCount += 1;
	timeAccumulator += deltaTime;

	if (timeAccumulator > 1.0f) {
		timeAccumulator = 0.0f;
		fps = frameCount;
		frameCount = 0;
	}
	return deltaTime;
}

float engineTime::getEngineElapsedTime() {
	return  glfwGetTime();
}

