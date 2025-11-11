#pragma once
#include <world/primitives.h>

using namespace primitives;

class InputManager {
private:
	primitive* referenceObject;
public:
	void assignReferenceObject(primitive *referenceObject);
	void processKeyboardInput(GLFWwindow* window);
};
