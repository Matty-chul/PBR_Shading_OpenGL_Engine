#include <core/application.h>


bool Application::firstMouse = true;
float Application::lastX = 300;
float Application::lastY = 450;
sceneCamera Application::appCamera;


Application::Application () {
	appWidth = 600;
	appHeight = 900;

	firstMouse = true;

	lastX = appWidth / 2;
	lastY = appHeight / 2;

	cursorState = GLFW_CURSOR_DISABLED;

	startApplication(appWidth, appHeight);
}

Application::Application (int ApplicationWidth, int ApplicationHeight) {
	appWidth = ApplicationWidth;
	appHeight = ApplicationHeight;

	cursorState = GLFW_CURSOR_DISABLED;

	startApplication(ApplicationWidth, ApplicationHeight);
}

void Application::startApplication (int ApplicationWidth, int ApplicationHeight) {
	// context settings
	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	appWindow = glfwCreateWindow(ApplicationWidth, ApplicationHeight, "Prototip Disertatie", NULL, NULL);
	glfwSetWindowUserPointer(appWindow, this);

	if (appWindow == NULL)
	{
		std::cout << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		return;
	}
	glfwMakeContextCurrent(appWindow);

	glfwSetInputMode(appWindow, GLFW_CURSOR, cursorState);      //disables cursor for free roam camera


	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
	{
		std::cout << "Failed to initialize GLAD" << std::endl;
		return;
	}


	glViewport(0, 0, ApplicationWidth, ApplicationHeight);

	glfwSetFramebufferSizeCallback(appWindow, AppUtils::framebuffer_size_callback);  //window resizing updates
	glfwSetMouseButtonCallback(appWindow, AppUtils::mouse_button_callback);
	glfwSetKeyCallback(appWindow, AppUtils::key_callback);
	glfwSetCursorPosCallback(appWindow, mouse_callback);					//mouse movement updates


}

void Application::mouse_callback(GLFWwindow* window, double xpos, double ypos) {
	Application* application = static_cast<Application*>(glfwGetWindowUserPointer(window));
	if (firstMouse)
	{
		lastX = xpos;
		lastY = ypos;
		firstMouse = false;
	}

	float xoffset = xpos - lastX;
	float yoffset = lastY - ypos;
	lastX = xpos;
	lastY = ypos;

	if (application->cursorState == GLFW_CURSOR_DISABLED) {
		appCamera.processMouseInput(xoffset, yoffset);
	}
	
}

void Application::processAppUserInput(GLFWwindow* window)
{
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
		glfwSetWindowShouldClose(window, true);
}

void Application::processApplicationUpdates() {

	if (appCamera.enabled) {
		appCamera.processKeyboardInput(appWindow);
	}
	else inputManager.processKeyboardInput(appWindow);
	
}

void AppUtils::framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
	glViewport(0, 0, width, height);
}

void AppUtils::mouse_button_callback(GLFWwindow* window, int button, int action, int mods)
{
	Application* application = static_cast<Application*>(glfwGetWindowUserPointer(window));
	if (button == GLFW_MOUSE_BUTTON_RIGHT && action == GLFW_PRESS) {
		std::cout << "Right button pressed\n";
		application->appCamera.enabled = !application->appCamera.enabled;
		//std::cout << "Width: " << application->appWidth << "\nHeight: " << application->appHeight << "\n";

	}
	else if (button == GLFW_MOUSE_BUTTON_RIGHT && action == GLFW_RELEASE) {
		std::cout << "Right button released\n";
		application->appCamera.enabled = !application->appCamera.enabled;

	}
}

void AppUtils::key_callback(GLFWwindow* window, int key, int scancode, int action, int mods) {

	Application* application = static_cast<Application*>(glfwGetWindowUserPointer(window));


	if (key == GLFW_KEY_T && action == GLFW_PRESS && mods == GLFW_MOD_SHIFT) {
		if (application->cursorState != GLFW_CURSOR_DISABLED) {
			std::cout << "DISABLING CURSOR\n\n";
			application->cursorState = GLFW_CURSOR_DISABLED;
			glfwSetInputMode(window, GLFW_CURSOR, application->cursorState);
		}
		
	}
	else if (key == GLFW_KEY_T && action == GLFW_PRESS) {
		if (application->cursorState != GLFW_CURSOR_NORMAL) {
			std::cout << "ENABLING CURSOR\n\n";
			application->cursorState = GLFW_CURSOR_NORMAL;
			glfwSetInputMode(window, GLFW_CURSOR, application->cursorState);
		
		}
		
	}

	if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
		std::cout << "Closing app...\n\n";
		glfwSetWindowShouldClose(window, true);
	}
	if (key == GLFW_KEY_1 && action == GLFW_PRESS) {
		std::cout << "Test\n";
		
	}
}

