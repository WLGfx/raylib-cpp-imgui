#include "NoiseMap.hpp"

#include "Image.hpp"
#include "Texture.hpp"
#include "rlImGui.h"
#include <algorithm>
#include <imgui.h>
#include <raylib.h>

NoiseMapEditor::NoiseMapEditor()
{
    ui.window.Init(1280,800,"NoiseMap Editor");
    ui.window.SetTargetFPS(ui.fps);
    ui.window.SetState(FLAG_WINDOW_RESIZABLE | FLAG_WINDOW_MAXIMIZED | FLAG_MSAA_4X_HINT);
    
    rlImGuiSetup(true);

    ui.image = RImage::Cellular(256, 256, 8);
    ui.texture = RTexture(ui.image);
}

NoiseMapEditor::~NoiseMapEditor()
{
    ui.texture.Unload();
    ui.image.Unload();

    rlImGuiShutdown();
    ui.window.Close();
}

bool NoiseMapEditor::run() {
    bool exit = ui.window.ShouldClose();

    if (!exit)
    {
        ui.window.BeginDrawing();
        ui.window.ClearBackground(DARKBROWN);

        ui.camera.BeginMode();

        ::DrawGrid(8, 64);

        ::DrawLine3D({-1000, 0, 0}, {0.02, 0, 0}, RED);
        ::DrawLine3D({0, -1000, 0}, {0, 0.02, 0}, DARKGREEN);
        ::DrawLine3D({0, 0, -1000}, {0, 0, 0.02}, BLUE);

        ::DrawLine3D({0, 0.04, 0}, {1000, 0, 0}, { 200, 100, 0, 255 });
        ::DrawLine3D({0, 0.04, 0}, {0, 1000, 0}, GREEN);
        ::DrawLine3D({0, 0, 0.04}, {0, 0, 1000}, { 0, 150, 200, 255 });
        
        ::DrawLine3D({64, 0, 0}, {0, 64, 0}, WHITE);
        ::DrawLine3D({0, 0, 64}, {0, 64, 0}, WHITE);

        if (ui.view_debug)
        {
            for (NoiseMapShape &shape : shapes)
            {
                Vector3 pos = {(float)shape.pos.x, (float)shape.pos.y, (float)shape.pos.z};
                Vector3 size = {(float)shape.size.x, (float)shape.size.y, (float)shape.size.z};
                ::DrawCubeV(pos, size, {0, 200, 0, 16});
                ::DrawCubeWiresV(pos, size, GREEN);
            }
        }

        ui.camera.EndMode();
        ui.camera.Update(CAMERA_ORBITAL);
        
        draw_ui();
        
        ui.window.EndDrawing();
    }
    
    return exit;
}

void NoiseMapEditor::draw_ui() 
{
    rlImGuiBegin();
    ImGui::PushFont(NULL, ImGui::GetStyle().FontSizeBase * ui.zoom);

    ImGui::Begin("Noise Map Editor");

    if (ImGui::CollapsingHeader("Display")) 
    {
        ImGui::DragFloat("Zoom", &ui.zoom, 0.1f, 0.5f, 3.0f);
        ImGui::Text("FPS: %d", GetFPS());
        if (ImGui::DragInt("FPS Cap", &ui.fps, 1, 0, 120)) 
            SetTargetFPS(ui.fps);
    }

    if (ImGui::CollapsingHeader("Shapes"))
    {
        if (ImGui::Button(" + ")) 
        {
            shapes.push_back(NoiseMapShape());
            ui.shape_index = shapes.size() - 1;
        }
        ImGui::SameLine();
        if (shapes.size())
        {
            if (ImGui::Button(" - ")) 
            {
                shapes.erase(shapes.begin() + ui.shape_index);
                if (ui.shape_index >= shapes.size()) ui.shape_index = shapes.size() - 1;
            }
        }
        bool update = 0;
        if (shapes.size())
        {
            ImGui::SliderInt("index", &ui.shape_index, 0, shapes.size() - 1);
            ImGui::DragInt3("pos", &shapes[ui.shape_index].pos.x, 32, -10000, 10000);
            ImGui::DragInt3("size", &shapes[ui.shape_index].size.x, 32, -10000, 10000);
            ImGui::DragFloat2("range", &shapes[ui.shape_index].range.min);
            ImGui::DragInt("filter", &shapes[ui.shape_index].filter, 1, 0, 4096);
            ImGui::Checkbox("add", &shapes[ui.shape_index].block_add);
            
            ImGui::SameLine();
            ImGui::Checkbox("debug", &ui.view_debug);
            
            // draw new subsection for noise
            if (ImGui::CollapsingHeader("Noise"))
            {

                update |= ImGui::DragInt("Seed", &shapes[ui.shape_index].noise.mSeed, 1, 0, 10000);
                ImGui::SameLine();
                if (ImGui::Button("?"))
                {
                    shapes[ui.shape_index].noise.mSeed = rand() % 10000;
                }

                update |= ImGui::DragFloat3("Offset", &shapes[ui.shape_index].offset.x);
                update |= ImGui::DragFloat("frequency", &shapes[ui.shape_index].noise.mFrequency, 0.002f, 0.001f, 2.0f);
                int noise_type = (int)shapes[ui.shape_index].noise.mNoiseType;
                if (ImGui::Combo("Type", &noise_type, ui.noise_type_names, 6))
                {
                    shapes[ui.shape_index].noise.mNoiseType = (FastNoiseLite::NoiseType)noise_type;
                    update = true;
                }
                int fractal_type = (int)shapes[ui.shape_index].noise.mFractalType;
                if (ImGui::Combo("Fractal", &fractal_type, ui.fractal_type_names, 6))
                {
                    shapes[ui.shape_index].noise.mFractalType = (FastNoiseLite::FractalType)fractal_type;
                    update = true;
                }
                update |= ImGui::DragInt("octaves", &shapes[ui.shape_index].noise.mOctaves, 1, 1, 10);
                update |= ImGui::DragFloat("lacunarity", &shapes[ui.shape_index].noise.mLacunarity, 0.002f, 0.001f, 2.0f);
                update |= ImGui::DragFloat("gain", &shapes[ui.shape_index].noise.mGain, 0.01f, 0.01f, 10.0f);
                update |= ImGui::DragFloat("weight", &shapes[ui.shape_index].noise.mWeightedStrength, 0.01f, 0.0f, 4.0f);
                update |= ImGui::DragFloat("ping-pong", &shapes[ui.shape_index].noise.mPingPongStrength, 0.01f, 0.0f, 10.0f);
                
                int domain_warp_type = (int)shapes[ui.shape_index].noise.mDomainWarpType;
                if (ImGui::Combo("dom warp", &domain_warp_type, ui.domain_warp_type_names, 3))
                {
                    shapes[ui.shape_index].noise.mDomainWarpType = (FastNoiseLite::DomainWarpType)domain_warp_type;
                    update = true;
                }
                update |= ImGui::DragFloat("dom amp", &shapes[ui.shape_index].noise.mDomainWarpAmp, 0.01f, 0.0f, 10.0f);
                
                if (noise_type == FastNoiseLite::NoiseType_Cellular)
                {
                    int cell_dist_func = (int)shapes[ui.shape_index].noise.mCellularDistanceFunction;
                    if (ImGui::Combo("cell dist", &cell_dist_func, ui.cell_dist_names, 4))
                    {
                        shapes[ui.shape_index].noise.mCellularDistanceFunction = (FastNoiseLite::CellularDistanceFunction)cell_dist_func;
                        update = true;
                    }
                    int cell_return_type = (int)shapes[ui.shape_index].noise.mCellularReturnType;
                    if (ImGui::Combo("cell ret", &cell_return_type, ui.cell_return_type_names, 7))
                    {
                        shapes[ui.shape_index].noise.mCellularReturnType = (FastNoiseLite::CellularReturnType)cell_return_type;
                        update = true;
                    }
                    update |= ImGui::DragFloat("cell jitter", &shapes[ui.shape_index].noise.mCellularJitterModifier, 0.01f, 0.0f, 10.0f);
                    
                }
                //
            }
            ImGui::Checkbox("show", &ui.view_noise);
            ImGui::SameLine();
            ImGui::Checkbox("range", &ui.view_range);

            if (update) ui.view_update = true;
            
            if (ui.view_noise)
            {
                if (ui.view_update)
                {
                    // Update image and texture with new noise
                    for (int w = 0; w < 256; w++)
                    {
                        for (int h = 0; h < 256; h++)
                        {
                            float v = shapes[ui.shape_index].noise.GetNoise((float)w - 128.0f + shapes[ui.shape_index].offset.x, (float)h - 128.0f + shapes[ui.shape_index].offset.z);
                            v = (v + 1.0f) * 0.5f; // Normalize to 0-1
                            v = std::clamp(v, 0.0f, 1.0f);
                            unsigned char c = (unsigned char)(v * 255.0f);
                            // plot the pixel
                            ui.image.DrawPixel(w, h, {c, c, c, 255});
                        }
                    }
                    ui.image.DrawLine({128, 0}, {128, 255}, BLUE);
                    ui.image.DrawLine({0, 128}, {256, 128}, RED);
                    // Update texture with new image data
                    UpdateTexture(ui.texture, ui.image.GetData());
                    
                    ui.view_update = false;
                }
                ImGui::Image(ui.texture.id, {256, 256});
            }
        }
    }

    ImGui::End();
    
    ImGui::PopFont();
    ImGui::ShowDemoWindow();
    rlImGuiEnd();
}

void NoiseMapEditor::update_cache()
{
    // Calculate min and max coordinates from all shapes
    min = {0, 0, 0};
    max = {0, 0, 0};
    
    if (!shapes.empty()) {
        // Initialize with first shape's position
        min = {static_cast<int>(shapes[0].pos.x), static_cast<int>(shapes[0].pos.y), static_cast<int>(shapes[0].pos.z)};
        max = min;
        
        // Find min and max across all shapes
        for (const auto& shape : shapes) {
            min.x = std::min(min.x, static_cast<int>(shape.pos.x - shape.size.x / 2));
            min.y = std::min(min.y, static_cast<int>(shape.pos.y - shape.size.y / 2));
            min.z = std::min(min.z, static_cast<int>(shape.pos.z - shape.size.z / 2));
            
            max.x = std::max(max.x, static_cast<int>(shape.pos.x + shape.size.x / 2));
            max.y = std::max(max.y, static_cast<int>(shape.pos.y + shape.size.y / 2));
            max.z = std::max(max.z, static_cast<int>(shape.pos.z + shape.size.z / 2));
        }
    }
}
