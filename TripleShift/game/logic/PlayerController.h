#ifndef PLAYERCONTROLLER_H
#define PLAYERCONTROLLER_H

#include <set>
#include <functional>

#include "Entity.h"
//#include "RayLine.h"

enum class EGameState : int;
class RayLine;
struct GLFWwindow;

//#include <glm/glm.hpp>
//#include <unordered_map>

//struct board
//{
//	int id;
//	int layer;
//};
//
//struct positions
//{
//	glm::vec3 up;
//	glm::vec3 normal;
//	glm::vec3 down;
//};

class PlayerController
{
public:
	/*PlayerController(Entity& temp) : entity(temp) 
	{ 
		ray_line = new RayLine(temp); 
		glfwSetCursorPosCallback(GameManager::GetInstance().GetWindow(), CursorPositionCallback);
	};*/
	PlayerController(Entity& temp_entity, EGameState& temp_state);

	~PlayerController() = default;

//private:
//	void SelectGaco(int min, int max);
//	int GetGaco(int layer);
//	void WinLoseCondition();
//
//public:
//	void SelectBoard();
//	void ChangePosition(int x, int y);
public:
	void SetFunctionUpdateState(std::function<void()> temp);

private:
	static void CursorPositionCallback(GLFWwindow* window, double xpos, double ypos);
	void CloseGame();
	void InsertPosibleGacoMove();
	void MoveCursor();
	void SelectEntity();
	void CheckCollisionBoard();
	void UpdateCollisionGaco();
	bool PlaceGaco(int id);
	bool MoveGaco(int id);
	void CalculateMoveGaco();
	void CancelSelect();

private:
	std::function<void()> function_update_state;
	EGameState& current_state;

	Entity& entity;
	RayLine* ray_line;

	int id_entity_selected;
	std::map<int, int> gaco_trackers;
	std::map<int, std::set<int>> posible_gaco_move;

	/*glm::vec2 index = glm::vec2(1, 1);
	glm::vec2 clamp_index_min = glm::vec2(0, 0);
	glm::vec2 clamp_index_max = glm::vec2(2, 2);
	board id_matrix[3][3] =
	{
		{ { -1,  2 }, { -3,  6 }, { -6, 12 } },
		{ { -2,  4 }, { -5, 10 }, { -8, 16 } },
		{ { -4,  8 }, { -7, 14 }, { -9, 18 } }
	};
	positions board_matrix[3][3] =
	{
		{ {glm::vec3(0, 0, 0), glm::vec3(0, -0.1f, 0)        , glm::vec3(0, 0, 0)}, {glm::vec3(0, 0, 0), glm::vec3(0.15f, -0.0175f, 0)   , glm::vec3(0, 0, 0)}, {glm::vec3(0, 0, 0), glm::vec3(0.3f, 0.065f, 0), glm::vec3(0, 0, 0)} },
		{ {glm::vec3(0, 0, 0), glm::vec3(-0.15f, -0.0175f, 0), glm::vec3(0, 0, 0)}, {glm::vec3(0, 0, 0), glm::vec3(0, 0.07f, 0)          , glm::vec3(0, 0, 0)}, {glm::vec3(0, 0, 0), glm::vec3(0.15f, 0.15f, 0), glm::vec3(0, 0, 0)} },
		{ {glm::vec3(0, 0, 0), glm::vec3(-0.3f, 0.065f, 0)   , glm::vec3(0, 0, 0)}, {glm::vec3(0, 0, 0), glm::vec3(-0.15f, 0.15f, 0)     , glm::vec3(0, 0, 0)}, {glm::vec3(0, 0, 0), glm::vec3(0, 0.235f, 0)   , glm::vec3(0, 0, 0)} }
	};

	int gaco_selected, target_layer;
	bool bIsPlacement;
	int gaco_condition_matrix[3][3] = 
	{
		{0, 0, 0},
		{0, 0, 0},
		{0, 0, 0}
	};
	positions gaco_matrix[3][3] =
	{
		{ {glm::vec3(0, 0, 0), glm::vec3(0, -0.1f, -1.5)        , glm::vec3(0, 0, 0)}, {glm::vec3(0, 0, 0), glm::vec3(0.15f, -0.0175f, -1.5)   , glm::vec3(0, 0, 0)}, {glm::vec3(0, 0, 0), glm::vec3(0.3f, 0.065f, -1.5), glm::vec3(0, 0, 0)} },
		{ {glm::vec3(0, 0, 0), glm::vec3(-0.15f, -0.0175f, -1.5), glm::vec3(0, 0, 0)}, {glm::vec3(0, 0, 0), glm::vec3(0, 0.07f, -1.5)          , glm::vec3(0, 0, 0)}, {glm::vec3(0, 0, 0), glm::vec3(0.15f, 0.15f, -1.5), glm::vec3(0, 0, 0)} },
		{ {glm::vec3(0, 0, 0), glm::vec3(-0.3f, 0.065f, -1.5)   , glm::vec3(0, 0, 0)}, {glm::vec3(0, 0, 0), glm::vec3(-0.15f, 0.15f, -1.5)     , glm::vec3(0, 0, 0)}, {glm::vec3(0, 0, 0), glm::vec3(0, 0.235f, -1.5)   , glm::vec3(0, 0, 0)} }
	};*/
};

#endif
