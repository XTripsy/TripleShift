#ifndef TEXTBLOCK_H
#define TEXTBLOCK_H

#include <string>
#include <imgui/imgui.h>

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

#endif