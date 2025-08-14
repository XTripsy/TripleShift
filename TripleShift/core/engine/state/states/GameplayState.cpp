#include <iostream>
#include <functional>

#include "Entity.h"
#include "Transform.h"
#include "SpriteSystem.h"

#include "Level.h"
#include "TurnTimer.h"
//#include "RayLine.h"
#include "PlayerController.h"

#include "GameManager.h"
#include "InputManager.h"

#include "GameplayState.h"

GameplayState::GameplayState()
{
	/*InputManager::GetInstance().BindKeyFunction(std::bind(&GameplayState::InputPlayerOne, this), GLFW_KEY_ESCAPE, EInputEventType::ePress, EGameState::eGameplayPlayerOne);
	InputManager::GetInstance().BindKeyFunction(std::bind(&GameplayState::InputPlayerTwo, this), GLFW_KEY_ESCAPE, EInputEventType::ePress, EGameState::eGameplayPlayerTwo);

	InputManager::GetInstance().BindKeyFunction(std::bind(&GameplayState::Up, this), GLFW_KEY_W, EInputEventType::ePress, EGameState::eGameplayPlayerOne);
	InputManager::GetInstance().BindKeyFunction(std::bind(&GameplayState::Down, this), GLFW_KEY_S, EInputEventType::ePress, EGameState::eGameplayPlayerOne);
	InputManager::GetInstance().BindKeyFunction(std::bind(&GameplayState::Left, this), GLFW_KEY_A, EInputEventType::ePress, EGameState::eGameplayPlayerOne);
	InputManager::GetInstance().BindKeyFunction(std::bind(&GameplayState::Right, this), GLFW_KEY_D, EInputEventType::ePress, EGameState::eGameplayPlayerOne);
	InputManager::GetInstance().BindKeyFunction(std::bind(&GameplayState::SelectGaco, this), GLFW_KEY_ENTER, EInputEventType::ePress, EGameState::eGameplayPlayerOne);

	InputManager::GetInstance().BindKeyFunction(std::bind(&GameplayState::Up, this), GLFW_KEY_UP, EInputEventType::ePress, EGameState::eGameplayPlayerTwo);
	InputManager::GetInstance().BindKeyFunction(std::bind(&GameplayState::Down, this), GLFW_KEY_DOWN, EInputEventType::ePress, EGameState::eGameplayPlayerTwo);
	InputManager::GetInstance().BindKeyFunction(std::bind(&GameplayState::Left, this), GLFW_KEY_LEFT, EInputEventType::ePress, EGameState::eGameplayPlayerTwo);
	InputManager::GetInstance().BindKeyFunction(std::bind(&GameplayState::Right, this), GLFW_KEY_RIGHT, EInputEventType::ePress, EGameState::eGameplayPlayerTwo);
	InputManager::GetInstance().BindKeyFunction(std::bind(&GameplayState::SelectGaco, this), GLFW_KEY_ENTER, EInputEventType::ePress, EGameState::eGameplayPlayerTwo);

	InputManager::GetInstance().BindKeyFunction(std::bind(&GameplayState::MoveUp, this), GLFW_KEY_I, EInputEventType::ePress, EGameState::eGameplayPlayerOne);
	InputManager::GetInstance().BindKeyFunction(std::bind(&GameplayState::MoveDown, this), GLFW_KEY_K, EInputEventType::ePress, EGameState::eGameplayPlayerOne);
	InputManager::GetInstance().BindKeyFunction(std::bind(&GameplayState::MoveLeft, this), GLFW_KEY_J, EInputEventType::ePress, EGameState::eGameplayPlayerOne);
	InputManager::GetInstance().BindKeyFunction(std::bind(&GameplayState::MoveRight, this), GLFW_KEY_L, EInputEventType::ePress, EGameState::eGameplayPlayerOne);*/

	//InputManager::GetInstance().BindMouseFunction(std::bind(&GameplayState::OnMouseClick, this), GLFW_MOUSE_BUTTON_1, EInputEventType::ePress, EGameState::eGameplayPlayerOne);

	level = new Level();
	//ray_line = new RayLine(*level->GetEntity());

	turn_timer = new TurnTimer();
	turn_timer->SetEntity(level->GetEntity());
	//turn_timer->SetDurationTimer(155.0f);
	turn_timer->SetDurationTimer(15.0f);
	turn_timer->StartTimer();

	player_controller = new PlayerController(*level->GetEntity(), GameManager::GetInstance().GetGameState().GetEnumState(ETrasition::eCurrent));
	player_controller->SetFunctionUpdateState([this]() { this->NextState(); });
	//player_controller = new PlayerController(*level->GetEntity());
}

void GameplayState::InputPlayerOne()
{
	GameManager::GetInstance().SetIsExit(true);
	glfwSetWindowShouldClose(GameManager::GetInstance().GetWindow(), GLFW_TRUE);
	//std::cout << "-------------------------inputPlayerOne" << std::endl;
	//GameManager::GetInstance().GetGameState().ChangeState(EGameState::ePauseMenu);
}

void GameplayState::InputPlayerTwo()
{
	GameManager::GetInstance().SetIsExit(true);
	glfwSetWindowShouldClose(GameManager::GetInstance().GetWindow(), GLFW_TRUE);
	//std::cout << "-------------------------inputPlayerTwo" << std::endl;
	//GameManager::GetInstance().GetGameState().ChangeState(EGameState::ePauseMenu);
}

void GameplayState::Timer()
{
	turn_timer->Update();

	if (!turn_timer->GetIsFinished()) return;

	NextState();
}

void GameplayState::NextState()
{
	EGameState next_state = (GameManager::GetInstance().GetGameState().GetEnumState(ETrasition::eCurrent) == EGameState::eGameplayPlayerOne) ? EGameState::eGameplayPlayerTwo : EGameState::eGameplayPlayerOne;
	GameManager::GetInstance().GetGameState().ChangeState(next_state);
	turn_timer->ResetTimer();
	turn_timer->StartTimer();
}

void GameplayState::Up()
{
	//player_controller->ChangePosition(0, 1);
}

void GameplayState::Down()
{
	//player_controller->ChangePosition(0, -1);
}

void GameplayState::Left()
{
	//player_controller->ChangePosition(1, 0);
}

void GameplayState::Right()
{
	//player_controller->ChangePosition(-1, 0);
}

void GameplayState::SelectGaco()
{
	//player_controller->SelectBoard();
	level->GetSpriteSystem()->ReorderRender();
}

void GameplayState::MoveUp()
{
	level->GetEntity()->GetComponent<Transform>(200)->position.y += 0.01f;

	std::cout << level->GetEntity()->GetComponent<Transform>(200)->position.x << std::endl;
	std::cout << level->GetEntity()->GetComponent<Transform>(200)->position.y << std::endl;
	std::cout << "----------------------------------------------" << std::endl;
}

void GameplayState::MoveDown()
{
	level->GetEntity()->GetComponent<Transform>(200)->position.y -= 0.01f;

	std::cout << level->GetEntity()->GetComponent<Transform>(200)->position.x << std::endl;
	std::cout << level->GetEntity()->GetComponent<Transform>(200)->position.y << std::endl;
	std::cout << "----------------------------------------------" << std::endl;
}

void GameplayState::MoveLeft()
{
	level->GetEntity()->GetComponent<Transform>(200)->position.x -= 0.01f;

	std::cout << level->GetEntity()->GetComponent<Transform>(200)->position.x << std::endl;
	std::cout << level->GetEntity()->GetComponent<Transform>(200)->position.y << std::endl;
	std::cout << "----------------------------------------------" << std::endl;
}

void GameplayState::MoveRight()
{
	level->GetEntity()->GetComponent<Transform>(200)->position.x += 0.01f;

	std::cout << level->GetEntity()->GetComponent<Transform>(200)->position.x << std::endl;
	std::cout << level->GetEntity()->GetComponent<Transform>(200)->position.y << std::endl;
	std::cout << "----------------------------------------------" << std::endl;
}

void GameplayState::OnMouseClick()
{
	//Entity* temp = ray_line->ShootRayLine();

	/*for (int i = -1; i > -10; i--)
	{
		level->GetEntity()->GetComponent<Sprite>(i)->ChangeColor(glm::vec3(1, 1, 1));
	}

	int temp = ray_line->ShootRayLine();
	level->GetEntity()->GetComponent<Sprite>(temp)->ChangeColor(glm::vec3(1.3f, 1.3f, 1.3f));*/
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

	std::string info = (GameManager::GetInstance().GetGameState().GetEnumState(ETrasition::eCurrent) == EGameState::eGameplayPlayerOne) ? "assets/UI/info wasd.png" : "assets/UI/info arrow.png";
	level->GetEntity()->GetComponent<Sprite>(199)->ChangeTexture(info);

	//player_controller->ChangePosition(0, 0);
}

void GameplayState::iUpdateLogic()
{
	Timer();

	/*int temp = ray_line->ShootRayLine();
	level->GetEntity()->GetComponent<Sprite>(temp)->ChangeColor(glm::vec3(1.3f, 1.3f, 1.3f));*/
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
	level->UpdateRenderUI();
}

void GameplayState::iExit()
{

}
