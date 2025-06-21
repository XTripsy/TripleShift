#ifndef SPRITESYSTEM_H
#define SPRITESYSTEM_H

#include "Sprite.h"

class Entity;

class SpriteSystem
{
public:
	SpriteSystem() = default;
	~SpriteSystem() = default;

public:
	void SpriteBegin();
	void SpriteUpdate();

public:
	ShaderProgram* shader_program = new ShaderProgram();
	Entity* entity;
};

#endif
