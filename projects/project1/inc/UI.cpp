#include "rlImGui.h"
#include <imgui.h>
#include "NM.hpp"

#include <iostream>

void _UI_MAIN::draw()
{
    rlImGuiBegin();

    ImGui::Begin("Hello World");

    if (ImGui::Button("Test Button")) 
    {
        area.GetExtents();
        area.BuildCache();

        std::cout << "Button clicked!" << std::endl;
    }

    ImGui::Text("This is a test window");
    ImGui::End();

    rlImGuiEnd();
}