#include "core/gui.h"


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

void gui::newGuiFrame() {
	ImGui_ImplOpenGL3_NewFrame();
	ImGui_ImplGlfw_NewFrame();
	ImGui::NewFrame();
	//ImGui::ShowDemoWindow();
	gui::showInfoWindow();
	gui::showHierarchyWindow();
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

void gui::showHierarchyWindow() {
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

	//ImGui::SameLine(ImGui::GetWindowWidth() - 10); // push to right edge
	if (ImGui::ArrowButton("##collapseArrow", collapsed ? ImGuiDir_Left : ImGuiDir_Right))
	{
		collapsed = !collapsed; // toggle collapsed state
	}

	// Optionally, skip drawing content if collapsed
	if (!collapsed)
	{
		ImGui::Text("Hierarchy Window!");
	}
	
	ImGui::End();
}