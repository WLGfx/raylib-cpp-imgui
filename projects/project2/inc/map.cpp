#include "map.hpp"
#include "FastNoiseLite.h"
#include "rlImGui.h"
#include <cstdint>
#include <imgui.h>
#include <raylib.h>

namespace WL {

void write_i32(std::ofstream &file, int32_t value) {
    file.write(reinterpret_cast<const char*>(&value), sizeof(int32_t));
}

int32_t read_i32(std::ifstream &file) {
    int32_t value;
    file.read(reinterpret_cast<char*>(&value), sizeof(int32_t));
    return value;
}

void write_f32(std::ofstream &file, float value) {
    file.write(reinterpret_cast<const char*>(&value), sizeof(float));
}

float read_f32(std::ifstream &file) {
    float value;
    file.read(reinterpret_cast<char*>(&value), sizeof(float));
    return value;
}

void Map::write_noise_to_file(FastNoiseLite *noise, const char *filename) {
    std::ofstream file(filename, std::ios::binary);
    if (!file) {
        return;
    }
    
    //write_i32(file, noise->GetNoise(0, 0));
}

RLGame::RLGame() {
    InitWindow(1280, 720, "Raylib + ImGui Project");
    SetTargetFPS(60);
    SetWindowState(FLAG_WINDOW_RESIZABLE | FLAG_WINDOW_MAXIMIZED);

    rlImGuiSetup(true);

    // other stuff to initialise goes here...

    ImGuiStyle& style = ImGui::GetStyle();
    style.ScrollbarSize = 48.0f;
    style.GrabMinSize = 48.0f;
    style.ScrollbarRounding = 16.0f;
    style.WindowPadding = ImVec2(16.0f, 16.0f);
    style.FramePadding = ImVec2(8.0f, 8.0f);
    style.ItemSpacing = ImVec2(8.0f, 16.0f);
    style.WindowBorderSize = 24.0f;
    style.FrameBorderSize = 8.0f;
    
    ImVec4* colors = style.Colors;
    colors[ImGuiCol_TitleBgActive] = ImVec4(0.5f, 0.2f, 0.1f, 1.0f);
    colors[ImGuiCol_WindowBg] = ImVec4(0.2f, 0.1f, 0.02f, 0.8f);

    colors[ImGuiCol_Button] = ImVec4(0.5f, 0.35f, 0.05f, 1.0f);
    colors[ImGuiCol_ButtonActive] = ImVec4(0.6f, 0.4f, 0.1f, 1.0f);
    colors[ImGuiCol_ButtonHovered] = ImVec4(0.4f, 0.25f, 0.07f, 1.0f);

    colors[ImGuiCol_SliderGrab] = ImVec4(0.6f, 0.4f, 0.1f, 1.0f);
    colors[ImGuiCol_SliderGrabActive] = ImVec4(0.7f, 0.5f, 0.15f, 1.0f);

    colors[ImGuiCol_ResizeGrip] = ImVec4(0.6f, 0.4f, 0.1f, 1.0f);
    colors[ImGuiCol_ResizeGripActive] = ImVec4(0.7f, 0.5f, 0.15f, 1.0f);
    colors[ImGuiCol_ResizeGripHovered] = ImVec4(0.6f, 0.4f, 0.1f, 1.0f);

    colors[ImGuiCol_FrameBg] = ImVec4(0.1f, 0.01f, 0.02f, 0.8f);
    colors[ImGuiCol_FrameBgHovered] = ImVec4(0.3f, 0.2f, 0.05f, 0.8f);
    colors[ImGuiCol_FrameBgActive] = ImVec4(0.4f, 0.3f, 0.1f, 0.2f);

    colors[ImGuiCol_Border] = ImVec4(0.3f, 0.2f, 0.05f, 0.3f);
}

RLGame::~RLGame() {
    // unload other stuff here

    rlImGuiShutdown();
    CloseWindow();
}

bool RLGame::run() {
    bool exit = WindowShouldClose();

    if (!exit) {
        BeginDrawing();
        ClearBackground(DARKBROWN);

        BeginMode3D(camera);
        DrawGrid(64, 8);

        DrawLine3D({-1000, 0, 0}, {0.02, 0, 0}, RED);
        DrawLine3D({0, -1000, 0}, {0, 0.02, 0}, DARKGREEN);
        DrawLine3D({0, 0, -1000}, {0, 0, 0.02}, BLUE);

        DrawLine3D({0, 0.04, 0}, {1000, 0, 0}, { 200, 100, 0, 255 });
        DrawLine3D({0, 0.04, 0}, {0, 1000, 0}, GREEN);
        DrawLine3D({0, 0, 0.04}, {0, 0, 1000}, { 0, 150, 200, 255 });

        DrawLine3D({64, 0, 0}, {0, 64, 0}, WHITE);
        DrawLine3D({0, 0, 64}, {0, 64, 0}, WHITE);

        EndMode3D();

        UpdateCamera(&camera, CAMERA_ORBITAL);

        _draw_ui();

        EndDrawing();
    }

    return exit;
}

void RLGame::_draw_ui() {
    rlImGuiBegin();
    ImGui::PushFont(NULL, ImGui::GetStyle().FontSizeBase * ui_zoom);

    edit = false;
    _draw_main_ui();
    _draw_map_ui();
    _draw_noise_ui();

    //ImGui::ShowUserGuide();
    //ImGui::ShowMetricsWindow();
    //ImGui::ShowDebugLogWindow();
    //ImGui::ShowAboutWindow();
    //ImGui::ShowStyleSelector("Style");
    
    ImGui::ShowStyleEditor();
    
    ImGui::PopFont();
    rlImGuiEnd();
}

void RLGame::_draw_main_ui() {
    ImGui::Begin("Main");
    ImGui::SliderFloat("Zoom", &ui_zoom, 1.0f, 3.0f);
    
    ImGui::Text("FPS: %d", GetFPS());
    if (ImGui::SliderInt("FPS Cap", &ui_fps, 0, 144)) 
        SetTargetFPS(ui_fps);

    ImGui::SliderInt("Threads", &ui_threads, 1, 32);

    ImGui::End();
}

void RLGame::_draw_map_ui() {
    ImGui::Begin("Map");
    edit |= ImGui::SliderFloat2("Add range", &map.noise_range[0].min, 0.01f, 1.0f);
    edit |= ImGui::SliderFloat2("Del range", &map.noise_range[1].min, 0.01f, 1.0f);
    ImGui::SliderInt(map.noise_edit_index ? "Remove edit" : "Add edit", &map.noise_edit_index, 0, 1);
    
    ImGui::End();
}

void RLGame::_draw_noise_ui() {
    ImGui::Begin("Noise settings");
    edit |= ImGui::SliderInt("Seed", &map.noise[map.noise_edit_index].mSeed, 0, 6553600);
    edit |= ImGui::SliderFloat3("Offset", &map.noise_offset[map.noise_edit_index].x, -1000.0f, 1000.0f);
    edit |= ImGui::Combo("NoiseType", (int*)&map.noise[map.noise_edit_index].mNoiseType, type_names.NoiseTypeNames, 6);
    edit |= ImGui::Combo("RotationType3D", (int*)&map.noise[map.noise_edit_index].mRotationType3D, type_names.RotationType3DNames, 3);
    edit |= ImGui::Combo("FractalType", (int*)&map.noise[map.noise_edit_index].mFractalType, type_names.FractalTypeNames, 5);
    edit |= ImGui::SliderInt("Octaves", &map.noise[map.noise_edit_index].mOctaves, 1, 16);
    edit |= ImGui::SliderFloat("Frequency", &map.noise[map.noise_edit_index].mFrequency, 0.01f, 4.0f);
    edit |= ImGui::SliderFloat("Lacunarity", &map.noise[map.noise_edit_index].mLacunarity, 0.01f, 10.0f);
    edit |= ImGui::SliderFloat("Gain", &map.noise[map.noise_edit_index].mGain, 0.01f, 1.0f);
    edit |= ImGui::SliderFloat("WeightedStrength", &map.noise[map.noise_edit_index].mWeightedStrength, 0.0f, 2.0f);
    if (map.noise[map.noise_edit_index].mFractalType == FastNoiseLite::FractalType_PingPong) {
        edit |= ImGui::SliderFloat("PingPongStrength", &map.noise[map.noise_edit_index].mPingPongStrength, 0.0f, 4.0f);
    }
    if (map.noise[map.noise_edit_index].mNoiseType == FastNoiseLite::NoiseType_Cellular) {
        edit |= ImGui::Combo("CellularDistance", (int*)&map.noise[map.noise_edit_index].mCellularDistanceFunction, type_names.CellularDistanceFunctionNames, 4);
        edit |= ImGui::Combo("CellularReturnType", (int*)&map.noise[map.noise_edit_index].mCellularReturnType, type_names.CellularReturnTypeNames, 7);
        edit |= ImGui::Combo("Domain Warp Type", (int*)&map.noise[map.noise_edit_index].mDomainWarpType, type_names.DomainWarpTypeNames, 4);
        edit |= ImGui::SliderFloat("Domain Warp Amplitude", &map.noise[map.noise_edit_index].mDomainWarpAmp, 0.0f, 10.0f);
    }
    ImGui::End();
}

void Map::build_nodes(Camera3D *camera) {
    nodes.clear();

    position.x = (int)camera->position.x;
    position.y = (int)camera->position.y;
    position.z = (int)camera->position.z;

    pos_min.x = (position.x - lod_max) / lod_max;
    pos_min.y = (position.y - lod_max) / lod_max;
    pos_min.z = (position.z - lod_max) / lod_max;

    pos_max.x = (position.x + lod_max - 1) / lod_max;
    pos_max.y = (position.y + lod_max - 1) / lod_max;
    pos_max.z = (position.z + lod_max - 1) / lod_max;

    for (int z = pos_min.z; z <= pos_max.z; z++) {
        for (int y = pos_min.y; y <= pos_max.y; y++) {
            for (int x = pos_min.x; x <= pos_max.x; x++) {
                OctNode &node = nodes.emplace_back(); // all nodes start at max lod 

                node.pos = {x * lod_max, y * lod_max, z * lod_max};
                node.lod = lod_max;
                node.chunk_index = -1;

                node.total.blocks = 0;
                node.total.empty = 0;
                node.total.full = 0;
            }
        }
    }

    for (OctNode &node : nodes) nodes_list_thread.push_back(&node);

    // TODO activate background threads to process nodes
}

} // namespace

// 18th sept Matt