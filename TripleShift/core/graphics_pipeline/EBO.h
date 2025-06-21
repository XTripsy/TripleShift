#ifndef EBO_H
#define EBO_H

#include<glad/glad.h>
#include<vector>

class EBO
{
public:
	//EBO(std::vector<GLuint>& indices);
	EBO() = default;

	void Activate(std::vector<GLuint>& indices);
	void Bind();
	void Unbind();
	void Delete();

private:
	GLuint ID;
};

#endif