#include "GameManager.h"

void GameManager::CreateMainWindow(float x, float y)
{
	if (window) return;
	v2Size_window = new glm::vec2(x, y);
	window = glfwCreateWindow(v2Size_window->x, v2Size_window->y, "TripleShift", NULL, NULL);
}

GLFWwindow* GameManager::GetWindow()
{
	return window;
}

glm::vec2& GameManager::GetSizeWindow()
{
	return *v2Size_window;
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
