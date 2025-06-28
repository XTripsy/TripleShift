#ifndef LEVEL_H
#define LEVEL_H

#include <nlohmann/json.hpp>
#include "TextBlock.h"
#include "Button.h"

using json = nlohmann::json;

class ShaderProgram;
class Entity;
class SpriteSystem;

class Level
{
public:
    Level();
	~Level() = default;

public:
	void LoadLevel(std::string level);
    void UpdateRenderObject();
	void UpdateRenderUI();

    Entity* GetEntity();
    SpriteSystem* GetSpriteSystem();
    bool GetButtonIsClicked(std::string button);

private:
    void CreateEntity();
    void ParseEntity();
    void CreateTextBlock();
    void CreateButton();

private:
    json data;

    ShaderProgram* shader_program;

    Entity* entity;
    SpriteSystem* sprite_system;

    std::unordered_map<std::string, TextBlock> mTextBlocks;
    std::unordered_map<std::string, Button> mButtons;

};

#endif