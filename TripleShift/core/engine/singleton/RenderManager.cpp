#include <glad/glad.h>
#include "GameManager.h"

#include "RenderManager.h"

void RenderManager::iInit()
{
	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_LESS);

	glEnable(GL_CULL_FACE);
	glCullFace(GL_BACK);

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

void RenderManager::iUpdate()
{
	glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
	glViewport(0, 0, GameManager::GetInstance().GetSizeWindow().x, GameManager::GetInstance().GetSizeWindow().y);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	/*glEnable(GL_DEPTH_TEST);
	glDepthMask(GL_FALSE);*/

	GameManager::GetInstance().GetGameState().UpdateRenderObject();

	//glDisable(GL_DEPTH_TEST);
	//glDepthMask(GL_TRUE);
}

void RenderManager::iShutdown()
{

}
