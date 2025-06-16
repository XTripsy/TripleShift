#ifndef BUTTON_H
#define BUTTON_H

#include <string>
#include <imgui/imgui.h>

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

#endif
