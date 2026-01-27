
#pragma once
#include <glad/glad.h> 
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>


class sceneCamera {
public:
	glm::vec3 cameraPos = glm::vec3(0.0f, 1.0f, 12.0f);
	glm::vec3 cameraFront = glm::vec3(0.0f, 2.0f, -1.0f);
	glm::vec3 cameraRight;
	glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);

	glm::mat4 cameraPerspective;

	float MouseSensitivity = 0.05f;
	

	float yaw;
	float pitch;

	bool enabled = false;

	sceneCamera();

	glm::mat4 getViewTransform();
	glm::mat4 getPrespectiveTransform();
	void processKeyboardInput(GLFWwindow* window);
	void processMouseInput(float xoffset, float yoffset, GLboolean constrainPitch = true);
private:
	void updateCameraVectors();

};