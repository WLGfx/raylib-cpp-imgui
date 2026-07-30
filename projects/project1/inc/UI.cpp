#include "FastNoiseLite.h"
#include "rlImGui.h"
#include <asm-generic/errno.h>
#include <imgui.h>
//#include "NM.hpp"

#include <iostream>

/*void _UI_MAIN::draw()
{
    rlImGuiBegin();
    ImGui::PushFont(NULL, ImGui::GetStyle().FontSizeBase * ui_zoom);

    draw_nmarea();
    draw_shape();
    draw_noise();

    ImGui::PopFont();
    ImGui::ShowDemoWindow();
    rlImGuiEnd();
}

void _UI_MAIN::draw_nmarea()
{
    ImGui::Begin("NMArea Cache details");

    ImGui::DragFloat("Zoom", &ui_zoom, 0.1f, 0.5f, 3.0f);

    if (ImGui::DragInt("FPS Cap", &fps_cap, 1, 0, 120)) {
        SetTargetFPS(fps_cap);
    }

    ImGui::Text("FPS: %d", GetFPS());

    if (ImGui::Button("Get extents"))
        area.GetExtents();

    ImGui::SameLine();
    if (ImGui::Button("Run threads")) {
        std::cout << "Threads started..." << std::endl;
        area.BuildCache();
    }

    char buffer[256]; const char *buff = (const char*)&buffer;
    snprintf(buffer, 256, "Min extents: %d, %d, %d", area.min_extents.X, area.min_extents.Y, area.min_extents.Z);
    ImGui::Text(buff, "%s");
    
    snprintf(buffer, 256, "Max extents: %d, %d, %d", area.max_extents.X, area.max_extents.Y, area.max_extents.Z);
    ImGui::Text(buff, "%s");

    snprintf(buffer, 256, "Root count: %d", (int)area.roots.size());
    ImGui::Text(buff, "%s");
    
    ImGui::Combo("min lod", &area.lod_indices[0], lod_list, 10);
    ImGui::Combo("max lod", &area.lod_indices[1], lod_list, 10);

    ImGui::SliderInt("Threads", &area.thread_count, 1, 16, "%d");
    
    ImGui::End();
}

void _UI_MAIN::draw_shape()
{
    ImGui::Begin("Shape details");
    
    ImGui::SliderInt("Shape index", &area.shape_index, 0, area.shapes.size() - 1);
    
    NM::Shape &shape = area.shapes[area.shape_index];

    ImGui::DragInt3("Position", &shape.pos.X, 16, -10000, 10000);
    ImGui::DragInt3("Size", &shape.size.X, 16, 1024, 999999);
    ImGui::DragFloat("Min range", &shape.min_range, 0.01f, 0.0f, 1.0f);
    ImGui::DragFloat("Max range", &shape.max_range, 0.01f, 0.0f, 1.0f);
    ImGui::Checkbox("Block add", &shape.block_add);

    if (ImGui::Button("Add shape")) {
        area.shapes.push_back(shape);
    }
    ImGui::SameLine();

    if (ImGui::Button("Remove shape")) {
        area.shapes.erase(area.shapes.begin() + area.shape_index);
        if (area.shape_index >= area.shapes.size()) {
            area.shape_index = area.shapes.size() - 1;
        }
    }

    ImGui::End();
}

void _UI_MAIN::draw_noise()
{
    ImGui::Begin("Noise editor");

    // Buttons

    if (ImGui::Button("Noise +"))
    {
        noise.push_back(NM::Noise());
    }

    if (noise.size()) 
    {
        ImGui::SameLine();

        if (ImGui::Button("Delete"))
        {
            noise.pop_back();
        }
    }
    
    if (noise.size() < 1)
    {
        ImGui::End();
        return;
    }

    if (noise.size() > 1)
    {
        ImGui::SameLine();
        
        if (ImGui::Button("^"))
        {
            std::swap(noise[noise.size() - 1], noise[noise.size() - 2]);
        }
        
        ImGui::SameLine();
        
        if (ImGui::Button("v"))
        {
            std::swap(noise[noise.size() - 1], noise[noise.size() - 2]);
        }

    }

    ImGui::SliderInt("index", &noise_index, 0, noise.size() - 1);

    if (noise_index == -1) noise_index = 0;

    else if (noise_index >= noise.size()) noise_index = noise.size() - 1;

    // continue

    NM::Noise *n = &noise[noise_index];

    // position

    ImGui::DragFloat3("offset", &n->offset.x, 0.1f, -1000.0f, 1000.0f);
    ImGui::DragFloat3("scale", &n->scale.x, 0.1f, 0.1f, 10.0f);
    
    // seed

    ImGui::DragInt("seed", &n->seed, 1, 0, 999999);
    ImGui::SameLine();
    if (ImGui::Button(" ? ")) {
        n->seed = rand() % 999999;
    }

    // frequency

    ImGui::DragFloat("frequency", &n->freq, 0.01f, 0.0f, 10.0f);

    // noise type

    ImGui::Combo("noise", &n->noise_type_index, noise_type_list, 5);

    // rotation type

    ImGui::Combo("rotation", &n->rotation_type_index, rotation_type_list, 3);

    // fractal type
    
    ImGui::Combo("fractal", &n->fractal_type_index, fractal_type_list, 5);

    // octaves

    ImGui::SliderInt("octaves", &n->octaves, 1, 10);

    // lacunarity

    ImGui::DragFloat("lacunarity", &n->lacunarity, 0.01f, 0, 4);

    // gain

    ImGui::DragFloat("gain", &n->gain, 0.01f, 0, 4);
    
    // weighted strength

    ImGui::DragFloat("wstrength", &n->weighted_strength, 0.01f, 0, 1);
    
    // ping pong strength

    ImGui::DragFloat("pstrength", &n->ping_pong_strength, 0.01f, 0, 1);

    // cell distance function
    
    ImGui::Combo("cell dist", &n->cell_distance_index, cell_distance_list, 4);

    // cell return type
    
    ImGui::Combo("return", &n->cell_return_index, cell_return_list, 4);

    // cell jitter
    
    ImGui::DragFloat("jitter", &n->cell_jitter, 0.01f, 0, 1);

    // domain warp type
    
    ImGui::Combo("dwarp", &n->domain_warp_type_index, domain_warp_type_list, 3);

    // domain warp amp

    ImGui::DragFloat("dwarp amp", &n->domain_warp_amp, 0.01f, 0, 1);

    // noise flag

    ImGui::Checkbox("show noise", &show_noise_image_flag);

    ImGui::End();
}

void _UI_MAIN::set_noise(int i)
{
    NM::Noise *n = &noise[i];
    n->noise.SetSeed(n->seed);
    n->noise.SetFrequency(n->freq);
    n->noise.SetNoiseType(noise_type_values[n->noise_type_index]);
    n->noise.SetRotationType3D(rotation_type_values[n->rotation_type_index]);
    n->noise.SetFractalType(fractal_type_values[n->fractal_type_index]);
    n->noise.SetFractalOctaves(n->octaves);
    n->noise.SetFractalLacunarity(n->lacunarity);
    n->noise.SetFractalGain(n->gain);
    n->noise.SetFractalWeightedStrength(n->weighted_strength);
    n->noise.SetFractalPingPongStrength(n->ping_pong_strength);
    n->noise.SetCellularDistanceFunction(cell_distance_values[n->cell_distance_index]);
    n->noise.SetCellularReturnType(cell_return_values[n->cell_return_index]);
    n->noise.SetCellularJitter(n->cell_jitter);
    n->noise.SetDomainWarpType(domain_warp_type_values[n->domain_warp_type_index]);
    n->noise.SetDomainWarpAmp(n->domain_warp_amp);
}*/