#include <iostream>
#include <GLFW/glfw3.h>

#include "GameManager.h"
#include "InputManager.h"

#include "GameOverState.h"

GameOverState::GameOverState()
{
	InputManager::GetInstance().BindKeyFunction(std::bind(&GameOverState::Exit, this), GLFW_KEY_A, EInputEventType::ePress, EGameState::eGameOver);
}

void GameOverState::Exit()
{
	std::cout << "-------------------------exit" << std::endl;
	glfwSetWindowShouldClose(GameManager::GetInstance().GetWindow(), GLFW_TRUE);
}

void GameOverState::iEnter()
{
	std::cout << "ENTER GAMEOVER" << std::endl;
}

void GameOverState::iUpdateLogic()
{
	
}

void GameOverState::iUpdateRenderObject()
{
	glClearColor(0.9f, 0.1f, 0.5f, 1.0f);
}

void GameOverState::iUpdateRenderUI()
{
	
}

void GameOverState::iExit()
{

}
