#include <iostream>
#include <imgui/imgui.h>
#include <imgui/imgui_impl_glfw.h>
#include <imgui/imgui_impl_opengl3.h>

#include "GameManager.h"
#include "InputManager.h"

#include "PauseState.h"

void PauseState::UnPause()
{
	GameState& state = GameManager::GetInstance().GetGameState();
	state.ChangeState(state.GetEnumState(ETrasition::ePrevious));
}

void PauseState::iEnter()
{
	std::cout << "Pausee" << std::endl;

	InputManager::GetInstance().BindKeyFunction(std::bind(&PauseState::UnPause, this), GLFW_KEY_ESCAPE, EInputEventType::ePress, EGameState::ePauseMenu);
}

void PauseState::iUpdateLogic()
{

}

void PauseState::iUpdateRenderObject()
{
	glClearColor(0.8f, 0.05f, 0.1f, 1.0f);
}

void PauseState::iUpdateRenderUI()
{
	glm::vec2 size_window = GameManager::GetInstance().GetSizeWindow();
	GameState& state = GameManager::GetInstance().GetGameState();

	ImGui::SetNextWindowPos(ImVec2(size_window.x / 2 - 75, size_window.y / 2));
	ImGui::SetNextWindowSize(ImGui::GetIO().DisplaySize);
	ImGui::SetNextWindowBgAlpha(0.0f);
	ImGui::Begin("##InvisibleWindow", nullptr,
		ImGuiWindowFlags_NoTitleBar |
		ImGuiWindowFlags_NoResize |
		ImGuiWindowFlags_AlwaysAutoResize |
		ImGuiWindowFlags_NoScrollbar |
		ImGuiWindowFlags_NoScrollWithMouse |
		ImGuiWindowFlags_NoBackground);

	if (ImGui::Button("Resume", ImVec2(150, 20)))
		state.ChangeState(state.GetEnumState(ETrasition::ePrevious));

	if (ImGui::Button("Main Menu", ImVec2(150, 20)))
		state.ChangeState(EGameState::eMainMenu);

	ImGui::End();
}

void PauseState::iExit()
{

}
