#include <algorithm>

#include "Sprite.h"
#include "Transform.h"

#include "PlayerController.h"

void PlayerController::ChangePosition(int x, int y)
{
	index += glm::vec2(x, y);

	index.x = std::clamp(index.x, 0.0f, 2.0f);
	index.y = std::clamp(index.y, 0.0f, 2.0f);

	entity->GetComponent<Sprite>(20)->layer = position_matrix[(int)index.x][(int)index.y].layer;
	entity->GetComponent<Transform>(20)->position = position_matrix[(int)index.x][(int)index.y].position;
}
