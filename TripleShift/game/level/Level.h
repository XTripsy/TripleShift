#ifndef LEVEL_H
#define LEVEL_H

#include <string>
#include <imgui/imgui.h>
#include <nlohmann/json.hpp>
using json = nlohmann::json;

struct TextBlock
{
    std::string label;
    float size;

    void Draw()
    {
        ImGui::SetWindowFontScale(size);
        ImGui::Text(label.c_str());
        ImGui::SetWindowFontScale(1);
    }
};

struct Button 
{
    std::string label;
    ImVec2 size;
    bool bIsClicked;

    void Draw() 
    {
        bIsClicked = ImGui::Button(label.c_str(), size);
    }
};

class Level
{
public:
	Level() = default;
	~Level() = default;

public:
	void LoadLevel(std::string level);
    void UpdateRenderObject();
	void UpdateRenderUI();

    bool GetButtonIsClicked(std::string button);

private:
    void CreateTextBlock();
    void CreateButton();

private:
    json data;
    std::unordered_map<std::string, TextBlock> mTextBlocks;
    std::unordered_map<std::string, Button> mButtons;

};

#endif