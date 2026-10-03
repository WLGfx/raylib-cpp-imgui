#include "App.h"
#include "rlImGui.h" 
#include <cstdio>
#include <imgui.h>

namespace wl
{

void App::_drawui()
{
    rlImGuiBegin();
    
    ImGui::PushFont(NULL, ImGui::GetStyle().FontSizeBase * ui.zoom);
    
    ImGui::Begin("Main", NULL, ImGuiWindowFlags_AlwaysAutoResize);
    ImGui::PushItemWidth(180.0f * ui.zoom);
    _ui_settings();
    _ui_map();
    ImGui::PopItemWidth();
    ImGui::End();
    
    _ui_noise();

    if (defaults.show_preview) defaults._ui_show_curve_previews(map);

//    ImGui::ShowDemoWindow();
//    ImGui::ShowStyleEditor();

    ImGui::PopFont();
    rlImGuiEnd();
}

void App::_ui_settings()
{
    if (ImGui::CollapsingHeader("Settings", ImGuiTreeNodeFlags_DefaultOpen)) 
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
            defaults.previews_dirty = true;
        }

        if (ImGui::SliderInt("LOD Distance", &defaults.render_lod_distance, 1, 10)) {}
        
        if (ImGui::SliderInt("LOD Size", &defaults.render_lod_lod_size, 1, 10)) {}
    }
}

void App::_ui_map()
{
    static char lod_buffer[32];
    snprintf(lod_buffer, sizeof(lod_buffer), "lod %d", 1 << map.lod_steps);
    
    if (ImGui::CollapsingHeader("Map", ImGuiTreeNodeFlags_DefaultOpen)) 
    {
        ImGui::InputText("Name", map.name, sizeof(map.name));
        ImGui::SliderInt3("Size", &map.size.x, 0, 16384);
        ImGui::SliderInt("bias", &map.bias, 0, 255);

        ImGui::Checkbox("Show Preview", &defaults.show_preview);

        ImGui::Text("Curves");
        ImGui::SameLine();
        ImGui::Text("scale");
        if (ImGui::Combo("x", (int*)&map.curve.x.type, curve_names, 38)) {
            defaults.previews_dirty = true;
        }
        //ImGui::SameLine();
        if (ImGui::SliderFloat("##x", &map.curve.x.scale, 0.1f, 4.0f)) {
            defaults.previews_dirty = true;
        }
        if (ImGui::Combo("y", (int*)&map.curve.y.type, curve_names, 38)) {
            defaults.previews_dirty = true;
        }
        //ImGui::SameLine();
        if (ImGui::SliderFloat("##y", &map.curve.y.scale, 0.1f, 4.0f)) {
            defaults.previews_dirty = true;
        }
        if (ImGui::Combo("z", (int*)&map.curve.z.type, curve_names, 38)) {
            defaults.previews_dirty = true;
        }
        //ImGui::SameLine();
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
            if (map.current_noise >= map.noise.size()) map.current_noise = map.noise.size() - 1;
        }
    }
}

void App::_ui_noise()
{
    int i = map.current_noise;
    if (i < 0 || i >= map.noise.size()) return;

    FastNoiseLite &noise = map.noise[i].noise;
    
    ImGui::Begin("Noise",NULL, ImGuiWindowFlags_AlwaysAutoResize);
    ImGui::PushItemWidth(180.0f * ui.zoom);

    ImGui::SliderFloat3("offset", &map.noise[i].offset.x, -1000, 1000);
    ImGui::SliderFloat2("range", &map.noise[i].range.x, -1.0f, 1.0f);
    
    ImGui::SliderInt("Seed      ", &noise.mSeed, 0, 0x7ffffff);
    ImGui::SliderFloat("Frequency ", &noise.mFrequency, 0.001f, 2.0f);
    ImGui::Combo("Type    ", (int*)&noise.mNoiseType, NoiseTypeNames, 6);
    ImGui::Combo("Rotation ", (int*)&noise.mRotationType3D, RotationType3DNames, 3);
    ImGui::Combo("Transform3D", (int*)&noise.mTransformType3D, TransformType3DNames, 4);
    
    ImGui::Combo("Fractal ", (int*)&noise.mFractalType, FractalTypeNames, 6);
    ImGui::SliderInt("Octaves   ", &noise.mOctaves, 1, 8);
    ImGui::SliderFloat("Lacunarity", &noise.mLacunarity, 0.1f, 10.0f);
    ImGui::SliderFloat("Gain      ", &noise.mGain, 0.0f, 2.0f);
    ImGui::SliderFloat("WStrength ", &noise.mWeightedStrength, 0.0f, 2.0f);
    ImGui::SliderFloat("PingPong  " , &noise.mPingPongStrength, 0.0f, 2.0f);
    
    ImGui::Combo("CellDist", (int*)&noise.mCellularDistanceFunction, CellularDistanceFunctionNames, 4);
    ImGui::Combo("CellRetn", (int*)&noise.mCellularReturnType, CellularReturnTypeNames, 7);
    ImGui::SliderFloat("CellJitter", &noise.mCellularJitterModifier, 0.0f, 4.0f);
    
    ImGui::Combo("DomainWT", (int*)&noise.mDomainWarpType, DomainWarpTypeNames, 3);
    ImGui::Combo("WarpTransform", (int*)&noise.mWarpTransformType3D, TransformType3DNames, 4);
    ImGui::SliderFloat("DwarpAmp", &noise.mDomainWarpAmp, 0.0f, 10.0f);
    
    ImGui::PopItemWidth();
    ImGui::End();
}

const char *NoiseTypeNames[6] = { "OpenSimplex2", "OpenSimplex2S", "Cellular", "Perlin", "ValueCubic", "Value" };
const char *RotationType3DNames[3] = { "None", "ImproveXYPlanes", "ImproveXZPlanes" };
const char *TransformType3DNames[4] = { "None", "ImproveXYPlanes", "ImproveXZPlanes", "DefaultOpenSimplex2" };
const char *FractalTypeNames[6] = { "None", "FBm", "Ridged", "PingPong", "DomainWarpProgressive", "DomainWarpIndependant" };
const char *CellularDistanceFunctionNames[4] = { "Euclidean", "EuclideanSq", "Manhattan", "Hybrid" };
const char *CellularReturnTypeNames[7] = { "CellValue", "Distance", "Distance2", "Distance2Add", "Distance2Sub", "Distance2Mul", "Distance2Div" };
const char *DomainWarpTypeNames[3] = { "OpenSimplex2", "OpenSimplex2Reduced", "BasicGrid" };

}