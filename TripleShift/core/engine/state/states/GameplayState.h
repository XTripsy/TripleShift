#ifndef GAMEPLAYSTATE_H
#define GAMEPLAYSTATE_H

#include "state.h"

class TurnTimer;

class GameplayState : public state
{
public:
	GameplayState() = default;
	~GameplayState() = default;

private:
	void InputPlayerOne();
	void InputPlayerTwo();
	void Timer();

private:
	TurnTimer* turn_timer;

public:
	virtual void iEnter() override;
	virtual void iUpdateLogic() override;
	virtual void iUpdateRenderObject() override;
	virtual void iUpdateRenderUI() override;
	virtual void iExit() override;
};

#endif