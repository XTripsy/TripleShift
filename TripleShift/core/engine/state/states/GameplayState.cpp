#include <iostream>
#include <GLFW/glfw3.h>

#include "GameManager.h"
#include "InputManager.h"

#include "Level.h"
#include "TurnTimer.h"

#include "GameplayState.h"

GameplayState::GameplayState()
{
	InputManager::GetInstance().BindKeyFunction(std::bind(&GameplayState::InputPlayerOne, this), GLFW_KEY_ESCAPE, EInputEventType::ePress, EGameState::eGameplayPlayerOne);
	InputManager::GetInstance().BindKeyFunction(std::bind(&GameplayState::InputPlayerTwo, this), GLFW_KEY_ESCAPE, EInputEventType::ePress, EGameState::eGameplayPlayerTwo);

	level = new Level();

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
	level->LoadLevel("gameplay_level.json");
}

void GameplayState::iUpdateLogic()
{
	Timer();
}

void GameplayState::iUpdateRenderObject()
{
	level->UpdateRenderObject();

	switch (GameManager::GetInstance().GetGameState().GetEnumState(ETrasition::eCurrent))
	{
	case EGameState::eGameplayPlayerOne:

		break;
	case EGameState::eGameplayPlayerTwo:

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
