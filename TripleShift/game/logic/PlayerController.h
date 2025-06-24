#ifndef PLAYERCONTROLLER_H
#define PLAYERCONTROLLER_H

#include "Entity.h"
#include <glm/glm.hpp>

struct EntitySelect
{
	int layer;
	glm::vec3 position;
};

class PlayerController
{
public:
	PlayerController(Entity* temp) : entity(temp) {};
	~PlayerController() = default;

public:
	void ChangePosition(int x, int y);

private:
	Entity* entity;
	glm::vec2 index = glm::vec2(1, 1);

	EntitySelect position_matrix[3][3] =
	{
		{{0, glm::vec3(0, -0.17, 0)}         , {0, glm::vec3(0.15f, -0.085f, 0)}  ,  {0, glm::vec3(0.3f, 0, 0)}},
		{{0, glm::vec3(-0.15f, -0.085f, 0)}  , {0, glm::vec3(0, 0, 0)}            , {0, glm::vec3(0.15f, 0.085f, 0)}},
		{{0, glm::vec3(-0.3f, 0, 0)}         , {0, glm::vec3(-0.15f, 0.085f, 0)}  , {0, glm::vec3(0, 0.17f, 0)}}
	};

	/*EntitySelect position_matrix[3][3] =
	{
		{{3, glm::vec3(0, -0.17, 0)}         , {7, glm::vec3(0.15f, -0.085f, 0)}  ,  {13, glm::vec3(0.3f, 0, 0)}},
		{{5, glm::vec3(-0.15f, -0.085f, 0)}  , {11, glm::vec3(0, 0, 0)}            , {17, glm::vec3(0.15f, 0.085f, 0)}},
		{{9, glm::vec3(-0.3f, 0, 0)}         , {15, glm::vec3(-0.15f, 0.085f, 0)}  , {19, glm::vec3(0, 0.17f, 0)}}
	};*/
};

#endif
