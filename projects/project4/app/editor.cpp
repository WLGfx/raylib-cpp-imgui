#include "editor.hpp"

#include <imgui.h>
#include <raylib.h>
#include "rlImGui.h"

#include <cmath>

namespace wl {

    // TODO could use this for debugging an other outputs
Editor::Editor()
{
    for (int c = 0; c < 8; c++)
    {

    }
}

Editor::~Editor()
{
    // TODO Cleanup resources if necessary
}

void Editor::update()
{
    BeginDrawing();
    ClearBackground(DARKBROWN);

    _update_3d_view();
    _show_ui();
    DrawText(TextFormat("FPS: %d", GetFPS()), 10, 10, 20, WHITE);

    EndDrawing();
}

void Editor::_update_3d_view()
{
    BeginMode3D(view.camera);

    DrawGrid(8, 8); // ground grid
    view.update();

    EndMode3D();
    UpdateCamera(&view.camera, CAMERA_ORBITAL);
}

void Editor::_show_ui()
{
    rlImGuiBegin();

    ImGui::PushFont(NULL, ImGui::GetStyle().FontSizeBase * ui.scale);

    _ui_main();
    _ui_map();

    ImGui::PopFont();
    rlImGuiEnd();
}

void Editor::_ui_main()
{
    ImGui::Begin("Main", NULL);

    ImGui::SliderFloat("UI Scale", &ui.scale, 1, 4);

    if (ImGui::SliderInt("FPS", &ui.fps, 0, 200)) {
        // Handle FPS change
        SetTargetFPS(ui.fps);
    }
    if (ImGui::Checkbox("Active", &ui.active)) {
        // Handle active change
    }

    { // camera settings
        ImGui::Text("Camera settings");

        int size_max = fmax(fmax(view.map.size.x, view.map.size.y), view.map.size.z);

        ImGui::SliderFloat3("Target",   &view.camera.target.x,   -size_max, size_max);
        ImGui::SliderFloat3("Position", &view.camera.position.x, -size_max, size_max);
        ImGui::SliderFloat3("Up",       &view.camera.up.x,       -1.0f,     1.0f);
    }

    ImGui::End();
}

void Editor::_ui_map()
{
    ImGui::Begin("Map", NULL);

    // prepare a floating point variable with the memory usage in megabytes
    float memory_usage_mb = static_cast<float>(
        1 << (view.map.size_shift.x + view.map.size_shift.y + view.map.size_shift.z - 20)
        ); // 2^(x+y+z) / 1024^2

    ImGui::Text("Size: %d x %d x %d, RAM: %d Mb, %.2f Gb",
        view.map.size.x,
        view.map.size.y,
        view.map.size.z,
        static_cast<int>(memory_usage_mb),
        memory_usage_mb / 1024.0f);

    if (ImGui::SliderInt3("Size", &view.map.size_shift.x, 8, 20))
    {
        view.map.size.x = 1 << view.map.size_shift.x;
        view.map.size.y = 1 << view.map.size_shift.y;
        view.map.size.z = 1 << view.map.size_shift.z;

        view.map.cleanup();
        view.map.init();
    }

    //ImGui::BeginGroup();
    if (ImGui::Button("Noise +"))
    {
        view.map.noise.push_back({ 0, 0, 0 });
        if (ui.current_noise_selected < 0) ui.current_noise_selected = 0;
    }
    if (view.map.noise.size() > 0)
    {
        ImGui::SameLine();
        if (ImGui::Button("Noise -"))
        {
            view.map.noise.pop_back();
            if (ui.current_noise_selected > view.map.noise.size()) ui.current_noise_selected--;
        }

        if (view.map.noise.size() > 0)
        {
            const char *text[] = { "Add", "Remove" };

            // add combo box with an entry for each each noise generator
            if (ImGui::BeginCombo("Noise", 
                TextFormat("Noise %d - %s", 
                    ui.current_noise_selected, 
                    view.map.noise[ui.current_noise_selected].flags ? text[0] : text[1])
                ) )
            {
                for (size_t i = 0; i < view.map.noise.size(); ++i)
                {
                    // each noise defined as either add or remove
                    bool is_selected = (ui.current_noise_selected == i);
                    ImGui::PushID(i);
                    
                    if (ImGui::Selectable(
                        ( view.map.noise[i].flags ? text[0] : text[1]), 
                        is_selected) ) 
                    {
                        ui.current_noise_selected = i;
                    }

                    if (is_selected)
                    {
                        ImGui::SetItemDefaultFocus();
                    }
                    ImGui::PopID();
                }
                ImGui::EndCombo();
            }
        }
    }
    //ImGui::EndGroup();

    ImGui::End();
}

} // namespace wl