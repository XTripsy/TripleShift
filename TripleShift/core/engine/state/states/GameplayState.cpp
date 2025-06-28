#include <iostream>
#include <GLFW/glfw3.h>

#include "GameManager.h"
#include "InputManager.h"

#include "Level.h"
#include "TurnTimer.h"
#include "PlayerController.h"

#include "Entity.h"
#include "Transform.h"

#include "GameplayState.h"

GameplayState::GameplayState()
{
	InputManager::GetInstance().BindKeyFunction(std::bind(&GameplayState::InputPlayerOne, this), GLFW_KEY_ESCAPE, EInputEventType::ePress, EGameState::eGameplayPlayerOne);
	InputManager::GetInstance().BindKeyFunction(std::bind(&GameplayState::InputPlayerTwo, this), GLFW_KEY_ESCAPE, EInputEventType::ePress, EGameState::eGameplayPlayerTwo);

	InputManager::GetInstance().BindKeyFunction(std::bind(&GameplayState::Up, this), GLFW_KEY_W, EInputEventType::ePress, EGameState::eGameplayPlayerOne);
	InputManager::GetInstance().BindKeyFunction(std::bind(&GameplayState::Down, this), GLFW_KEY_S, EInputEventType::ePress, EGameState::eGameplayPlayerOne);
	InputManager::GetInstance().BindKeyFunction(std::bind(&GameplayState::Left, this), GLFW_KEY_A, EInputEventType::ePress, EGameState::eGameplayPlayerOne);
	InputManager::GetInstance().BindKeyFunction(std::bind(&GameplayState::Right, this), GLFW_KEY_D, EInputEventType::ePress, EGameState::eGameplayPlayerOne);
	InputManager::GetInstance().BindKeyFunction(std::bind(&GameplayState::SelectGaco, this), GLFW_KEY_Q, EInputEventType::ePress, EGameState::eGameplayPlayerOne);

	InputManager::GetInstance().BindKeyFunction(std::bind(&GameplayState::Up, this), GLFW_KEY_UP, EInputEventType::ePress, EGameState::eGameplayPlayerTwo);
	InputManager::GetInstance().BindKeyFunction(std::bind(&GameplayState::Down, this), GLFW_KEY_DOWN, EInputEventType::ePress, EGameState::eGameplayPlayerTwo);
	InputManager::GetInstance().BindKeyFunction(std::bind(&GameplayState::Left, this), GLFW_KEY_LEFT, EInputEventType::ePress, EGameState::eGameplayPlayerTwo);
	InputManager::GetInstance().BindKeyFunction(std::bind(&GameplayState::Right, this), GLFW_KEY_RIGHT, EInputEventType::ePress, EGameState::eGameplayPlayerTwo);
	InputManager::GetInstance().BindKeyFunction(std::bind(&GameplayState::SelectGaco, this), GLFW_KEY_RIGHT_SHIFT, EInputEventType::ePress, EGameState::eGameplayPlayerTwo);

	level = new Level();

	turn_timer = new TurnTimer();
	turn_timer->SetDurationTimer(155.0f);
	turn_timer->StartTimer();

	player_controller = new PlayerController(level->GetEntity());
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

void GameplayState::Up()
{
	player_controller->ChangePosition(0, 1);
}

void GameplayState::Down()
{
	player_controller->ChangePosition(0, -1);
}

void GameplayState::Left()
{
	player_controller->ChangePosition(1, 0);
}

void GameplayState::Right()
{
	player_controller->ChangePosition(-1, 0);
}

void GameplayState::SelectGaco()
{
	player_controller->SelectBoard();
}

void GameplayState::iEnter()
{
	if (GameManager::GetInstance().GetGameState().GetEnumState(ETrasition::ePrevious) != EGameState::eGameplayPlayerOne &&
		GameManager::GetInstance().GetGameState().GetEnumState(ETrasition::ePrevious) != EGameState::eGameplayPlayerTwo)
	{
		level->LoadLevel("gameplay_level.json");
		player_controller->initGaco();
	}

	if (GameManager::GetInstance().GetGameState().GetEnumState(ETrasition::eCurrent) == EGameState::eGameplayPlayerOne)
		std::cout << "-----------------------inputPlayerOne--" << std::endl;

	if (GameManager::GetInstance().GetGameState().GetEnumState(ETrasition::eCurrent) == EGameState::eGameplayPlayerTwo)
		std::cout << "--inputPlayerTwo-----------------------" << std::endl;

	player_controller->ChangePosition(0, 0);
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
