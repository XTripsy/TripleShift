#ifndef GAMEPLAYSTATE_H
#define GAMEPLAYSTATE_H

#include "state.h"

class PlayerController;
class TurnTimer;
class RayLine;

class GameplayState : public state
{
public:
	GameplayState();
	~GameplayState() = default;

private:
	void InputPlayerOne();
	void InputPlayerTwo();
	void Timer();
	void NextState();
	void Up();
	void Down();
	void Left();
	void Right();
	void SelectGaco();

	void MoveUp();
	void MoveDown();
	void MoveLeft();
	void MoveRight();

	void OnMouseClick();

private:
	PlayerController* player_controller;
	TurnTimer* turn_timer;
	//RayLine* ray_line;

public:
	virtual void iEnter() override;
	virtual void iUpdateLogic() override;
	virtual void iUpdateRenderObject() override;
	virtual void iUpdateRenderUI() override;
	virtual void iExit() override;
};

#endif