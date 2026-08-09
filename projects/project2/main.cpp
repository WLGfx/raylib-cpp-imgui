#include "imgui.h"
#include "rlImGui.h"

#include <raylib-cpp.hpp>

int main() {
    raylib::Window window(800, 600, "Raylib + ImGui Project");
    window.SetTargetFPS(60);

    rlImGuiSetup(true);
    
    while (!window.ShouldClose()) {
        window.BeginDrawing();
        window.ClearBackground(RAYWHITE);
        
        rlImGuiBegin();

        ImGui::Begin("Hello World");
        ImGui::Text("This is a test window");
        ImGui::Text("from project 2");
        ImGui::End();
        
        ImGui::ShowFontSelector("FONT");
        
        rlImGuiEnd();
        
        window.EndDrawing();
    }

    rlImGuiShutdown();

    return 0;
}