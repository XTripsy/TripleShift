#include <algorithm>

#include "Sprite.h"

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

void PlayerController::AddGaco()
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

	index.x = std::clamp(index.x, 0.0f, 2.0f);
	index.y = std::clamp(index.y, 0.0f, 2.0f);

	for (int i = -1; i > -10; i--)
	{
		entity->GetComponent<Sprite>(i)->ChangeColor(glm::vec3(1, 1, 1));
	}

	int index_id = id_matrix[(int)index.x][(int)index.y].id;
	entity->GetComponent<Sprite>(index_id)->ChangeColor(glm::vec3(1.3f, 1.3f, 1.3f));

}

void PlayerController::SelectGaco()
{
	int index_layer = id_matrix[(int)index.x][(int)index.y].layer;
	target_layer = index_layer - 1;

	if (gaco_selected > 0 && target_layer > 0)
	{
		if (entity->GetComponent<Sprite>(GetGaco(target_layer))) return;

		entity->GetComponent<Transform>(gaco_selected)->position = gaco_matrix[(int)index.x][(int)index.y].normal;
		entity->GetComponent<Sprite>(gaco_selected)->layer = target_layer;
		gacos[gaco_selected] = target_layer;
		std::cout << entity->GetComponent<Sprite>(gaco_selected)->layer << "|" << target_layer << std::endl;

		gaco_selected = 0;
		target_layer = 0;

		return;
	}

	gaco_selected = GetGaco(index_layer - 1);
}
