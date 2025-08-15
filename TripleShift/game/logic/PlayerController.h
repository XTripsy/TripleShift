#ifndef PLAYERCONTROLLER_H
#define PLAYERCONTROLLER_H

#include <set>
#include <functional>

#include "Entity.h"

enum class EGameState : int;
class RayLine;
struct GLFWwindow;

class PlayerController
{
public:
	PlayerController(Entity& temp_entity, EGameState& temp_state);

	~PlayerController() = default;

public:
	void SetFunctionUpdateState(std::function<void()> temp);

private:
	static void CursorPositionCallback(GLFWwindow* window, double xpos, double ypos);
	void CloseGame();
	void InsertPosibleGacoMove();
	void InsertGacoTrackers();
	void MoveCursor();
	void SelectEntity();
	void CheckCollisionBoard();
	void UpdateCollisionGaco();
	bool PlaceGaco(int id);
	bool MoveGaco(int id);
	void CalculateMoveGaco();
	void CancelSelect();
	void CheckWinCondition();

private:
	std::function<void()> function_update_state;
	EGameState& current_state;

	Entity& entity;
	RayLine* ray_line;

	int id_entity_selected;
	std::map<int, int> gaco_trackers;
	std::map<int, std::set<int>> posible_gaco_move;

	const std::vector<std::vector<int>> winning_combinations = 
	{
		{-1, -2, -4}, {-3, -5, -7}, {-6, -8, -9},
		{-1, -3, -6}, {-2, -5, -8}, {-4, -7, -9},
		{-1, -5, -9}, {-4, -5, -6}
	};
};

#endif
