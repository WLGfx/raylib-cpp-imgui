#include "rlImGui.h"
#include "NM.hpp"
#include <raylib-cpp.hpp>
#include <raylib.h>

int main() 
{
    raylib::Window window(1280, 800, "Raylib + ImGui Project");
    window.SetTargetFPS(60);
    window.SetState(FLAG_WINDOW_RESIZABLE);
    //window.Maximize();

    raylib::Camera3D camera;
    camera.position = {0, 200, -250};
    camera.target = {0, 0, 0};
    camera.up = { 0, 1, 0};

    // UI init
    _UI_MAIN ui_main;

    rlImGuiSetup(true);

    while (!window.ShouldClose()) 
    {
        window.BeginDrawing();
        window.ClearBackground(DARKBROWN);

        camera.BeginMode();
        ::DrawGrid(8, 32);

        camera.EndMode();
        camera.Update(CAMERA_ORBITAL);
        
        ui_main.draw();
        
        window.EndDrawing();
    }
    
    rlImGuiShutdown();

    return 0;
}