#include "gui/gui.h"

gui::gui() {
	visibleInspector = false;
	inspectedObject = nullptr;
}

void gui::startGui(GLFWwindow* window) {
	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO();
	io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;     // Enable Keyboard Controls
	io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;      // Enable Gamepad Controls
	io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;         // IF using Docking Branch

	// Setup Platform/Renderer backends
	ImGui_ImplGlfw_InitForOpenGL(window, true);          // Second param install_callback=true will install GLFW callbacks and chain to existing ones.
	ImGui_ImplOpenGL3_Init();
}

void gui::newGuiFrame(std::vector<sceneObject>&ObjectData) {
	ImGui_ImplOpenGL3_NewFrame();
	ImGui_ImplGlfw_NewFrame();
	ImGui::NewFrame();
	//ImGui::ShowDemoWindow();
	gui::showInfoWindow();
	gui::showHierarchyWindow(ObjectData);
	if (visibleInspector) showInspectorWindow(inspectedObject);
}

void gui::renderGuiFrame() {
	ImGui::Render();
	ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

void gui::terminateGui() {
	ImGui_ImplOpenGL3_Shutdown();
	ImGui_ImplGlfw_Shutdown();
	ImGui::DestroyContext();
}

void gui::showInfoWindow() {
	ImGuiWindowFlags flags =
		ImGuiWindowFlags_NoDecoration |
		ImGuiWindowFlags_AlwaysAutoResize |
		ImGuiWindowFlags_NoSavedSettings |
		ImGuiWindowFlags_NoFocusOnAppearing |
		ImGuiWindowFlags_NoNav |
		ImGuiWindowFlags_NoBackground;

	const ImGuiViewport* main_viewport = ImGui::GetMainViewport();
	ImGui::SetNextWindowPos(ImVec2(main_viewport->WorkPos.x + main_viewport->WorkSize.x, main_viewport->WorkPos.y), ImGuiCond_Always, ImVec2(1.0f,0.0f));
	//ImGui::SetNextWindowSize(ImVec2(550, 680), ImGuiCond_FirstUseEver);

	ImGui::Begin("InfoWindow", nullptr, flags);
	ImGui::Text("Imgui version: %s",IMGUI_VERSION);
	ImGui::Text("Viewport: (%d,%d)", static_cast<int> (main_viewport->WorkSize.x), static_cast<int> (main_viewport->WorkSize.y));
	ImGui::Text("FPS: %d", engineTime::fps);
	ImGui::Text("Elapsed Time (s): %4.2f", engineTime::getEngineElapsedTime());
	ImGui::End();
}

void gui::showHierarchyWindow(std::vector<sceneObject>& ObjectData) {
	int HierarchySize = ObjectData.size();
	bool collapsed = false;
	ImGuiWindowFlags flags =
		ImGuiWindowFlags_NoDecoration |
		ImGuiWindowFlags_AlwaysAutoResize |
		ImGuiWindowFlags_NoSavedSettings |
		ImGuiWindowFlags_NoFocusOnAppearing |
		ImGuiWindowFlags_NoNav;
	
	const ImGuiViewport* main_viewport = ImGui::GetMainViewport();
	ImGui::SetNextWindowPos(ImVec2(main_viewport->WorkPos.x, main_viewport->WorkPos.y), ImGuiCond_Always, ImVec2(0.0f, 0.0f));
	ImGui::SetNextWindowSize(ImVec2(main_viewport->WorkSize.x/10, main_viewport->WorkSize.y), ImGuiCond_Always);


	ImGui::Begin ("HierarchyWindow", nullptr, flags);

	if (ImGui::CollapsingHeader("Scene Hierarchy")) {
		for (unsigned int i = 0; i < HierarchySize; i++) {
			if (ImGui::Button(ObjectData[i].getObjectName().c_str(), ImVec2(-FLT_MIN, 0))) {
				visibleInspector = true;
				inspectedObject = &ObjectData[i];
				showInspectorWindow(inspectedObject);
			};
		}
	}

	
	

	
	ImGui::End();
}

void gui::showInspectorWindow(sceneObject* object) {
	bool show_window = true;
	
	float* inspectorPosition;
	float* inspectorRotation;
	float* inspectorScale;
	float* inspectorColor;
	{
		glm::vec3 position = object->getObjectPosition();
		inspectorPosition  = new float[3] {position.x, position.y, position.z};

		glm::vec3 rotation = object->getObjectRotation();
		inspectorRotation  = new float[3] {rotation.x, rotation.y, rotation.z};

		glm::vec3 scale    = object->getObjectScale();
		inspectorScale     = new float[3] {scale.x, scale.y, scale.z};

		glm::vec3 color    = object->getObjectColor();
		inspectorColor     = new float[3] {color.x, color.y, color.z};
	}
	ImGuiWindowFlags flags =
		ImGuiWindowFlags_NoDecoration |
		ImGuiWindowFlags_AlwaysAutoResize |
		ImGuiWindowFlags_NoSavedSettings |
		ImGuiWindowFlags_NoFocusOnAppearing |
		ImGuiWindowFlags_NoNav;

	const ImGuiViewport* main_viewport = ImGui::GetMainViewport();

	ImGui::SetNextWindowPos(ImVec2(main_viewport->Size.x / 2, main_viewport->WorkSize.y / 2), ImGuiCond_FirstUseEver);
	ImGui::SetNextWindowSize(ImVec2(300, 400), ImGuiCond_Always);

	std::string windowName = "Inspector for " + object->getObjectName();
	ImGui::Begin("Inspector", nullptr, flags);
	ImGui::SeparatorText(windowName.c_str());

	ImGui::NewLine();
	ImGui::Text("Position");
	ImGui::InputFloat3("units", inspectorPosition);

	ImGui::NewLine();
	ImGui::Text("Rotation");
	ImGui::InputFloat3("degrees", inspectorRotation);

	ImGui::NewLine();
	ImGui::Text("Scale");
	ImGui::InputFloat3("size", inspectorScale);

	ImGui::NewLine();
	ImGui::Text("Color");
	ImGui::InputFloat3(" ", inspectorColor);


	ImGui::End();

	object->setObjectPosition(glm::vec3(inspectorPosition[0],inspectorPosition[1],inspectorPosition[2]));
	object->setObjectRotation(glm::vec3(inspectorRotation[0], inspectorRotation[1], inspectorRotation[2]));
	object->setObjectScale(glm::vec3(inspectorScale[0], inspectorScale[1], inspectorScale[2]));
	object->setObjectColor(glm::vec3(inspectorColor[0], inspectorColor[1], inspectorColor[2]));
}
