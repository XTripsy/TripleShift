#include <fstream>
#include <iostream>
#include <string>

#include "Entity.h"
#include <Transform.h>
#include <Sprite.h>

#include "ShaderProgram.h"
#include "SpriteSystem.h"

#include "Level.h"

Level::Level()
{
    shader_program = new ShaderProgram();

    entity = new Entity();
    sprite_system = new SpriteSystem();

    sprite_system->entity = entity;
    sprite_system->shader_program = shader_program;
}

void Level::LoadLevel(std::string level)
{
    std::ifstream file("assets/data_levels/" + level);

    if (!file.is_open()) 
    {
        std::cerr << "Failed to open level file!\n";
        return;
    }

    try 
    {
        file >> data;

        CreateEntity();
        ParseEntity();
        CreateTextBlock();
        CreateButton();

        std::cout << "LOAD JSON" << std::endl;
    }
    catch (const std::exception& e) 
    {
        std::cerr << "JSON error: " << e.what() << std::endl;
    }

    sprite_system->SpriteBegin();
}

void Level::UpdateRenderObject()
{
    sprite_system->SpriteUpdate();
}

void Level::UpdateRenderUI()
{
    if (!mTextBlocks.empty())
    {
        for (auto& text : mTextBlocks)
        {
            text.second.Draw();
        }
    }

    if (!mButtons.empty())
    {
        for (auto& btn : mButtons)
        {
            btn.second.Draw();
        }
    }
}

Entity* Level::GetEntity()
{
    return entity;
}

SpriteSystem* Level::GetSpriteSystem()
{
    return sprite_system;
}

bool Level::GetButtonIsClicked(std::string button)
{
    return mButtons[button].bIsClicked;
}

void Level::CreateEntity()
{
    json object = data["Object"];

    for (auto& [name, obj] : object.items()) 
    {
        int id = obj["id"].get<int>();
        int layer = obj["layer"].get<int>();

        for (auto& [comp_name, comp_val] : obj["components"].items()) 
        {
            if (comp_name == "transform")
            {
                Transform temp;
                temp.position = glm::vec3
                                (
                                    comp_val["position"][0].get<float>(), 
                                    comp_val["position"][1].get<float>(), 
                                    comp_val["position"][2].get<float>()
                                );

                temp.rotation = comp_val["rotation"][0].get<float>();
                
                temp.scale = glm::vec3
                            (
                                comp_val["scale"][0].get<float>(),
                                comp_val["scale"][1].get<float>(),
                                comp_val["scale"][2].get<float>()
                            );

                entity->AddComponent<Transform>(id, temp);
            }

            else if (comp_name == "sprite")
            {
                Sprite temp;
                temp.layer = layer;
                temp.location_fragment = obj["shaders"]["fragment"].get<std::string>();
                temp.location_vertex = obj["shaders"]["vertex"].get<std::string>();
                temp.ChangeColor(glm::vec3
                                    (
                                        comp_val["color"][0].get<float>(),
                                        comp_val["color"][1].get<float>(),
                                        comp_val["color"][2].get<float>()
                                    )
                                );

                for (auto& val : comp_val["image"])
                {
                    temp.location_textures.push_back(val.get<std::string>());
                }

                entity->AddComponent<Sprite>(id, temp);
            }

            else
                std::cout << "Unknown component: " << comp_name << "\n";
        }
    }
}

void Level::ParseEntity()
{
    json object = data["Object"];

    for (auto& [name, obj] : object.items())
    {
        int id = obj["id"].get<int>();

        Sprite* sprite = entity->GetComponent<Sprite>(id);
        if (sprite)
            sprite->transform = entity->GetComponent<Transform>(id);

    }
}

void Level::CreateTextBlock()
{
    json text = data["UI"]["textblock"];

    for (auto& [key, value] : text.items())
    {
        mTextBlocks[value["label"]] = TextBlock(value["label"], value["size"]);
    }
}

void Level::CreateButton()
{
    json button = data["UI"]["button"];

    for (auto& [key, value] : button.items())
    {
        std::string label = value["label"];
        ImVec2 size(value["size"][0], value["size"][1]);

        mButtons[label] = Button{ label, size };
    }
}
