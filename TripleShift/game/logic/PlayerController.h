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

struct gaco_positions
{
	glm::vec3 up;
	glm::vec3 normal;
	glm::vec3 down;
};

class PlayerController
{
public:
	PlayerController(Entity* temp) : entity(temp) {};

	~PlayerController() = default;

private:
	void AddGaco(int id, int layer);
	void SelectGaco(int min, int max);
	int GetGaco(int layer);

public:
	void initGaco();
	void SelectBoard();
	void ChangePosition(int x, int y);

private:
	Entity* entity;

	glm::vec2 index = glm::vec2(1, 1);
	glm::vec2 clamp_index = glm::vec2(0, 2);
	board id_matrix[3][3] =
	{
		{ { -1,  2 }, { -3,  6 }, { -6, 12 } },
		{ { -2,  4 }, { -5, 10 }, { -8, 16 } },
		{ { -4,  8 }, { -7, 14 }, { -9, 18 } }
	};

	int gaco_selected;
	int target_layer;
	std::unordered_map<int, int> gacos;
	gaco_positions gaco_matrix[3][3] =
	{
		{ {glm::vec3(0, 0, 0), glm::vec3(0, -0.1f, 0)        , glm::vec3(0, 0, 0)}, {glm::vec3(0, 0, 0), glm::vec3(0.15f, -0.0175f, 0.1f), glm::vec3(0, 0, 0)}, {glm::vec3(0, 0, 0), glm::vec3(0.3f, 0.065f, 0), glm::vec3(0, 0, 0)} },
		{ {glm::vec3(0, 0, 0), glm::vec3(-0.15f, -0.0175f, 0), glm::vec3(0, 0, 0)}, {glm::vec3(0, 0, 0), glm::vec3(0, 0.07f, 0)          , glm::vec3(0, 0, 0)}, {glm::vec3(0, 0, 0), glm::vec3(0.15f, 0.15f, 0), glm::vec3(0, 0, 0)} },
		{ {glm::vec3(0, 0, 0), glm::vec3(-0.3f, 0.065f, 0.1f), glm::vec3(0, 0, 0)}, {glm::vec3(0, 0, 0), glm::vec3(-0.15f, 0.15f, 0.1f)  , glm::vec3(0, 0, 0)}, {glm::vec3(0, 0, 0), glm::vec3(0, 0.235f, 0)   , glm::vec3(0, 0, 0)} }
	};
};

#endif
