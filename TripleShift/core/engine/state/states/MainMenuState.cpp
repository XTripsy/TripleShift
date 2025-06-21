#include <iostream>
#include <functional>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <imgui/imgui.h>
#include <imgui/imgui_impl_glfw.h>
#include <imgui/imgui_impl_opengl3.h>

#include "GameManager.h"
#include "InputManager.h"

#include "Level.h"
#include "Entity.h"
#include "Transform.h"

#include "MainMenuState.h"

MainMenuState::MainMenuState()
{
	InputManager::GetInstance().BindKeyFunction(std::bind(&MainMenuState::InputTest, this), GLFW_KEY_TAB, EInputEventType::ePress, EGameState::eMainMenu);

	level = new Level();
}

void MainMenuState::InputTest()
{
	std::cout << "---------------------------------Input" << std::endl;
	Transform* t = level->GetEntity()->GetComponent<Transform>(1);
	std::cout << t->position.x << "|" << t->position.y << std::endl;
	std::cout << t->rotation << std::endl;
	std::cout << t->scale.x << "|" << t->scale.y << std::endl;
}

void MainMenuState::iEnter()
{
	std::cout << "UPDATE MAIN MENU" << std::endl;
	level->LoadLevel("mainmenu_level.json");
}

void MainMenuState::iUpdateLogic()
{
	if (level->GetButtonIsClicked("play"))
		GameManager::GetInstance().GetGameState().ChangeState(EGameState::eGameplayPlayerOne);

	if (level->GetButtonIsClicked("exit"))
	{
		GameManager::GetInstance().SetIsExit(true);
		glfwSetWindowShouldClose(GameManager::GetInstance().GetWindow(), GLFW_TRUE);
	}
}

void MainMenuState::iUpdateRenderObject()
{
	glClearColor(0.2f, 0.3f, 0.3f, 1.0f);

	level->UpdateRenderObject();
}

void MainMenuState::iUpdateRenderUI()
{
	ImGui::SetNextWindowPos(ImVec2(10, GameManager::GetInstance().GetSizeWindow().y / 2));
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

void MainMenuState::iExit()
{

}
