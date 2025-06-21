#ifndef TRANSFORM_H
#define TRANSFORM_H

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

struct Transform
{
public:
	glm::mat4 matrix_model = glm::mat4(1.0f);;
	glm::vec3 position;
	float rotation;
	glm::vec3 scale;

public:
	void Update()
	{
		matrix_model = glm::mat4(1.0f);

		matrix_model = glm::translate(matrix_model, position);
		matrix_model = glm::rotate(matrix_model, rotation, glm::vec3(1.0f, 0.0f, 0.0f));
		matrix_model = glm::scale(matrix_model, scale);
	}
};

#endif
