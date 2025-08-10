#include <fstream>
#include <iostream>
#include <string>

#include "Entity.h"
#include "Transform.h"
#include "Sprite.h"
#include "BoundingBox.h"

#include "ShaderProgram.h"
#include "SpriteSystem.h"

#include "GameManager.h"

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
        CreateUI();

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
    //ImGui::SetNextWindowPos(ImVec2(GameManager::GetInstance().GetSizeWindow().x/2, GameManager::GetInstance().GetSizeWindow().y/2));
    ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::SetNextWindowSize(ImGui::GetIO().DisplaySize);
    ImGui::SetNextWindowBgAlpha(0.0f);
    ImGui::Begin("##InvisibleWindow", nullptr,
        ImGuiWindowFlags_NoTitleBar |
        ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_AlwaysAutoResize |
        ImGuiWindowFlags_NoScrollbar |
        ImGuiWindowFlags_NoScrollWithMouse |
        ImGuiWindowFlags_NoBackground
    );

    auto& ui_textblock = entity->GetComponentMap<TextBlock>();

    for (auto& var : ui_textblock)
    {
        void* raw = var.second;
        TextBlock* ptr = static_cast<TextBlock*>(raw);
        ptr->Draw();
    }

    auto& ui_button = entity->GetComponentMap<Button>();

    for (auto& var : ui_button)
    {
        void* raw = var.second;
        Button* ptr = static_cast<Button*>(raw);
        ptr->Draw();
    }

    ImGui::End();
}

Entity* Level::GetEntity()
{
    return entity;
}

SpriteSystem* Level::GetSpriteSystem()
{
    return sprite_system;
}

//bool Level::GetButtonIsClicked(std::string button)
//{
//    //return mButtons[button].bIsClicked;
//    return false;
//}

void Level::CreateEntity()
{
    json object = data["Object"];

    for (auto& [name, obj] : object.items())
    {
        int id = obj["id"].get<int>();
        int layer = obj["layer"].get<int>();
        auto& components = obj["components"];

        if (components.contains("transform"))
        {
            auto& val = components["transform"];
            Transform temp;
            temp.position = glm::vec3(val["position"][0].get<float>(), val["position"][1].get<float>(), val["position"][2].get<float>());
            temp.rotation = val["rotation"][0].get<float>();
            temp.scale = glm::vec3(val["scale"][0].get<float>(), val["scale"][1].get<float>(), val["scale"][2].get<float>());

            entity->AddComponent<Transform>(id, temp);
        }

        if (components.contains("sprite"))
        {
            auto& val = components["sprite"];
            Sprite temp;
            temp.layer = layer;

            temp.location_vertex = obj["shaders"]["vertex"].get<std::string>();
            temp.location_fragment = obj["shaders"]["fragment"].get<std::string>();

            temp.ChangeColor(glm::vec3(val["color"][0].get<float>(), val["color"][1].get<float>(), val["color"][2].get<float>()));

            for (auto& image_path : val["image"]) 
            {
                temp.location_textures.push_back(image_path.get<std::string>());
            }

            temp.transform = entity->GetComponent<Transform>(id);

            entity->AddComponent<Sprite>(id, temp);
        }

        if (components.contains("bounding_box"))
        {
            auto& val = components["bounding_box"];
            BoundingBox temp;
            temp.b_is_trigger = val["is_trigger"];

            entity->AddComponent<BoundingBox>(id, temp);
        }
    }
}

void Level::CreateUI()
{
    json ui = data["UI"];

    for (auto& [name, obj] : ui.items())
    {
        int id = obj["id"].get<int>();
        auto& components = obj["components"];

        glm::vec2 position = glm::vec2(0, 0);
        glm::vec2 scale = glm::vec2(0, 0);

        if (components.contains("transform"))
        {
            auto& val = components["transform"];
            position = glm::vec2(val["position"][0].get<float>(), val["position"][1].get<float>());
            scale = glm::vec2(val["scale"][0].get<float>(), val["scale"][1].get<float>());
        }

        if (components.contains("textblock"))
        {
            auto& val = components["textblock"];
            TextBlock temp;
            temp.label = val["label"].get<std::string>();
            temp.position = position;
            temp.size = scale.x;
            entity->AddComponent<TextBlock>(id, temp);
        }

        if (components.contains("button"))
        {
            auto& val = components["button"];
            Button temp;
            temp.label = val["label"].get<std::string>();
            temp.position = position;
            temp.size = scale;
            entity->AddComponent<Button>(id, temp);
        }
    }
}