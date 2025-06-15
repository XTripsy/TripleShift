#include <fstream>
#include <iostream>

#include "Level.h"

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

        CreateTextBlock();
        CreateButton();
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
