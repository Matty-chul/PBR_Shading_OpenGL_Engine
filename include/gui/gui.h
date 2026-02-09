#pragma once

#include "world/scene_object.h"
#include "imgui/imgui.h"
#include "imgui/backends/imgui_impl_glfw.h"
#include "imgui/backends/imgui_impl_opengl3.h"
#include "time/time.h"

class gui {
private:
	bool         visibleInspector;
	sceneObject* inspectedObject;
public:
	gui();
	void startGui(GLFWwindow* window);
	void newGuiFrame(std::vector<sceneObject>& ObjectData);
	void renderGuiFrame();
	void terminateGui();

	void showInfoWindow();
	void showHierarchyWindow(std::vector<sceneObject>& ObjectData);
	void showInspectorWindow(sceneObject* ObjectData);
};