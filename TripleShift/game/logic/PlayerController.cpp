#include <algorithm>

#include "Sprite.h"
#include "RayLine.h"

#include "GameManager.h"
#include "InputManager.h"

#include "PlayerController.h"

//int PlayerController::GetGaco(int layer)
//{
//	for (int i = 1; i < 7; i++)
//	{
//		if (entity.GetComponent<Sprite>(i)->layer == layer)
//			return i;
//	}
//
//	return 0;
//}
//
//void PlayerController::WinLoseCondition()
//{
//	int player = 0;
//
//	for (int i = 0; i < 3; i++)
//	{
//		for (int j = 0; j < 3; j++)
//		{
//			int id = GetGaco(id_matrix[i][j].layer-1);
//			if (id > 0)
//			{
//				if (id >= 1 && id <= 3)
//					gaco_condition_matrix[i][j] = 1;
//				else if (id >= 4 && id <= 6)
//					gaco_condition_matrix[i][j] = 2;
//				else
//					gaco_condition_matrix[i][j] = 0;
//			}
//		}
//	}
//
//	for (int i = 1; i < 3; i++)
//	{
//		for (int j = 0; j < 3; j++)
//		{
//			if (gaco_condition_matrix[j][0] == i && gaco_condition_matrix[j][1] == i && gaco_condition_matrix[j][2] == i)
//				player = i;
//
//			if (gaco_condition_matrix[0][j] == i && gaco_condition_matrix[1][j] == i && gaco_condition_matrix[2][j] == i)
//				player = i;
//		}
//
//		if (gaco_condition_matrix[0][0] == i && gaco_condition_matrix[1][1] == i && gaco_condition_matrix[2][2] == i)
//			player = i;
//	
//		if (gaco_condition_matrix[0][2] == i && gaco_condition_matrix[1][1] == i && gaco_condition_matrix[2][0] == i)
//			player = i;
//	}
//
//	switch (player)
//	{
//	case 1:
//		std::cout << "PLAYER 1 MENANG" << std::endl;
//		break;
//	case 2:
//		std::cout << "PLAYER 2 MENANG" << std::endl;
//		break;
//	default:
//		break;
//	}
//}
//
//void PlayerController::ChangePosition(int x, int y)
//{
//	glm::vec2 next = index + glm::vec2(x, y);
//
//	if (next.x < clamp_index_min.x || next.x > clamp_index_max.x ||
//		next.y < clamp_index_min.y || next.y > clamp_index_max.y)
//		return;
//
//	index = next;
//
//	for (int i = -1; i > -10; i--)
//	{
//		entity.GetComponent<Sprite>(i)->ChangeColor(glm::vec3(1, 1, 1));
//	}
//
//	int index_id = id_matrix[(int)index.x][(int)index.y].id;
//	entity.GetComponent<Sprite>(index_id)->ChangeColor(glm::vec3(1.3f, 1.3f, 1.3f));
//
//	if (bIsPlacement)
//	{
//		gaco_selected = 0;
//		target_layer = 0;
//		bIsPlacement = false;
//	}
//}
//
//void PlayerController::SelectBoard()
//{
//	int index_layer = id_matrix[(int)index.x][(int)index.y].layer;
//	target_layer = index_layer - 1;
//
//	if (gaco_selected > 0 && target_layer > 0)
//	{
//		if (entity.GetComponent<Sprite>(GetGaco(target_layer)) && !bIsPlacement)
//		{
//			gaco_selected = 0;
//			target_layer = 0;
//			clamp_index_min = glm::vec2(0, 0);
//			clamp_index_max = glm::vec2(2, 2);
//			return;
//		}
//
//		entity.GetComponent<Transform>(gaco_selected)->position = gaco_matrix[(int)index.x][(int)index.y].normal;
//		entity.GetComponent<Transform>(gaco_selected)->scale = glm::vec3(0.1f, 0.1f, 0);
//		entity.GetComponent<Sprite>(gaco_selected)->layer = target_layer;
//
//		WinLoseCondition();
//		gaco_selected = 0;
//		target_layer = 0;
//		clamp_index_min = glm::vec2(0, 0);
//		clamp_index_max = glm::vec2(2, 2);
//
//		EGameState next_state = (GameManager::GetInstance().GetGameState().GetEnumState(ETrasition::eCurrent) == EGameState::eGameplayPlayerOne) ? EGameState::eGameplayPlayerTwo : EGameState::eGameplayPlayerOne;
//		GameManager::GetInstance().GetGameState().ChangeState(next_state);
//
//		return;
//	}
//
//	switch (GameManager::GetInstance().GetGameState().GetEnumState(ETrasition::eCurrent))
//	{
//	case EGameState::eGameplayPlayerOne:
//		SelectGaco(1, 3);
//		break;
//	case EGameState::eGameplayPlayerTwo:
//		SelectGaco(4, 6);
//		break;
//	}
//}
//
//void PlayerController::SelectGaco(int min, int max)
//{
//	int index_layer = id_matrix[(int)index.x][(int)index.y].layer;
//	int id = GetGaco(index_layer - 1);
//
//	if (!(id >= min && id <= max))
//	{
//		for (int i = min; i <= max; i++)
//		{
//			if (entity.GetComponent<Transform>(i)->scale == glm::vec3(0, 0, 0))
//			{
//				entity.GetComponent<Transform>(102 + i)->scale = glm::zero<glm::vec3>();
//
//				if (i == 3)
//					entity.GetComponent<Transform>(101)->scale = glm::zero<glm::vec3>();
//
//				if (i == 6)
//					entity.GetComponent<Transform>(102)->scale = glm::zero<glm::vec3>();
//
//				bIsPlacement = true;
//				gaco_selected = i;
//				return;
//			}
//		}
//
//		return;
//	}
//
//	bIsPlacement = false;
//
//	clamp_index_min = glm::vec2(index.x - 1, index.y - 1);
//	clamp_index_max = glm::vec2(index.x + 1, index.y + 1);
//
//	clamp_index_min.x = std::clamp(clamp_index_min.x, 0.0f, 2.0f);
//	clamp_index_min.y = std::clamp(clamp_index_min.y, 0.0f, 2.0f);
//
//	clamp_index_max.x = std::clamp(clamp_index_max.x, 0.0f, 2.0f);
//	clamp_index_max.y = std::clamp(clamp_index_max.y, 0.0f, 2.0f);
//
//	gaco_selected = GetGaco(target_layer);
//}

PlayerController::PlayerController(Entity& temp_entity, EGameState& temp_state) : 
	entity(temp_entity), current_state(temp_state)
{
	ray_line = new RayLine(temp_entity);

	InsertPosibleGacoMove();

	GLFWwindow* window = GameManager::GetInstance().GetWindow();
	glfwSetWindowUserPointer(window, this);

	glfwSetCursorPosCallback(GameManager::GetInstance().GetWindow(), CursorPositionCallback);

	InputManager::GetInstance().BindKeyFunction(std::bind(&PlayerController::CloseGame, this), GLFW_KEY_ESCAPE, EInputEventType::ePress, EGameState::eGameplayPlayerOne);
	InputManager::GetInstance().BindKeyFunction(std::bind(&PlayerController::CloseGame, this), GLFW_KEY_ESCAPE, EInputEventType::ePress, EGameState::eGameplayPlayerTwo);
	InputManager::GetInstance().BindMouseFunction(std::bind(&PlayerController::SelectEntity, this), GLFW_MOUSE_BUTTON_1, EInputEventType::ePress, EGameState::eGameplayPlayerOne);
	InputManager::GetInstance().BindMouseFunction(std::bind(&PlayerController::SelectEntity, this), GLFW_MOUSE_BUTTON_1, EInputEventType::ePress, EGameState::eGameplayPlayerTwo);
}

void PlayerController::SetFunctionUpdateState(std::function<void()> temp)
{
	function_update_state = temp;
}

void PlayerController::CursorPositionCallback(GLFWwindow* window, double xpos, double ypos)
{
    PlayerController* player = static_cast<PlayerController*>(glfwGetWindowUserPointer(window));

    if (!player) return;

    player->MoveCursor();
}

void PlayerController::CloseGame()
{
	GameManager::GetInstance().SetIsExit(true);
	glfwSetWindowShouldClose(GameManager::GetInstance().GetWindow(), GLFW_TRUE);
}

void PlayerController::InsertPosibleGacoMove()
{
	std::set<int> temp_index_board;

	temp_index_board.insert(-2);
	temp_index_board.insert(-3);
	temp_index_board.insert(-5);
	posible_gaco_move.insert(std::pair(-1, temp_index_board));

	temp_index_board.clear();
	temp_index_board.insert(-1);
	temp_index_board.insert(-3);
	temp_index_board.insert(-4);
	temp_index_board.insert(-5);
	temp_index_board.insert(-7);
	posible_gaco_move.insert(std::pair(-2, temp_index_board));

	temp_index_board.clear();
	temp_index_board.insert(-1);
	temp_index_board.insert(-2);
	temp_index_board.insert(-5);
	temp_index_board.insert(-6);
	temp_index_board.insert(-7);
	posible_gaco_move.insert(std::pair(-3, temp_index_board));

	temp_index_board.clear();
	temp_index_board.insert(-2);
	temp_index_board.insert(-5);
	temp_index_board.insert(-7);
	posible_gaco_move.insert(std::pair(-4, temp_index_board));

	temp_index_board.clear();
	temp_index_board.insert(-1);
	temp_index_board.insert(-2);
	temp_index_board.insert(-3);
	temp_index_board.insert(-4);
	temp_index_board.insert(-6);
	temp_index_board.insert(-7);
	temp_index_board.insert(-8);
	temp_index_board.insert(-9);
	posible_gaco_move.insert(std::pair(-5, temp_index_board));

	temp_index_board.clear();
	temp_index_board.insert(-3);
	temp_index_board.insert(-5);
	temp_index_board.insert(-8);
	posible_gaco_move.insert(std::pair(-6, temp_index_board));

	temp_index_board.clear();
	temp_index_board.insert(-4);
	temp_index_board.insert(-2);
	temp_index_board.insert(-5);
	temp_index_board.insert(-8);
	temp_index_board.insert(-9);
	posible_gaco_move.insert(std::pair(-7, temp_index_board));

	temp_index_board.clear();
	temp_index_board.insert(-3);
	temp_index_board.insert(-5);
	temp_index_board.insert(-6);
	temp_index_board.insert(-7);
	temp_index_board.insert(-9);
	posible_gaco_move.insert(std::pair(-8, temp_index_board));

	temp_index_board.clear();
	temp_index_board.insert(-5);
	temp_index_board.insert(-7);
	temp_index_board.insert(-8);
	posible_gaco_move.insert(std::pair(-9, temp_index_board));
}

void PlayerController::MoveCursor()
{
	for (int i = -1; i > -10; i--)
	{
		if (id_entity_selected == i) continue;

		entity.GetComponent<Sprite>(i)->ChangeColor(glm::vec3(1, 1, 1));
	}

	for (int i = 1; i < 7; i++)
	{
		if (id_entity_selected == i) continue;

		entity.GetComponent<Sprite>(i)->ChangeColor(glm::vec3(1, 1, 1));
	}

	int temp = ray_line->ShootRayLine();

	if (temp == 0) return;

	if (id_entity_selected == temp && id_entity_selected != 0)
	{
		entity.GetComponent<Sprite>(id_entity_selected)->ChangeColor(glm::vec3(.85f, .85f, .85f));
		return;
	}

	if (id_entity_selected != temp && id_entity_selected != 0)
		entity.GetComponent<Sprite>(id_entity_selected)->ChangeColor(glm::vec3(.75f, .75f, .75f));

	entity.GetComponent<Sprite>(temp)->ChangeColor(glm::vec3(1.3f, 1.3f, 1.3f));
}

void PlayerController::SelectEntity()
{
	int temp = ray_line->ShootRayLine();

	if (id_entity_selected == 0)
	{
		id_entity_selected = temp;

		entity.GetComponent<Sprite>(id_entity_selected)->ChangeColor(glm::vec3(.75f, .75f, .75f));

		if (id_entity_selected < 0) return;

		CalculateMoveGaco();
		
		return;
	}

	if (id_entity_selected == temp && PlaceGaco(id_entity_selected)) return;

	CalculateMoveGaco();

	if (id_entity_selected != temp && !PlaceGaco(id_entity_selected)) MoveGaco(temp);
	else if (id_entity_selected == temp && !PlaceGaco(id_entity_selected)) CancelSelect();
}

void PlayerController::CheckCollisionBoard()
{
	std::set<int> boards;

	for (const auto& pair : gaco_trackers)
	{
		boards.insert(pair.second);
	}

	for (int i = -1; i > -10; i--)
	{
		if (boards.contains(i))
		{
			entity.GetComponent<BoundingBox>(i)->b_is_trigger = true;
			continue;
		}

		entity.GetComponent<BoundingBox>(i)->b_is_trigger = false;
	}
}

void PlayerController::UpdateCollisionGaco()
{
	for (int i = 1; i < 7; i++)
	{
		if (entity.GetComponent<Transform>(i)->scale == glm::zero<glm::vec3>()) continue;

		entity.GetComponent<BoundingBox>(i)->b_is_trigger = false;
	}

	int start = (current_state == EGameState::eGameplayPlayerOne) ? 4 : 1;
	int end = (current_state == EGameState::eGameplayPlayerOne) ? 7 : 4;

	for (int i = start; i < end; i++)
	{
		if (entity.GetComponent<Transform>(i)->scale == glm::zero<glm::vec3>()) continue;

		entity.GetComponent<BoundingBox>(i)->b_is_trigger = true;
	}
}

bool PlayerController::PlaceGaco(int id)
{
	if (id >= 0) return false;

	int start = (current_state == EGameState::eGameplayPlayerOne)? 1 : 4;
	int end = (current_state == EGameState::eGameplayPlayerOne)? 4 : 7;

	for (int i = start; i < end; i++)
	{
		if (entity.GetComponent<Transform>(i)->scale != glm::zero<glm::vec3>()) continue;

		entity.GetComponent<Transform>(i)->scale = glm::vec3(.1f, .1f, .1f);
		entity.GetComponent<Transform>(i)->position = entity.GetComponent<Transform>(id)->position;
		entity.GetComponent<Transform>(i)->position.y += .07f;
		entity.GetComponent<Transform>(i)->position.z = -1.45f;

		entity.GetComponent<BoundingBox>(id)->b_is_trigger = true;

		entity.GetComponent<Sprite>(id)->ChangeColor(glm::vec3(1, 1, 1));

		gaco_trackers.insert(std::pair(i, id));

		id_entity_selected = 0;

		function_update_state();
		UpdateCollisionGaco();

		return true;
	}

	return false;
}

bool PlayerController::MoveGaco(int id)
{
	if (id >= 0)
	{
		entity.GetComponent<Sprite>(id_entity_selected)->ChangeColor(glm::vec3(1, 1, 1));
		id_entity_selected = 0;
		return false;
	}

	entity.GetComponent<Transform>(id_entity_selected)->position = entity.GetComponent<Transform>(id)->position;
	entity.GetComponent<Transform>(id_entity_selected)->position.y += .07f;
	entity.GetComponent<Transform>(id_entity_selected)->position.z = -1.45f;

	gaco_trackers[id_entity_selected] = id;

	entity.GetComponent<BoundingBox>(id)->b_is_trigger = true;

	entity.GetComponent<Sprite>(id_entity_selected)->ChangeColor(glm::vec3(1, 1, 1));

	id_entity_selected = 0;

	function_update_state();
	CheckCollisionBoard();
	UpdateCollisionGaco();

	return true;
}

void PlayerController::CalculateMoveGaco()
{
	int id_board = gaco_trackers[id_entity_selected];

	for (int i = -1; i > -10; i--)
	{
		if (!posible_gaco_move[id_board].contains(i) && !entity.GetComponent<BoundingBox>(i)->b_is_trigger) entity.GetComponent<BoundingBox>(i)->b_is_trigger = true;
	}
}

void PlayerController::CancelSelect()
{
	entity.GetComponent<Sprite>(id_entity_selected)->ChangeColor(glm::vec3(1, 1, 1));

	id_entity_selected = 0;
}
