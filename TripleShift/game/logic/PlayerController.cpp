#include <algorithm>

#include "Sprite.h"
#include "GameManager.h"

#include "PlayerController.h"

void PlayerController::AddGaco(int id, int layer)
{
	gacos.insert({ id, layer });
}

int PlayerController::GetGaco(int layer)
{
	for (auto ids : gacos)
	{
		if (ids.second == layer)
			return ids.first;
	}

	return 0;
}

void PlayerController::initGaco()
{
	for (int i = 1; i < 7; i++)
	{
		auto* temp_entity = entity->GetComponent<Sprite>(i);
		AddGaco(i, temp_entity->layer);
	}
}

void PlayerController::ChangePosition(int x, int y)
{
	index += glm::vec2(x, y);

	index.x = std::clamp(index.x, clamp_index.x, clamp_index.y);
	index.y = std::clamp(index.y, clamp_index.x, clamp_index.y);

	for (int i = -1; i > -10; i--)
	{
		entity->GetComponent<Sprite>(i)->ChangeColor(glm::vec3(1, 1, 1));
	}

	int index_id = id_matrix[(int)index.x][(int)index.y].id;
	entity->GetComponent<Sprite>(index_id)->ChangeColor(glm::vec3(1.3f, 1.3f, 1.3f));
}

void PlayerController::SelectBoard()
{
	int index_layer = id_matrix[(int)index.x][(int)index.y].layer;
	target_layer = index_layer - 1;

	if (gaco_selected > 0 && target_layer > 0)
	{
		clamp_index = glm::vec2(0, 2);

		if (entity->GetComponent<Sprite>(GetGaco(target_layer))) return;

		/*if (target_layer == 13)
			target_layer = 0;*/

		entity->GetComponent<Transform>(gaco_selected)->position = gaco_matrix[(int)index.x][(int)index.y].normal;
		entity->GetComponent<Sprite>(gaco_selected)->layer = target_layer;
		gacos[gaco_selected] = target_layer;

		std::cout << entity->GetComponent<Sprite>(gaco_selected)->layer << std::endl;

		gaco_selected = 0;
		target_layer = 0;

		EGameState next_state = (GameManager::GetInstance().GetGameState().GetEnumState(ETrasition::eCurrent) == EGameState::eGameplayPlayerOne) ? EGameState::eGameplayPlayerTwo : EGameState::eGameplayPlayerOne;
		GameManager::GetInstance().GetGameState().ChangeState(next_state);

		return;
	}

	switch (GameManager::GetInstance().GetGameState().GetEnumState(ETrasition::eCurrent))
	{
	case EGameState::eGameplayPlayerOne:
		SelectGaco(1, 3);
		break;
	case EGameState::eGameplayPlayerTwo:
		SelectGaco(4, 6);
		break;
	}
}

void PlayerController::SelectGaco(int min, int max)
{
	int index_layer = id_matrix[(int)index.x][(int)index.y].layer;
	int id = GetGaco(index_layer - 1);

	if (!(id >= min && id <= max)) return;

	clamp_index.x = index.x - 1;
	clamp_index.y = index.y + 1;
	
	clamp_index.x = std::clamp(clamp_index.x, 0.0f, 2.0f);
	clamp_index.y = std::clamp(clamp_index.y, 0.0f, 2.0f);

	gaco_selected = GetGaco(target_layer);
}
