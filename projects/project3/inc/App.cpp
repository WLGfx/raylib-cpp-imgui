#include "App.h"
#include <imgui.h>
#include <raylib.h>
#include "rlImGui.h"

namespace wl 
{

App::App(int width, int height, const char *title) 
{
    // Initialise App (Raylib, ImGui, etc)

    InitWindow(width, height, title);
    SetWindowState(FLAG_WINDOW_RESIZABLE);
    SetTargetFPS(ui.fps_cap);

    rlImGuiSetup(true);

    // get max concurrent threads
    ui.thread_count = std::thread::hardware_concurrency();
    if (ui.thread_count == 0) ui.thread_count = 1;
    ui.thread_count_max = ui.thread_count;

    _init_threads();
}

App::~App() 
{
    //
    // Cleanup
    //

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
    
    _ui_settings();
    _ui_map();

    ImGui::PopFont();
    rlImGuiEnd();
}

void App::_ui_settings()
{
    ImGui::Begin("Settings", NULL, ImGuiWindowFlags_AlwaysAutoResize);
    
    ImGui::SliderFloat("Zoom", &ui.zoom, 1.0f, 3.0f);
    if (ImGui::SliderInt("FPS", &ui.fps_cap, 0, 144)) {
        SetTargetFPS(ui.fps_cap);
    }
    if (ImGui::Checkbox("Dark Mode", &ui.dark_mode)) {
        if (ui.dark_mode) {
            ImGui::StyleColorsDark();
        } else {
            ImGui::StyleColorsLight();
        }
    }
    ImGui::SameLine();
    ImGui::Text("- FPS: %d", GetFPS());
    if (ImGui::SliderInt("Threads", &ui.thread_count, 1, ui.thread_count_max)) {
        // Re-initialise background threads
        _init_threads();
    }
    
    ImGui::End();
}

void App::_ui_map()
{
    ImGui::Begin("Map");
    
    ImGui::Text("Map");

    ImGui::BeginChild("MapChild", ImVec2(0, 0), true);
    ImGui::Button("Press me");
    ImGui::EndChild();
    
    ImGui::End();
}

void App::_init_threads()
{
    // TODO: Initialise background threads
}

}