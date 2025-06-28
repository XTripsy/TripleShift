#ifndef PLAYERCONTROLLER_H
#define PLAYERCONTROLLER_H

#include "Entity.h"
#include <unordered_map>
#include <glm/glm.hpp>

struct board
{
	int id;
	int layer;
};

class PlayerController
{
public:
	PlayerController(Entity* temp) : entity(temp) {};

	~PlayerController() = default;

private:
	void AddGaco(int id, int layer);
	int GetGaco(int layer);

public:
	void AddGaco();
	void ChangePosition(int x, int y);
	void SelectGaco();

private:
	Entity* entity;

	glm::vec2 index = glm::vec2(1, 1);
	board id_matrix[3][3] =
	{
		{ { -1,  2 }, { -3,  6 }, { -6, 12 } },
		{ { -2,  4 }, { -5, 10 }, { -8, 16 } },
		{ { -4,  8 }, { -7, 14 }, { -9, 18 } }
	};

	int gaco_selected;
	int target_layer;
	std::unordered_map<int, int> gacos;
};

#endif
