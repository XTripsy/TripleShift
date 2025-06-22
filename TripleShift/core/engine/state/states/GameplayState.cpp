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
	turn_timer->SetDurationTimer(5.0f);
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
	if (GameManager::GetInstance().GetGameState().GetEnumState(ETrasition::ePrevious) != EGameState::eGameplayPlayerOne &&
		GameManager::GetInstance().GetGameState().GetEnumState(ETrasition::ePrevious) != EGameState::eGameplayPlayerTwo)
		level->LoadLevel("gameplay_level.json");

	if (GameManager::GetInstance().GetGameState().GetEnumState(ETrasition::eCurrent) == EGameState::eGameplayPlayerOne)
		std::cout << "-----------------------inputPlayerOne--" << std::endl;

	if (GameManager::GetInstance().GetGameState().GetEnumState(ETrasition::eCurrent) == EGameState::eGameplayPlayerTwo)
		std::cout << "--inputPlayerTwo-----------------------" << std::endl;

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
		//glfwSetWindowPos(GameManager::GetInstance().GetWindow(), 1000, 100);
		break;
	case EGameState::eGameplayPlayerTwo:
		//glfwSetWindowPos(GameManager::GetInstance().GetWindow(), 100, 100);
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
