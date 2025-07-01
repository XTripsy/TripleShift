#include "GameManager.h"

void GameManager::CreateMainWindow(float x, float y)
{
	if (window) return;
	v2Size_window = new glm::vec2(x, y);
	glfwWindowHint(GLFW_TRANSPARENT_FRAMEBUFFER, GLFW_TRUE);
	glfwWindowHint(GLFW_DECORATED, GLFW_FALSE);
	GLFWmonitor* primaryMonitor = glfwGetPrimaryMonitor();
	const GLFWvidmode* mode = glfwGetVideoMode(primaryMonitor);
	window = glfwCreateWindow(v2Size_window->x, v2Size_window->y, "TripleShift", NULL, NULL);
	int xPos = (mode->width - v2Size_window->x) / 2;
	int yPos = (mode->height - v2Size_window->y) / 2;
	glfwSetWindowPos(window, xPos, yPos);
}

GLFWwindow* GameManager::GetWindow()
{
	return window;
}

glm::vec2& GameManager::GetSizeWindow()
{
	return *v2Size_window;
}

void GameManager::SetIsExit(bool value)
{
	bIsExit = value;
}

bool GameManager::GetIsExit()
{
	return bIsExit;
}

GameState& GameManager::GetGameState()
{
	return *game_state.get();
}

void GameManager::iInit()
{
	game_state = std::make_unique<GameState>();
	game_state->Init();
}

void GameManager::iUpdate()
{
	game_state->UpdateLogic();
}

void GameManager::iShutdown()
{

}
