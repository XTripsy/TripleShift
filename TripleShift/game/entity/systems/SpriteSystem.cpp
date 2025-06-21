#include "Entity.h"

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
}

void SpriteSystem::SpriteUpdate()
{
	auto& transform_map = entity->GetComponentMap<Transform>();
	for (auto& transform : transform_map)
	{
		void* raw = transform.second;
		Transform* ptr = static_cast<Transform*>(raw);
		ptr->Update();
	}

	auto& sprite_map = entity->GetComponentMap<Sprite>();
	for (auto& sprite : sprite_map)
	{
		void* raw = sprite.second;
		Sprite* ptr = static_cast<Sprite*>(raw);
		ptr->Update();
	}
}
