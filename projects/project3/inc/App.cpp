#include "App.h"
#include <cstdio>
#include <imgui.h>
#include <raylib.h>
#include "rlImGui.h"

namespace wl 
{

App::App(int width, int height, const char *title) 
{
    // Initialise App (Raylib, ImGui, etc)

    InitWindow(width, height, title);
    SetWindowState(FLAG_WINDOW_RESIZABLE | FLAG_WINDOW_MAXIMIZED);
    SetTargetFPS(ui.fps_cap);

    rlImGuiSetup(true);

    auto colors = ImGui::GetStyle().Colors;
    colors[ImGuiCol_Header]        = ImVec4(0.45f, 0.15f, 0.11f, 0.8f);
    colors[ImGuiCol_HeaderHovered] = ImVec4(0.35f, 0.15f, 0.15f, 0.5f);
    colors[ImGuiCol_HeaderActive]  = ImVec4(0.40f, 0.20f, 0.20f, 0.99f);

    colors[ImGuiCol_TitleBg] = ImVec4(0.30f, 0.10f, 0.10f, 0.5f);
    colors[ImGuiCol_TitleBgActive] = ImVec4(0.55f, 0.25f, 0.15f, 0.9f);
    colors[ImGuiCol_TitleBgCollapsed] = ImVec4(0.20f, 0.05f, 0.05f, 0.3f);

    // get max concurrent threads
    ui.thread_count = std::thread::hardware_concurrency();
    if (ui.thread_count == 0) ui.thread_count = 1;
    ui.thread_count_max = ui.thread_count;

    defaults.init();
    _init_threads();
}

App::~App() 
{
    defaults.cleanup();
    map.noise.clear(); // cleanup memory

    rlImGuiShutdown();
    CloseWindow();
}



bool App::running()
{
    return !WindowShouldClose();
}

void App::update()
{
    ClearBackground(DARKBROWN);

    _draw3d();
    _drawui();

    EndDrawing();
}

void App::_draw3d()
{
    BeginMode3D(camera);
    ClearBackground(DARKBROWN);
    DrawGrid(10, 1.0f);
    UpdateCamera(&camera, CAMERA_ORBITAL);
    EndMode3D();
}

void App::_drawui()
{
    rlImGuiBegin();
    ImGui::PushFont(NULL, ImGui::GetStyle().FontSizeBase * ui.zoom);
    
    ImGui::Begin("Main", NULL, ImGuiWindowFlags_AlwaysAutoResize);
    _ui_settings();
    _ui_map();
    ImGui::End();

    if (defaults.show_preview) defaults._ui_show_curve_previews(map);

//    ImGui::ShowDemoWindow();
    ImGui::ShowStyleEditor();

    ImGui::PopFont();
    rlImGuiEnd();
}

void App::_ui_settings()
{
    if (ImGui::CollapsingHeader("Settings")) 
    {
        ImGui::SliderFloat("Zoom", &ui.zoom, 1.0f, 3.0f);
        
        if (ImGui::SliderInt("FPS", &ui.fps_cap, 0, 144)) 
        {
            SetTargetFPS(ui.fps_cap);
        }

        if (ImGui::Checkbox("Dark Mode", &ui.dark_mode)) 
        {
            if (ui.dark_mode) {
                ImGui::StyleColorsDark();
            } else {
                ImGui::StyleColorsLight();
            }
        }

        ImGui::SameLine();
        ImGui::Text("- FPS: %d", GetFPS());

        if (ImGui::SliderInt("Threads", &ui.thread_count, 1, ui.thread_count_max)) 
        {
            // Re-initialise background threads
            _init_threads();
        }

        if (ImGui::SliderInt("preview", &defaults.preview_size, 32, 256)) {
            defaults.init();
        }
    }
}

void App::_ui_map()
{
    static char lod_buffer[32];
    snprintf(lod_buffer, sizeof(lod_buffer), "lod %d", 1 << map.lod_steps);
    
    if (ImGui::CollapsingHeader("Map")) 
    {
        ImGui::InputText("Name", map.name, sizeof(map.name));
        ImGui::SliderInt3("Size", &map.size.x, 0, 16384);

        ImGui::Checkbox("Show Preview", &defaults.show_preview);

        ImGui::Text("Curves");
        ImGui::SameLine();
        ImGui::Text("scale");
        if (ImGui::Combo("x", (int*)&map.curve.x.type, curve_names, 37)) {
            defaults.previews_dirty = true;
        }
        ImGui::SameLine();
        if (ImGui::SliderFloat("##x", &map.curve.x.scale, 0.1f, 4.0f)) {
            defaults.previews_dirty = true;
        }
        if (ImGui::Combo("y", (int*)&map.curve.y.type, curve_names, 37)) {
            defaults.previews_dirty = true;
        }
        ImGui::SameLine();
        if (ImGui::SliderFloat("##y", &map.curve.y.scale, 0.1f, 4.0f)) {
            defaults.previews_dirty = true;
        }
        if (ImGui::Combo("z", (int*)&map.curve.z.type, curve_names, 37)) {
            defaults.previews_dirty = true;
        }
        ImGui::SameLine();
        if (ImGui::SliderFloat("##z", &map.curve.z.scale, 0.1f, 4.0f)) {
            defaults.previews_dirty = true;
        }
        
        ImGui::SliderInt(lod_buffer, &map.lod_steps, 3, 16);
        
        if (map.noise.empty()) 
        {
            if (ImGui::Button("Add Noise")) {
                map.noise.emplace_back();
                map.current_noise = 0;
            }
        } 
        else 
        {
            if (map.current_noise < 0) map.current_noise = 0;
            if (map.current_noise >= static_cast<int>(map.noise.size())) map.current_noise = static_cast<int>(map.noise.size()) - 1;

            NoiseInfo *info = &map.noise[map.current_noise];
            
            ImGui::SliderFloat3("offset", &info->offset.x, -1000, 1000);
            ImGui::SliderFloat2("range", &info->range.x, -1.0f, 1.0f);
        }
    }
}



void App::_init_threads()
{
    // TODO: Initialise background threads
}

}