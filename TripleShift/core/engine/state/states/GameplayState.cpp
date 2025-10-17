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

    cursorPath = "assets/UI/Player_1_Cursor.png";

    unsigned char* pixels = stbi_load(cursorPath, &width, &height, &channels, 4);
    image.width = width;
    image.height = height;
    image.pixels = pixels;

    cursor_player_1 = glfwCreateCursor(&image, 0, 0);

    stbi_image_free(pixels);

    cursorPath = "assets/UI/Player_2_Cursor.png";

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

void GameplayState::ChangeGacoVisual()
{
	bool condition = (GameManager::GetInstance().GetGameState().GetEnumState(ETrasition::eCurrent) == EGameState::eGameplayPlayerOne);
	int start = (condition) ? 4 : 1;
	int end = (condition) ? 7 : 4;
	std::string path = (condition) ? "assets/player/Gaco_O.png" : "assets/player/Gaco_X.png";

	for (int i = 1; i < 7; i++)
	{
		if (level->GetEntity()->GetComponent<Transform>(i)->scale == glm::zero<glm::vec3>()) continue;

		if (i < 4) level->GetEntity()->GetComponent<Sprite>(i)->ChangeTexture("assets/player/X_Aktif.png");
		if (i > 3) level->GetEntity()->GetComponent<Sprite>(i)->ChangeTexture("assets/player/O_Aktif.png");
	}

	for (int i = start; i < end; i++)
	{
		if (level->GetEntity()->GetComponent<Transform>(i)->scale == glm::zero<glm::vec3>()) continue;

		level->GetEntity()->GetComponent<Sprite>(i)->ChangeTexture(path);
	}
}

void GameplayState::iEnter()
{
	ImGuiIO& io = ImGui::GetIO();
	io.ConfigFlags |= ImGuiConfigFlags_NoMouseCursorChange;

	if (GameManager::GetInstance().GetGameState().GetEnumState(ETrasition::eNext) != EGameState::eGameplayPlayerOne &&
		GameManager::GetInstance().GetGameState().GetEnumState(ETrasition::eNext) != EGameState::eGameplayPlayerTwo)
		player_controller->BindingCallback();

	if (GameManager::GetInstance().GetGameState().GetEnumState(ETrasition::ePrevious) != EGameState::eGameplayPlayerOne &&
		GameManager::GetInstance().GetGameState().GetEnumState(ETrasition::ePrevious) != EGameState::eGameplayPlayerTwo)
		level->LoadLevel("gameplay_level.json");

	glfwSetCursor(GameManager::GetInstance().GetWindow(),
		(GameManager::GetInstance().GetGameState().GetEnumState(ETrasition::eCurrent) == EGameState::eGameplayPlayerOne) ?
		cursor_player_1 : cursor_player_2);

	level->GetSpriteSystem()->ReorderRender();
	player_controller->ResetSelect();
	//ChangeGacoVisual();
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
	if (GameManager::GetInstance().GetGameState().GetEnumState(ETrasition::eNext) != EGameState::eGameplayPlayerOne &&
		GameManager::GetInstance().GetGameState().GetEnumState(ETrasition::eNext) != EGameState::eGameplayPlayerTwo)
		player_controller->UnBindingCallback();
}
