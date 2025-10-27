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
	startApplication(appWidth, appHeight);
}

Application::Application (int ApplicationWidth, int ApplicationHeight) {
	appWidth = ApplicationWidth;
	appHeight = ApplicationHeight;
	startApplication(ApplicationWidth, ApplicationHeight);
}

void Application::startApplication (int ApplicationWidth, int ApplicationHeight) {
	// context settings
	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	appWindow = glfwCreateWindow(ApplicationWidth, ApplicationHeight, "Prototip Disertatie", NULL, NULL);

	if (appWindow == NULL)
	{
		std::cout << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		return;
	}
	glfwMakeContextCurrent(appWindow);

	glfwSetInputMode(appWindow, GLFW_CURSOR, GLFW_CURSOR_DISABLED);      //disables cursor for free roam camera


	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
	{
		std::cout << "Failed to initialize GLAD" << std::endl;
		return;
	}


	glViewport(0, 0, ApplicationWidth, ApplicationHeight);

	glfwSetFramebufferSizeCallback(appWindow, AppUtils::framebuffer_size_callback);  //window resizing updates
	glfwSetCursorPosCallback(appWindow, mouse_callback);					//mouse movement updates

}

void Application::mouse_callback(GLFWwindow* window, double xpos, double ypos) {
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

	appCamera.processMouseInput(xoffset,yoffset);
}

void AppUtils::framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
	glViewport(0, 0, width, height);
}

void Application::processAppUserInput(GLFWwindow * window)
{
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
		glfwSetWindowShouldClose(window, true);
}

void Application::processApplicationUpdates() {
	processAppUserInput(appWindow);
	appCamera.processKeyboardInput(appWindow);
}