#include "wl_editor.hpp"

#include <imgui.h>
#include <raylib.h>
#include "rlImGui.h" 

namespace wl {

Editor::Editor()
{
}

Editor::~Editor()
{
    // TODO Cleanup resources if necessary
}

void Editor::update()
{
    _update_view();
    _show_ui();
}

void Editor::_update_view()
{
    BeginMode3D(view.camera);
    DrawGrid(8, 8);
    _draw_grid_outline();
    EndMode3D();
    UpdateCamera(&view.camera, CAMERA_ORBITAL);
}

void Editor::_show_ui()
{
    rlImGuiBegin();

    ImGui::PushFont(NULL, ImGui::GetStyle().FontSizeBase * ui.scale);

    ImGui::Begin("Main", NULL, ImGuiWindowFlags_AlwaysAutoResize);
    
    ImGui::SliderFloat("UI Scale", &ui.scale, 1, 4);
    ImGui::Text("Viewer");
    ImGui::SliderInt(TextFormat("LOD %d", 1 << view.lod_shift), &view.lod_shift, 3, 8);
    ImGui::SliderInt("LOD steps", &view.lod_steps, 1, 8);
    ImGui::SliderInt("LOD distance", &view.lod_distance, 1, 8);
    
    ImGui::End();

    ImGui::PopFont();
    rlImGuiEnd();
}

void Editor::_draw_grid_outline()
{
    
}

vec3i ViewArea::get_camera_position()
{
    int lod = 1 << lod_shift;
    int mask = lod - 1;
    int hlod = lod >> 1;

    vec3i p = { (int)camera.target.x, 
                (int)camera.target.y, 
                (int)camera.target.z };
    
    // convert to grid and ajust if over half lod distance
    p.x = (p.x >> lod_shift) - (p.x & mask) < hlod ? 1 : 0;
    p.y = (p.y >> lod_shift) - (p.y & mask) < hlod ? 1 : 0;
    p.z = (p.z >> lod_shift) - (p.z & mask) < hlod ? 1 : 0;

    return p;
}

void ViewArea::update_grid()
{
    vec3i p = get_camera_position();

    // grid position different from last?
    if (p.x == pos_old.x && 
        p.y == pos_old.y && 
        p.z == pos_old.z) return;

    // now update the grid
    pos_center = pos_old = p;
}

} // namespace wl