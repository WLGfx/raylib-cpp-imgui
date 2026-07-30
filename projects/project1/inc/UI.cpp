#include "rlImGui.h"
#include <imgui.h>
#include "NM.hpp"

#include <iostream>

void _UI_MAIN::draw()
{
    rlImGuiBegin();
    ImGui::PushFont(NULL, ImGui::GetStyle().FontSizeBase * 2.0f);

    draw_nmarea();
    draw_shape();

    ImGui::PopFont();
    ImGui::ShowDemoWindow();
    rlImGuiEnd();
}

void _UI_MAIN::draw_nmarea()
{
    ImGui::Begin("NMArea Cache details");

    if (ImGui::Button("Get extents"))
        area.GetExtents();

    ImGui::SameLine();
    if (ImGui::Button("Run threads")) {
        std::cout << "Threads started..." << std::endl;
        area.BuildCache();
    }

    char buffer[256]; const char *buff = (const char*)&buffer;
    snprintf(buffer, 256, "Min extents: %d, %d, %d", area.min_extents.X, area.min_extents.Y, area.min_extents.Z);
    ImGui::Text(buff, "%s");
    
    snprintf(buffer, 256, "Max extents: %d, %d, %d", area.max_extents.X, area.max_extents.Y, area.max_extents.Z);
    ImGui::Text(buff, "%s");

    snprintf(buffer, 256, "Root count: %d", (int)area.roots.size());
    ImGui::Text(buff, "%s");
    
    ImGui::Combo("min lod", &area.lod_indices[0], lod_list, 10);
    ImGui::Combo("max lod", &area.lod_indices[1], lod_list, 10);

    ImGui::SliderInt("Thread count", &area.thread_count, 1, 16, "%d");
    
    ImGui::End();
}

void _UI_MAIN::draw_shape()
{
    ImGui::Begin("Shape details");
    
    ImGui::SliderInt("Shape index", &area.shape_index, 0, area.shapes.size() - 1);
    
    NM::Shape &shape = area.shapes[area.shape_index];

    ImGui::DragInt3("Position", &shape.pos.X, 100, -10000, 10000);
    ImGui::DragInt3("Size", &shape.size.X, 32, 1024, 999999);
    ImGui::DragFloat("Min range", &shape.min_range, 0.01f, 0.0f, 1.0f);
    ImGui::DragFloat("Max range", &shape.max_range, 0.01f, 0.0f, 1.0f);
    ImGui::Checkbox("Block add", &shape.block_add);

    if (ImGui::Button("Add shape")) {
        area.shapes.push_back(shape);
    }
    ImGui::SameLine();

    if (ImGui::Button("Remove shape")) {
        area.shapes.erase(area.shapes.begin() + area.shape_index);
        if (area.shape_index >= area.shapes.size()) {
            area.shape_index = area.shapes.size() - 1;
        }
    }

    ImGui::End();
}
