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
	auto& sprite_map = entity->GetComponentMap<Sprite>();
	for (auto& sprite : sprite_map)
	{
		void* raw = sprite.second;
		Sprite* ptr = static_cast<Sprite*>(raw);
		ptr->transform->Update();
		ptr->Update();
	}
}
