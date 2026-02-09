#pragma once

#include <glad/glad.h> 
#include <GLFW/glfw3.h>

namespace engineTime {
	extern int fps;
	extern int frameCount;

	extern float deltaTime;
	extern float lastFrame;
	extern float timeAccumulator;

	float computeDeltaTime();
	float getEngineElapsedTime();
	
}
