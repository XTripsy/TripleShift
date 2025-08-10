#include <iostream>
#include <imgui/imgui.h>
#include <imgui/imgui_impl_glfw.h>
#include <imgui/imgui_impl_opengl3.h>

#include "GameManager.h"
#include "InputManager.h"

#include "Level.h"

#include "PauseState.h"

PauseState::PauseState()
{
	InputManager::GetInstance().BindKeyFunction(std::bind(&PauseState::UnPause, this), GLFW_KEY_ESCAPE, EInputEventType::ePress, EGameState::ePauseMenu);

	level = new Level();
}

void PauseState::UnPause()
{
	GameState& state = GameManager::GetInstance().GetGameState();
	state.ChangeState(state.GetEnumState(ETrasition::ePrevious));
}

void PauseState::iEnter()
{
	std::cout << "Pausee" << std::endl;
	level->LoadLevel("pause_level.json");
}

void PauseState::iUpdateLogic()
{
	GameState& state = GameManager::GetInstance().GetGameState();

	/*if (level->GetButtonIsClicked("resume"))
		state.ChangeState(state.GetEnumState(ETrasition::ePrevious));

	if (level->GetButtonIsClicked("main menu"))
		state.ChangeState(EGameState::eMainMenu);*/
}

void PauseState::iUpdateRenderObject()
{
	glClearColor(0.8f, 0.05f, 0.1f, 1.0f);
}

void PauseState::iUpdateRenderUI()
{
	ImGui::SetNextWindowPos(ImVec2(GameManager::GetInstance().GetSizeWindow().x / 2 - 75, GameManager::GetInstance().GetSizeWindow().y / 2));
	ImGui::SetNextWindowSize(ImGui::GetIO().DisplaySize);
	ImGui::SetNextWindowBgAlpha(0.0f);
	ImGui::Begin("##InvisibleWindow", nullptr,
		ImGuiWindowFlags_NoTitleBar |
		ImGuiWindowFlags_NoResize |
		ImGuiWindowFlags_AlwaysAutoResize |
		ImGuiWindowFlags_NoScrollbar |
		ImGuiWindowFlags_NoScrollWithMouse |
		ImGuiWindowFlags_NoBackground
	);

	level->UpdateRenderUI();

	ImGui::End();
}

void PauseState::iExit()
{

}
