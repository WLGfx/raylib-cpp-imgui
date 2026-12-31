#include "editor.hpp"

#include <imgui.h>
#include <raylib.h>
#include "app/FastNoiseLite.h"
#include "rlImGui.h"

#include <cmath>

namespace wl {

Editor::Editor()
{
    // TODO setup a preview texture for noise editing which changes only during UI changes
    _init_noise_preview();
}

Editor::~Editor()
{
    // TODO Cleanup resources if necessary
    _del_noise_preview();
}

void Editor::_del_noise_preview()
{
    if (IsImageValid(_noise_preview_image))
    {
        UnloadImage(_noise_preview_image);
    }
    
    if (IsTextureValid(_noise_preview_texture))
    {
        UnloadTexture(_noise_preview_texture);
    }
}

void Editor::_init_noise_preview()
{
    // cleanup check first
    _del_noise_preview();

    _noise_preview_image = GenImageColor(ui.preview_noise_size, ui.preview_noise_size, BLACK);
    _noise_preview_texture = LoadTextureFromImage(_noise_preview_image);
}

void Editor::_update_noise_preview()
{
    if (!view.map.noise.empty() &&
        IsImageValid(_noise_preview_image) && 
        IsTextureValid(_noise_preview_texture))
    {
        // size changed since last update?
        if (_noise_preview_image.width != ui.preview_noise_size)
        {
            _init_noise_preview(); // resize preview image
            // TODO could crash here
        }

        // I've got the size now draw the image pixel by pixel using the noise return and height
        //

        for (int x = 0; x < ui.preview_noise_size; x++)
        {
            for (int y = 0; y < ui.preview_noise_size; y++)
            {
                float noise_value = view.map.noise[ui.current_noise_selected].noise.GetNoise((float)x, (float)y);
                // normalise it
                uint8_t h = ((noise_value + 1.0f) / 2.0f * 256.0f);
                Color color = {h, h, h, 255};
                ImageDrawPixel(&_noise_preview_image, x, y, color);
            }
        }

        UpdateTexture(_noise_preview_texture, _noise_preview_image.data);
    }
}

void Editor::update()
{
    BeginDrawing();
    ClearBackground(DARKBROWN);

    _update_3d_view();
    _show_ui();
    DrawText(TextFormat("FPS: %d", GetFPS()), 10, 10, 20, WHITE);

    EndDrawing();
}

void Editor::_update_3d_view()
{
    BeginMode3D(view.camera);

    DrawGrid(8, 8); // ground grid
    view.update();

    EndMode3D();
    UpdateCamera(&view.camera, CAMERA_ORBITAL);
}

void Editor::_show_ui()
{
    rlImGuiBegin();

    ImGui::PushFont(NULL, ImGui::GetStyle().FontSizeBase * ui.scale);

    _ui_main();
    _ui_map();

    ImGui::PopFont();
    rlImGuiEnd();
}

void Editor::_ui_main()
{
    ImGui::Begin("Main", NULL);

    ImGui::PushItemWidth(ui.scale * 50);
    if (ImGui::Checkbox("Active", &ui.active)) {
        // Handle active change
    }
    ImGui::PopItemWidth();

    ImGui::SameLine();
    ImGui::PushItemWidth(ui.scale * 100);
    ImGui::SliderFloat("UI  ", &ui.scale, 1, 4);

    ImGui::SameLine();
    if (ImGui::SliderInt("FPS ", &ui.fps, 0, 200)) {
        // Handle FPS change
        SetTargetFPS(ui.fps);
    }

    ImGui::PushItemWidth(ui.scale * 300);
    { // camera settings
        ImGui::Text("Camera");

        int size_max = fmax(fmax(view.map.size.x, view.map.size.y), view.map.size.z);

        ImGui::SliderFloat3("Target",   &view.camera.target.x,   -size_max, size_max);
        ImGui::SliderFloat3("Position", &view.camera.position.x, -size_max, size_max);
        ImGui::SliderFloat3("Up",       &view.camera.up.x,       -1.0f,     1.0f);
    }

    ImGui::PopItemWidth();
    ImGui::End();
}

void Editor::_ui_map()
{
    bool changed = false;

    ImGui::Begin("Map", NULL);

    // prepare a floating point variable with the memory usage in megabytes
    float memory_usage_mb = static_cast<float>(
        1 << (view.map.size_shift.x + view.map.size_shift.y + view.map.size_shift.z - 20)
        ); // 2^(x+y+z) / 1024^2

    ImGui::Text("Size: %d x %d x %d, RAM: %d Mb, %.2f Gb",
        view.map.size.x,
        view.map.size.y,
        view.map.size.z,
        static_cast<int>(memory_usage_mb),
        memory_usage_mb / 1024.0f);

    if (ImGui::SliderInt3("Size", &view.map.size_shift.x, 8, 20))
    {
        view.map.size.x = 1 << view.map.size_shift.x;
        view.map.size.y = 1 << view.map.size_shift.y;
        view.map.size.z = 1 << view.map.size_shift.z;

        view.map.cleanup();
        view.map.init();
    }

    // Noise UI
    if (ImGui::Button("Noise +"))
    {
        view.map.noise.push_back({ 0, 0, 0 });
        if (ui.current_noise_selected < 0) 
        {
            ui.current_noise_selected = 0;
        }
        changed = true;
    }
    if (view.map.noise.size() > 0)
    {
        ImGui::SameLine();
        if (ImGui::Button("Noise -")) // fixed
        {
            view.map.noise.pop_back();
            if (ui.current_noise_selected >= view.map.noise.size())
            {
                ui.current_noise_selected--;
            }
            changed = true;
        }

        if (view.map.noise.size() > 0)
        {
            ImGui::SameLine();
            ImGui::PushItemWidth(150 * ui.scale);

            const char *text[] = { "Add", "Remove" };

            // add combo box with an entry for each each noise generator
            if (ImGui::BeginCombo("Noise", 
                TextFormat("Noise %d - %s", 
                    ui.current_noise_selected, 
                    view.map.noise[ui.current_noise_selected].flags ? text[0] : text[1])
                ) )
            {
                for (size_t i = 0; i < view.map.noise.size(); ++i)
                {
                    // each noise defined as either add or remove
                    bool is_selected = (ui.current_noise_selected == i);
                    ImGui::PushID(i);
                    
                    if (ImGui::Selectable(
                        ( view.map.noise[i].flags ? text[0] : text[1]), 
                        is_selected) ) 
                    {
                        ui.current_noise_selected = i;
                        changed = true;
                    }

                    if (is_selected)
                    {
                        ImGui::SetItemDefaultFocus();
                    }
                    ImGui::PopID();
                }
                ImGui::EndCombo();
            }

            ImGui::PopItemWidth();

            ImGui::SameLine();
            changed |= ImGui::Checkbox("Add", &view.map.noise[ui.current_noise_selected].flags);

            changed |= ImGui::SliderFloat("Height", &view.map.noise[ui.current_noise_selected].height, 0.0001, 2);

            const char *noise_type[] = {
                "OpenSimplex2",
                "OpenSimplex2S",
                "Cellular",
                "Perlin",
                "ValueCubic",
                "Value"
            };
            ImGui::PushItemWidth(120 * ui.scale);
            int noise_type_selected = (int)view.map.noise[ui.current_noise_selected].noise.mNoiseType;
            if (ImGui::Combo("##t", &noise_type_selected, &noise_type[0], 6))
            {
                view.map.noise[ui.current_noise_selected].noise.SetNoiseType((FastNoiseLite::NoiseType)noise_type_selected);
                changed = true;
            }

            ImGui::SameLine();
            const char *rotation_type_3d[] = {
                "None", "XY Improve", "XZ Improve"
            };
            int rotation_type_selected = (int)view.map.noise[ui.current_noise_selected].noise.mRotationType3D;
            if (ImGui::Combo("##r", &rotation_type_selected, &rotation_type_3d[0], 3))
            {
                view.map.noise[ui.current_noise_selected].noise.SetRotationType3D((FastNoiseLite::RotationType3D)rotation_type_selected);
                changed = true;
            }

            ImGui::SameLine();
            const char *fractal_type[] = {
                "None", "FBm", "Ridged", "PinPong", "Progress", "Independ"
            };
            int fractal_type_selected = (int)view.map.noise[ui.current_noise_selected].noise.mFractalType;
            if (ImGui::Combo("##f", &fractal_type_selected, &fractal_type[0], 5))
            {
                view.map.noise[ui.current_noise_selected].noise.SetFractalType((FastNoiseLite::FractalType)fractal_type_selected);
                changed = true;
            }

            const char *cellular_distance_function[] = {
                "Euclidean", "EuclideanSq", "Manhattan", "Hybrid" 
            };
            int cellular_distance_selected = (int)view.map.noise[ui.current_noise_selected].noise.mCellularDistanceFunction;
            if (ImGui::Combo("##df", &cellular_distance_selected, &cellular_distance_function[0], 4))
            {
                view.map.noise[ui.current_noise_selected].noise.SetCellularDistanceFunction((FastNoiseLite::CellularDistanceFunction)cellular_distance_selected);
                changed = true;
            }

            ImGui::SameLine();
            const char *cellular_return_type[] = {
                "Value",
                "Distance",
                "Distance2",
                "DistanceAdd",
                "DistanceSub",
                "DistanceMul",
                "DistanceDiv"
            };
            int cellular_return_selected = (int)view.map.noise[ui.current_noise_selected].noise.mCellularReturnType;
            if (ImGui::Combo("##rt", &cellular_return_selected, &cellular_return_type[0], 7))
            {
                view.map.noise[ui.current_noise_selected].noise.SetCellularReturnType((FastNoiseLite::CellularReturnType)cellular_return_selected);
                changed = true;
            }

            ImGui::SameLine();
            const char *domain_warp_type[] = {
                "OpenSimplex2",
                "OpenSimplexReduced",
                "BasicGrid"
            };
            int domain_warp_selected = (int)view.map.noise[ui.current_noise_selected].noise.mDomainWarpType;
            if (ImGui::Combo("##dw", &domain_warp_selected, &domain_warp_type[0], 3))
            {
                view.map.noise[ui.current_noise_selected].noise.SetDomainWarpType((FastNoiseLite::DomainWarpType)domain_warp_selected);
                changed = true;
            }

            ImGui::PopItemWidth();
            ImGui::PushItemWidth(140 * ui.scale);

            changed |= ImGui::SliderInt("Seed  ", &view.map.noise[ui.current_noise_selected].noise.mSeed, 0, 99999999);
            ImGui::SameLine();
            changed |= ImGui::SliderFloat("Freq", &view.map.noise[ui.current_noise_selected].noise.mFrequency, 0.0001, 1);

            changed |= ImGui::SliderInt("Octa  ", &view.map.noise[ui.current_noise_selected].noise.mOctaves, 1, 16);
            ImGui::SameLine();
            changed |= ImGui::SliderFloat("Lacu", &view.map.noise[ui.current_noise_selected].noise.mLacunarity, 0.001, 8);

            changed |= ImGui::SliderFloat("Gain  ", &view.map.noise[ui.current_noise_selected].noise.mGain, 0.0001, 8);
            ImGui::SameLine();
            changed |= ImGui::SliderFloat("WStr", &view.map.noise[ui.current_noise_selected].noise.mWeightedStrength, 0, 4);

            changed |= ImGui::SliderFloat("Ping  ", &view.map.noise[ui.current_noise_selected].noise.mPingPongStrength, 0, 4);
            ImGui::SameLine();
            changed |= ImGui::SliderFloat("FBnd", &view.map.noise[ui.current_noise_selected].noise.mFractalBounding, 0, 4);

            changed |= ImGui::SliderFloat("Jitt  ", &view.map.noise[ui.current_noise_selected].noise.mCellularJitterModifier, 0, 4);
            ImGui::SameLine();
            changed |= ImGui::SliderFloat("WAmp", &view.map.noise[ui.current_noise_selected].noise.mDomainWarpAmp, 0, 4);

            ImGui::PopItemWidth();

            // At this point changed(bool) will trigger updating the preview texture

            if (changed)
            {
                _update_noise_preview();
            }

            rlImGuiImage(&_noise_preview_texture);
            // TODO add curve selection and editing...
        }
    }

    

    

    

    // Noise UI


    ImGui::End();
}

} // namespace wl