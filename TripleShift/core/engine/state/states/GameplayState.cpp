#include <iostream>
#include <functional>

#include "Entity.h"
#include "Transform.h"
#include "SpriteSystem.h"

#include "Level.h"
#include "TurnTimer.h"

#include "PlayerController.h"

#include "GameManager.h"
#include "InputManager.h"

#include "GameplayState.h"

GameplayState::GameplayState()
{
    const char* cursorPath = nullptr;
    int width, height, channels;
    GLFWimage image;

    cursorPath = "assets/UI/player 1 cursor.png";

    unsigned char* pixels = stbi_load(cursorPath, &width, &height, &channels, 4);
    image.width = width;
    image.height = height;
    image.pixels = pixels;

    cursor_player_1 = glfwCreateCursor(&image, 0, 0);

    stbi_image_free(pixels);

    cursorPath = "assets/UI/player 2 cursor.png";

    pixels = stbi_load(cursorPath, &width, &height, &channels, 4);
    image.width = width;
    image.height = height;
    image.pixels = pixels;

    cursor_player_2 = glfwCreateCursor(&image, 0, 0);

	level = new Level();

	turn_timer = new TurnTimer();
	turn_timer->SetEntity(level->GetEntity());
	turn_timer->SetDurationTimer(15.0f);
	turn_timer->StartTimer();

	player_controller = new PlayerController(*level->GetEntity(), GameManager::GetInstance().GetGameState().GetEnumState(ETrasition::eCurrent));
	player_controller->SetFunctionUpdateState([this]() { this->NextState(); });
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

void GameplayState::SelectGaco()
{
	level->GetSpriteSystem()->ReorderRender();
}

void GameplayState::iEnter()
{
	ImGuiIO& io = ImGui::GetIO();
	io.ConfigFlags |= ImGuiConfigFlags_NoMouseCursorChange;

	if (GameManager::GetInstance().GetGameState().GetEnumState(ETrasition::ePrevious) != EGameState::eGameplayPlayerOne &&
		GameManager::GetInstance().GetGameState().GetEnumState(ETrasition::ePrevious) != EGameState::eGameplayPlayerTwo)
		level->LoadLevel("gameplay_level.json");

	glfwSetCursor(GameManager::GetInstance().GetWindow(),
		(GameManager::GetInstance().GetGameState().GetEnumState(ETrasition::eCurrent) == EGameState::eGameplayPlayerOne) ?
		cursor_player_1 : cursor_player_2);
}

void GameplayState::iUpdateLogic()
{
	Timer();
}

void GameplayState::iUpdateRenderObject()
{
	level->UpdateRenderObject();
}

void GameplayState::iUpdateRenderUI()
{
	level->UpdateRenderUI();
}

void GameplayState::iExit()
{

}
