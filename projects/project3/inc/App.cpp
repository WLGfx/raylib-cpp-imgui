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

    auto colors = ImGui::GetStyle().Colors;
    colors[ImGuiCol_Header]        = ImVec4(0.45f, 0.15f, 0.11f, 0.8f);
    colors[ImGuiCol_HeaderHovered] = ImVec4(0.35f, 0.15f, 0.15f, 0.5f);
    colors[ImGuiCol_HeaderActive]  = ImVec4(0.40f, 0.20f, 0.20f, 0.99f);

    colors[ImGuiCol_TitleBg]          = ImVec4(0.30f, 0.10f, 0.10f, 0.5f);
    colors[ImGuiCol_TitleBgActive]    = ImVec4(0.55f, 0.25f, 0.15f, 0.9f);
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
    _close_threads();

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

}
