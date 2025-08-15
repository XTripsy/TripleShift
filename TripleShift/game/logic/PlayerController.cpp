#include <algorithm>

#include "Sprite.h"
#include "RayLine.h"

#include "GameManager.h"
#include "InputManager.h"

#include "PlayerController.h"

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

void PlayerController::InsertGacoTrackers()
{
	for (int i = 1; i < 7; i++)
	{
		gaco_trackers.insert(std::pair(i, 0));
	}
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
	CheckWinCondition();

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

		//gaco_trackers.insert(std::pair(i, id));
		gaco_trackers[i] = id;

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

void PlayerController::CheckWinCondition()
{
	std::map<int, int> board_state;

	for (const auto& pair : gaco_trackers)
	{
		int gaco_id = pair.first;
		int board_id = pair.second;

		int player_id = 0;

		if (gaco_id >= 1 && gaco_id <= 3) player_id = 1;
		else if (gaco_id >= 4 && gaco_id <= 6) player_id = 2;

		board_state[board_id] = player_id;
	}

	for (const auto& combination : winning_combinations)
	{
		int pos1 = combination[0];
		int pos2 = combination[1];
		int pos3 = combination[2];

		int temp = board_state[pos1];

		if (temp == 0) continue;

		if (board_state[pos2] != temp || board_state[pos3] != temp) continue;

		std::string temp_s = (temp == 1) ? "player 1 menang" : "player 2 menang";
		std::cout << temp_s << std::endl;
	}
}
