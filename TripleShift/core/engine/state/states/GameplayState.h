#ifndef GAMEPLAYSTATE_H
#define GAMEPLAYSTATE_H

#include "state.h"

class GLFWcursor;
class PlayerController;
class TurnTimer;
class RayLine;

class GameplayState : public state
{
public:
	GameplayState();
	~GameplayState() = default;

private:
	void Timer();
	void NextState();
	void ChangeGacoVisual();

private:
	GLFWcursor* cursor_player_1;
	GLFWcursor* cursor_player_2;

	PlayerController* player_controller;
	TurnTimer* turn_timer;

public:
	virtual void iEnter() override;
	virtual void iUpdateLogic() override;
	virtual void iUpdateRenderObject() override;
	virtual void iUpdateRenderUI() override;
	virtual void iExit() override;
};

#endif