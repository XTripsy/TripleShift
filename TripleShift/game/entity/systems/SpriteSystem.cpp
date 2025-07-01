#define GLM_ENABLE_EXPERIMENTAL

#include <iostream>
#include <algorithm>

#include "Entity.h"
#include <glm/glm.hpp>
#include <glm/gtx/dual_quaternion.hpp>

#include "SpriteSystem.h"

void SpriteSystem::SpriteBegin()
{
	auto& sprite_map = entity->GetComponentMap<Sprite>();
	for (auto& sprite : sprite_map)
	{
		void* raw = sprite.second;
		Sprite* ptr = static_cast<Sprite*>(raw);
		ptr->shader_program = shader_program;
		ptr->Init();
	}

	ReorderRender();
}

void SpriteSystem::SpriteUpdate()
{
	glm::mat4 view = glm::mat4(1.0f);
	glm::mat4 projection = glm::mat4(1.0f);

	view = glm::translate(view, glm::vec3(0, 0, -1.5f));
	projection = glm::perspective(glm::radians(45.0f), (float)(600 / 600), .01f, 1000.0f);

	shader_program->SetMatrix4Uniform("cameraMatrix", projection * view);

	RenderQueue();
}

void SpriteSystem::ReorderRender()
{
	sprites.clear();

	auto& sprite_map = entity->GetComponentMap<Sprite>();
	for (auto& sprite : sprite_map)
	{
		void* raw = sprite.second;
		Sprite* ptr = static_cast<Sprite*>(raw);
		sprites.push_back(ptr);
	}

	std::sort(sprites.begin(), sprites.end(), [](Sprite* a, Sprite* b)
		{
			return a->layer < b->layer;
		}
	);
}

void SpriteSystem::RenderQueue()
{
	for (auto& ptr : sprites)
	{
		ptr->transform->Update();
		ptr->Update();
	}
}
