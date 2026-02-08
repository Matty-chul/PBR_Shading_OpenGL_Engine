#pragma once

#include "imgui/imgui.h"
#include "imgui/backends/imgui_impl_glfw.h"
#include "imgui/backends/imgui_impl_opengl3.h"
#include "time/time.h"

namespace gui {
	void startGui(GLFWwindow* window);
	void newGuiFrame();
	void renderGuiFrame();
	void terminateGui();

	void showInfoWindow();
	void showHierarchyWindow();
}