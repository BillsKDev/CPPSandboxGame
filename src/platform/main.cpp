#include <iostream>
#include <raylib.h>

#include <imgui.h>
#include <rlImGui.h>

#include <gameMain.h>

int main()
{
	SetConfigFlags(FLAG_WINDOW_RESIZABLE);
	InitWindow(800, 450, "Raylib window");
	SetExitKey(0);
	SetTargetFPS(240);

#pragma region imgui
	rlImGuiSetup(true);

	ImGuiIO& io = ImGui::GetIO();
	io.FontGlobalScale = 1.5f;
	io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
#pragma endregion

	if (!initGame())
		return 0;

	while (!WindowShouldClose())
	{
		BeginDrawing();
		ClearBackground(BLACK);

#pragma region imgui
		rlImGuiBegin();

		//docking settings
		ImGui::PushStyleColor(ImGuiCol_WindowBg, {});
		ImGui::PushStyleColor(ImGuiCol_DockingEmptyBg, {});
		ImGui::DockSpaceOverViewport(ImGui::GetMainViewport());
		ImGui::PopStyleColor(2);
#pragma endregion
		
		if (!updateGame()) 
			CloseWindow();

#pragma region imgui
		rlImGuiEnd();
#pragma endregion

		EndDrawing();
	}
	
	CloseWindow();
	closeGame();

#pragma region imgui
	rlImGuiShutdown();
#pragma endregion
	
	return 0;
}