#include <iostream>
#include <GLFW/glfw3.h>

#include "GameManager.h"
#include "InputManager.h"

#include "TurnTimer.h"

#include "GameplayState.h"

GameplayState::GameplayState()
{
	InputManager::GetInstance().BindKeyFunction(std::bind(&GameplayState::InputPlayerOne, this), GLFW_KEY_ESCAPE, EInputEventType::ePress, EGameState::eGameplayPlayerOne);
	InputManager::GetInstance().BindKeyFunction(std::bind(&GameplayState::InputPlayerTwo, this), GLFW_KEY_ESCAPE, EInputEventType::ePress, EGameState::eGameplayPlayerTwo);

	turn_timer = new TurnTimer();
	turn_timer->SetDurationTimer(20.0f);
	turn_timer->StartTimer();
}

void GameplayState::InputPlayerOne()
{
	std::cout << "-------------------------inputPlayerOne" << std::endl;
	GameManager::GetInstance().GetGameState().ChangeState(EGameState::ePauseMenu);
}

void GameplayState::InputPlayerTwo()
{
	std::cout << "-------------------------inputPlayerTwo" << std::endl;
	GameManager::GetInstance().GetGameState().ChangeState(EGameState::ePauseMenu);
}

void GameplayState::Timer()
{
	turn_timer->Update();

	if (!turn_timer->GetIsFinished()) return;

	EGameState next_state = (GameManager::GetInstance().GetGameState().GetEnumState(ETrasition::eCurrent) == EGameState::eGameplayPlayerOne) ? EGameState::eGameplayPlayerTwo : EGameState::eGameplayPlayerOne;
	GameManager::GetInstance().GetGameState().ChangeState(next_state);
	turn_timer->ResetTimer();
	turn_timer->StartTimer();
}

void GameplayState::iEnter()
{
	std::cout << "ENTER GAMEPLAY" << std::endl;
}

void GameplayState::iUpdateLogic()
{
	Timer();
}

void GameplayState::iUpdateRenderObject()
{
	switch (GameManager::GetInstance().GetGameState().GetEnumState(ETrasition::eCurrent))
	{
	case EGameState::eGameplayPlayerOne:
		glClearColor(0.5f, 0.2f, 0.5f, 1.0f);
		break;
	case EGameState::eGameplayPlayerTwo:
		glClearColor(0.2f, 0.5f, 0.2f, 1.0f);
		break;
	default:
		break;
	}
}

void GameplayState::iUpdateRenderUI()
{

}

void GameplayState::iExit()
{

}
