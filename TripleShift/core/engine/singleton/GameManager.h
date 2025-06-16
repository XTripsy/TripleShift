#ifndef GAMEMANAGER_H
#define GAMEMANAGER_H

#include <memory>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include "singleton.h"
#include "GameState.h"

class TurnTimer;

class GameManager : public singleton<GameManager>
{
public:
	GameManager() = default;
	~GameManager() = default;

public:
	void CreateMainWindow(float x, float y);
	GLFWwindow* GetWindow();
	glm::vec2& GetSizeWindow();
	void SetIsExit(bool value);
	bool GetIsExit();

	GameState& GetGameState();

private:
	GLFWwindow* window;
	glm::vec2* v2Size_window;
	bool bIsExit;

	std::unique_ptr<GameState> game_state;

public:
	virtual void iInit() override;
	virtual void iUpdate() override;
	virtual void iShutdown() override;
};

#endif