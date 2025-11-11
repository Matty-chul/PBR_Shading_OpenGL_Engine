#pragma once

#include <core/camera.h>
#include <core/inputManager.h>
#include <iostream>

class Application {

public:
	int appWidth, appHeight;

	GLFWwindow* appWindow;

	static sceneCamera appCamera;
	InputManager inputManager;

	int cursorState;
	static bool firstMouse ;
	static float lastX, lastY;

	Application();
	Application(int ApplicationWidth, int ApplicationHeight);



	
	static void mouse_callback(GLFWwindow* window, double xpos, double ypos);

	
	void processApplicationUpdates();
private:
	void processAppUserInput(GLFWwindow* window);
	void startApplication(int ApplicationWidth, int ApplicationHeight);

};

namespace AppUtils {
	void framebuffer_size_callback(GLFWwindow* window, int width, int height);
	void mouse_button_callback(GLFWwindow* window, int button, int action, int mods);
	void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods);
}
