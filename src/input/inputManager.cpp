#include <input/inputManager.h>

#define UP glm::vec3 (0,1,0)
#define DOWN glm::vec3 (0,-1,0)
#define LEFT glm::vec3 (-1,0,0)
#define RIGHT glm::vec3 (1,0,0)
#define FRONT glm::vec3 (0,0,1)
#define BACK glm::vec3 (0,0,-1)

void InputManager::assignReferenceObject(primitive* referenceObject) {
    if (this->referenceObject == referenceObject)
        return;
    this->referenceObject = referenceObject;
}

void InputManager::processKeyboardInput(GLFWwindow* window) {
	if (this->referenceObject == nullptr) {
        std::cout << "ERROR::INPUTMANAGER:: No referenceObject attached\n";
        return;
	}
	glm::mat4* referenceTransform = referenceObject->getTransform();

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        referenceObject->position.z -= 0.1f;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        referenceObject->position.z += 0.1f;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        referenceObject->position.x -= 0.1f;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        referenceObject->position.x += 0.1f;

}