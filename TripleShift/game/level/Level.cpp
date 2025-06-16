#include <fstream>
#include <iostream>

#include "Entity.h"
#include <Transform.h>
#include <Sprite.h>

#include "Level.h"

Level::Level()
{
    entity = new Entity();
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
        CreateTextBlock();
        CreateButton();

        std::cout << "LOAD JSON" << std::endl;
    }
    catch (const std::exception& e) 
    {
        std::cerr << "JSON error: " << e.what() << std::endl;
    }
}

void Level::UpdateRenderObject()
{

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

void Level::CreateEntity()
{
    json object = data["Object"];

    for (auto& [name, obj] : object.items()) 
    {
        int id = obj["id"][0].get<int>();

        for (auto& [comp_name, comp_val] : obj["components"].items()) 
        {
            if (comp_name == "transform") 
                entity->AddComponent<Transform>(id, Transform{comp_val[0].get<float>(), comp_val[1].get<float>()});

            else if (comp_name == "sprite")
                entity->AddComponent<Sprite>(id, Sprite{comp_val});

            else
                std::cout << "Unknown component: " << comp_name << "\n";
        }

        std::cout << id << std::endl;
    }
}

bool Level::GetButtonIsClicked(std::string button)
{
    return mButtons[button].bIsClicked;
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
