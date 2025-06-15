#include "GameManager.h"

#include "RenderManager.h"

void RenderManager::iInit()
{

}

void RenderManager::iUpdate()
{
	GameManager::GetInstance().GetGameState().UpdateRenderObject();

	glfwPollEvents();
	glfwSwapBuffers(GameManager::GetInstance().GetWindow());
}

void RenderManager::iShutdown()
{

}
