#include "map.hpp"
#include "rlImGui.h"
#include <imgui.h>
#include <iostream>
#include <raylib.h>
#include <raymath.h>
#include <thread>

namespace WL {

void RLGame::write_maps_to_file(const char *filename) 
{
    std::ofstream file(filename, std::ios::binary);
    if (!file) return;

    try 
    {
        int map_count = maps.size();
        write_i32(file, map_count);

        for (int map = 0; map < map_count; map++) 
        {
            _write_noise_to_file(file, maps[map].noise[0]);
            _write_noise_to_file(file, maps[map].noise[1]);
            _write_map_details(file, map);
        }

        file.close();
    }
    catch (const std::exception& e) 
    {
        file.close();
        return;
    }
}

void RLGame::_write_noise_to_file(std::ofstream &file, const FastNoiseLite &noise) {
    write_i32(file, noise.mSeed);
    write_f32(file, noise.mFrequency);
    write_i32(file, noise.mNoiseType);
    write_i32(file, noise.mRotationType3D);
    write_i32(file, noise.mTransformType3D);
    write_i32(file, noise.mFractalType);
    write_i32(file, noise.mOctaves);
    write_f32(file, noise.mLacunarity);
    write_f32(file, noise.mGain);
    write_f32(file, noise.mWeightedStrength);
    write_f32(file, noise.mPingPongStrength);
    write_f32(file, noise.mFractalBounding);
    write_i32(file, noise.mCellularDistanceFunction);
    write_i32(file, noise.mCellularReturnType);
    write_f32(file, noise.mCellularJitterModifier);
    write_i32(file, noise.mDomainWarpType);
    write_i32(file, noise.mWarpTransformType3D);
    write_f32(file, noise.mDomainWarpAmp);
}

void RLGame::_write_map_details(std::ofstream &file, int map_index) {
    write_f32(file, maps[map_index].noise_offset[0].x);
    write_f32(file, maps[map_index].noise_offset[0].y);
    write_f32(file, maps[map_index].noise_offset[0].z);
    write_f32(file, maps[map_index].noise_offset[1].x);
    write_f32(file, maps[map_index].noise_offset[1].y);
    write_f32(file, maps[map_index].noise_offset[1].z);
    write_f32(file, maps[map_index].noise_range[0].min);
    write_f32(file, maps[map_index].noise_range[0].max);
    write_f32(file, maps[map_index].noise_range[1].min);
    write_f32(file, maps[map_index].noise_range[1].max);
    write_string(file, maps[map_index].name);
}

void RLGame::read_file_to_maps(const char *filename) {
    std::ifstream file(filename, std::ios::binary);
    if (!file) return;
    
    try 
    {
        int map_count = read_i32(file);
        maps.resize(map_count);
        for (int map = 0; map < map_count; map++) 
        {
            _read_noise_from_file(file, maps[map].noise[0]); // add blocks
            _read_noise_from_file(file, maps[map].noise[1]); // remove blocks
            _read_map_details(file, map);
        }
        file.close();
        current_map = 0;
    }
    catch (const std::exception& e) 
    {
        file.close();
    }
}

void RLGame::_read_noise_from_file(std::ifstream &file, FastNoiseLite &noise) {
    noise.mSeed = read_i32(file);
    noise.mFrequency = read_f32(file);
    noise.mNoiseType = (FastNoiseLite::NoiseType)read_i32(file);
    noise.mRotationType3D = (FastNoiseLite::RotationType3D)read_i32(file);
    noise.mTransformType3D = (FastNoiseLite::TransformType3D)read_i32(file);
    noise.mFractalType = (FastNoiseLite::FractalType)read_i32(file);
    noise.mOctaves = read_i32(file);
    noise.mLacunarity = read_f32(file);
    noise.mGain = read_f32(file);
    noise.mWeightedStrength = read_f32(file);
    noise.mPingPongStrength = read_f32(file);
    noise.mFractalBounding = read_f32(file);
    noise.mCellularDistanceFunction = (FastNoiseLite::CellularDistanceFunction)read_i32(file);
    noise.mCellularReturnType = (FastNoiseLite::CellularReturnType)read_i32(file);
    noise.mCellularJitterModifier = read_f32(file);
    noise.mDomainWarpType = (FastNoiseLite::DomainWarpType)read_i32(file);
    noise.mWarpTransformType3D = (FastNoiseLite::TransformType3D)read_i32(file);
    noise.mDomainWarpAmp = read_f32(file);
}

void RLGame::_read_map_details(std::ifstream &file, int map_index) {
    maps[map_index].noise_offset[0].x = read_f32(file);
    maps[map_index].noise_offset[0].y = read_f32(file);
    maps[map_index].noise_offset[0].z = read_f32(file);
    maps[map_index].noise_offset[1].x = read_f32(file);
    maps[map_index].noise_offset[1].y = read_f32(file);
    maps[map_index].noise_offset[1].z = read_f32(file);
    maps[map_index].noise_range[0].min = read_f32(file);
    maps[map_index].noise_range[0].max = read_f32(file);
    maps[map_index].noise_range[1].min = read_f32(file);
    maps[map_index].noise_range[1].max = read_f32(file);
    read_string(file, maps[map_index].name, 256);
}

ChunkBits* RLGame::get_chunk() {
    std::lock_guard<std::mutex> lock(chunks_mutex);

    if (chunks_free.empty()) {
        ChunkBits *chunk = new ChunkBits();
        chunks_used.push_back(chunk);
        return chunk;
    }

    ChunkBits *chunk = chunks_free.back();
    chunks_free.pop_back();
    return chunk;
}

void RLGame::put_chunk(ChunkBits* chunk) {
    std::lock_guard<std::mutex> lock(chunks_mutex);
    chunks_free.push_back(chunk);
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
    style.ItemSpacing = ImVec2(8.0f, 8.0f);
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

    material_default = LoadMaterialDefault();
    material_default.maps[MATERIAL_MAP_DIFFUSE].color = { 255, 0, 0, 255 };

    test_mesh = GenMeshCylinder(8.0f, 4.0f, 16);
}

RLGame::~RLGame() {
    // unload other stuff here

    nodes.clear(); // cleanup done in destructors

    rlImGuiShutdown();
    CloseWindow();
}

int RLGame::_get_thread_list_left() {
    mutex.lock();
    int count = nodes_chunks.size();
    count += nodes_faces.size();
    mutex.unlock();
    return count;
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
        DrawLine3D({0, 0, -64}, {0, 64, 0}, WHITE);

        draw_active_meshes();

        // TODO test default material
        DrawMesh(test_mesh, material_default, MatrixIdentity());
        DrawMesh(test_mesh, material_default, MatrixTranslate(16, 0, 0));
        DrawMesh(test_mesh, material_default, MatrixTranslate(-16, 0, 0));


        EndMode3D();

        // right mouse button
        //if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT))
            UpdateCamera(&camera, CAMERA_ORBITAL);

        _draw_ui();

        if (edit) {
            //maps[current_map].build_nodes(&camera);
        }

        EndDrawing();
    }

    return exit;
}

void RLGame::draw_active_meshes() 
{
    mesh_count = 0;
    triangle_count = 0;

    for (OctNode &node : nodes) 
    {
        if (node.m.uploaded) 
        {
            DrawMesh(*node.m.mesh, material_default, node.m.transform_matrix);
            mesh_count++;
            triangle_count += node.m.mesh->triangleCount;
        }
    }
}

void RLGame::_draw_ui() {
    rlImGuiBegin();
    ImGui::PushFont(NULL, ImGui::GetStyle().FontSizeBase * ui_zoom);

    edit = false;
    _draw_main_ui();
    if (current_map >= 0 && current_map < maps.size()) {
        _draw_map_ui();
        _draw_noise_ui();
    }
    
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
    
    if (ImGui::SliderInt("##", &ui_fps, 0, 144)) 
        SetTargetFPS(ui_fps);
    ImGui::SameLine();
    ImGui::Text("FPS: %d", GetFPS());
    
    ImGui::SliderInt("Threads", &ui_threads, 1, 32);
    //ImGui::SameLine();
    if (ImGui::Button("Load")) {
        read_file_to_maps(map_file);
    }
    ImGui::SameLine();
    if (ImGui::Button("Save")) {
        write_maps_to_file(map_file);
    }
    if (ImGui::Button(" + ")) { // add a new map to the list
        maps.emplace_back();
        current_map = maps.size() - 1;
    }
    if (maps.size() > 0) {
        ImGui::SameLine();
        if (ImGui::Button(" - ")) { // remove map from list
            maps.erase(maps.begin() + current_map);
            if (current_map >= maps.size()) {
                current_map = maps.size() - 1;
            }
        }
        ImGui::SliderInt("Map", &current_map, 0, (int)maps.size() - 1);
    }
    
    
    ImGui::End();
}

void RLGame::_draw_map_ui() {
    int list_count = _get_thread_list_left();

    if (list_count == 0 && threads.size() > 0) {
        for (auto& thread : threads) {
            thread.join();
            //thread.detach();
        }
        threads.clear();
    }

    ImGui::Begin("Map");
    ImGui::InputText("Name", maps[current_map].name, 255);

    ImGui::Checkbox("Use extra noise", &maps[current_map].noise_use_extra);
    ImGui::SliderInt(noise_edit_index ? "- blocks" : "+ blocks", &noise_edit_index, 0, maps[current_map].noise_use_extra ? 1 : 0);
    edit |= ImGui::SliderInt("Bias", &noise_bias, 0, 512);
    edit |= ImGui::SliderFloat2("Range", &maps[current_map].noise_range[noise_edit_index].min, 0.01f, 1.0f);
    if (ImGui::Button("Generate")) {
        if (list_count == 0) {
            build_nodes(&camera);
        }
    }
    
    ImGui::Text("chunks %d/%d", list_count, (int)nodes.size());
    ImGui::Text("min {%d, %d, %d}", pos_min.x, pos_min.y, pos_min.z);
    ImGui::Text("max {%d, %d, %d}", pos_max.x, pos_max.y, pos_max.z);

    ImGui::Text("chunks %dx%dx%d = %d", 
        (pos_max.x - pos_min.x) / lod_max,
        (pos_max.y - pos_min.y) / lod_max,
        (pos_max.z - pos_min.z) / lod_max,
        (pos_max.x - pos_min.x) / lod_max * (pos_max.y - pos_min.y) / lod_max * (pos_max.z - pos_min.z) / lod_max);
    
    uint64_t total_blocks = nodes_total_block_count.load();
    int total_faces = face_count.load();
    ImGui::Text("drawn %d meshes, faces %d (+ %d threads)\nTotal blocks %lu", mesh_count, total_faces, threads_active.load(), total_blocks);
    ImGui::Text("Triangle count: %d", triangle_count);

    ImGui::End();
}

void RLGame::_draw_noise_ui() {
    ImGui::Begin("Noise settings");
    edit |= ImGui::SliderInt("Seed", &maps[current_map].noise[noise_edit_index].mSeed, 0, 6553600);
    edit |= ImGui::SliderFloat3("Offset", &maps[current_map].noise_offset[noise_edit_index].x, -1000.0f, 1000.0f);
    edit |= ImGui::Combo("Noise", (int*)&maps[current_map].noise[noise_edit_index].mNoiseType, type_names.NoiseTypeNames, 6);
    edit |= ImGui::Combo("Rotation", (int*)&maps[current_map].noise[noise_edit_index].mRotationType3D, type_names.RotationType3DNames, 3);
    edit |= ImGui::Combo("Fractal", (int*)&maps[current_map].noise[noise_edit_index].mFractalType, type_names.FractalTypeNames, 5);
    edit |= ImGui::SliderInt("Octaves", &maps[current_map].noise[noise_edit_index].mOctaves, 1, 16);
    edit |= ImGui::SliderFloat("Frequency", &maps[current_map].noise[noise_edit_index].mFrequency, 0.01f, 4.0f);
    edit |= ImGui::SliderFloat("Lacunarity", &maps[current_map].noise[noise_edit_index].mLacunarity, 0.01f, 10.0f);
    edit |= ImGui::SliderFloat("Gain", &maps[current_map].noise[noise_edit_index].mGain, 0.01f, 1.0f);
    edit |= ImGui::SliderFloat("Weight", &maps[current_map].noise[noise_edit_index].mWeightedStrength, 0.0f, 2.0f);
    if (maps[current_map].noise[noise_edit_index].mFractalType == FastNoiseLite::FractalType_PingPong) {
        edit |= ImGui::SliderFloat("PingPong", &maps[current_map].noise[noise_edit_index].mPingPongStrength, 0.0f, 4.0f);
    }
    if (maps[current_map].noise[noise_edit_index].mNoiseType == FastNoiseLite::NoiseType_Cellular) {
        edit |= ImGui::Combo("Distance", (int*)&maps[current_map].noise[noise_edit_index].mCellularDistanceFunction, type_names.CellularDistanceFunctionNames, 4);
        edit |= ImGui::Combo("Return", (int*)&maps[current_map].noise[noise_edit_index].mCellularReturnType, type_names.CellularReturnTypeNames, 7);
        edit |= ImGui::Combo("Domain", (int*)&maps[current_map].noise[noise_edit_index].mDomainWarpType, type_names.DomainWarpTypeNames, 4);
        edit |= ImGui::SliderFloat("Amplitude", &maps[current_map].noise[noise_edit_index].mDomainWarpAmp, 0.0f, 10.0f);
        edit |= ImGui::SliderFloat("Jitter", &maps[current_map].noise[noise_edit_index].mCellularJitterModifier, 0.0f, 2.0f);
    }
    ImGui::End();
}

bool RLGame::get_block(int x, int y, int z) 
{
    for (OctNode &node : nodes) 
    {
        if (node.lod == lod_min && 
            x >= node.pos.x && x < node.pos.x + lod_max &&
            y >= node.pos.y && y < node.pos.y + lod_max &&
            z >= node.pos.z && z < node.pos.z + lod_max) 
        {
            // TODO now this bit needs fixing...
            for (auto &child : node.children) {
                if (child.lod == lod_min && 
                    x >= child.pos.x && x < child.pos.x + lod_max &&
                    y >= child.pos.y && y < child.pos.y + lod_max &&
                    z >= child.pos.z && z < child.pos.z + lod_max) 
                {
                    return child.blocks; // true if full, false for empty
                }
            }
        }
    }
    
    return false;
}

void RLGame::build_nodes(Camera3D *camera) {
    nodes.clear();

    Vector3I campos;
    campos.x = (int)(camera->position.x / lod_max) * lod_max;
    campos.y = (int)(camera->position.y / lod_max) * lod_max;
    campos.z = (int)(camera->position.z / lod_max) * lod_max;

    position.x = campos.x;
    position.y = campos.y;
    position.z = campos.z;

    pos_min.x = position.x - lod_max * lod_distance_step;
    pos_min.y = position.y - lod_max * lod_distance_step;
    pos_min.z = position.z - lod_max * lod_distance_step;

    pos_max.x = position.x + lod_max * lod_distance_step;
    pos_max.y = position.y + lod_max * lod_distance_step;
    pos_max.z = position.z + lod_max * lod_distance_step;

    for (int node_z = pos_min.z; node_z <= pos_max.z; node_z += lod_max) 
    {
        for (int node_y = pos_min.y; node_y <= pos_max.y; node_y += lod_max) 
        {
            for (int node_x = pos_min.x; node_x <= pos_max.x; node_x += lod_max) 
            {
                OctNode &node = nodes.emplace_back(); // all nodes start at max lod 

                node.pos = {
                    node_x, 
                    node_y, 
                    node_z
                };

                node.lod = lod_max;
                node.chunk = nullptr;

                node.blocks = 0;
            }
        }
    }

    for (OctNode &node : nodes) nodes_chunks.push_back(&node);

    // activate background threads to process nodes

    nodes_total_block_count.store(0);

    threads_state.store(1);
    threads_active.store(0);

    for (int i = 0; i < ui_threads; i++) {
        auto &thread = threads.emplace_back(process_nodes_thread, this);
    }
}

void RLGame::process_nodes_thread(RLGame *game) 
{
    game->threads_active.fetch_add(1);
    OctNode *node = nullptr;
    game->mutex.lock();
    
    while (game->nodes_chunks.size() > 0) 
    {
        int state = game->threads_state.load();

        node = game->nodes_chunks.back();
        game->nodes_chunks.pop_back();
        
        game->mutex.unlock();

        uint64_t blocks = game->process_node_in_background(game, node);
        game->nodes_total_block_count.fetch_add(blocks);

        game->mutex.lock();
        game->nodes_faces.push_back(node);

        if (state == 1 && game->nodes_chunks.empty())
        {
            game->threads_state.store(2);
        }
    }

    // TODO: fix the bug here... (hmm I've got an idea)
    while (game->threads_state < 2) 
    {
        game->mutex.unlock();
        //std::this_thread::sleep_for(std::chrono::milliseconds(1));
        std::this_thread::yield();
        game->mutex.lock();
    }

    std::cout << "Thread face lists left: " << game->nodes_faces.size() << std::endl;
    // generate face data
    node->m.vertices.clear();
    node->m.normals.clear();
    node->m.uvs.clear();
    node->m.indices.clear();

    while (game->nodes_faces.size() > 0)
    {
        node = game->nodes_faces.back();
        game->nodes_faces.pop_back();
        
        game->mutex.unlock();
        game->generate_face_data(game, node);

        node->m.upload();
        
        //std::this_thread::sleep_for(std::chrono::milliseconds(1));
        game->mutex.lock();
    }
    
    game->mutex.unlock();
    game->threads_active.fetch_sub(1);
}

void RLGame::generate_face_data(RLGame *game, OctNode *node) 
{
    int x_off = node->pos.x;
    int y_off = node->pos.y;
    int z_off = node->pos.z;
    

    int blocks_processed = 0;

    for (int z = 0; z < game->lod_min; z++) 
    {
        for (int y = 0; y < game->lod_min; y++) 
        {
            for (int x = 0; x < game->lod_min; x++) 
            {
                uint8_t block = game->get_block(x + x_off, y + y_off, z + z_off) & 128;

                if (block) 
                {
                    bool left   = game->get_block(x + x_off - 1, y + y_off,     z + z_off);
                    bool right  = game->get_block(x + x_off + 1, y + y_off,     z + z_off);
                    bool front  = game->get_block(x + x_off,     y + y_off - 1, z + z_off);
                    bool back   = game->get_block(x + x_off,     y + y_off + 1, z + z_off);
                    bool top    = game->get_block(x + x_off,     y + y_off,     z + z_off - 1);
                    bool bottom = game->get_block(x + x_off,     y + y_off,     z + z_off + 1);
                    
                    block |= (left  << 0) | (right  << 1) | 
                             (top   << 2) | (bottom << 3) | 
                             (front << 4) | (back   << 5);
                    
                    if ((block & 0x3F) == 0x3F) // fully obscured by neighbors
                    {
                        // All faces are hidden, no need to render
                    } 
                    else 
                    {
                        blocks_processed++;
                        // At least one face is visible
                    }
                }
            }
        }
    }

    MeshData &m = node->m;
    m.pos = node->pos;

    //m.transform_matrix = MatrixIdentity();

    m.transform_matrix = MatrixTranslate(
        m.pos.x,
        m.pos.y,
        m.pos.z
    );

    for (int z = 0; z < game->lod_max; z++)
    {
        for (int y = 0; y < game->lod_max; y++)
        {
            for (int x = 0; x < game->lod_max; x++)
            {
                uint8_t block = game->get_block(x + node->pos.x, y + node->pos.y, z + node->pos.z);
                
                if (block & 128) 
                {
                    if ((block & 1) == 0) { m._add_x_face(x + x_off,     y + y_off, z + z_off, true); game->face_count.fetch_add(1); }
                    if ((block & 2) == 0) { m._add_x_face(x + x_off + 1, y + y_off, z + z_off, false); game->face_count.fetch_add(1); }

                    if ((block & 4) == 0) { m._add_y_face(x + x_off,     y + y_off, z + z_off, true); game->face_count.fetch_add(1); }
                    if ((block & 8) == 0) { m._add_y_face(x + x_off,     y + y_off + 1, z + z_off, false); game->face_count.fetch_add(1); }

                    if ((block & 16) == 0) { m._add_z_face(x + x_off,    y + y_off, z + z_off, true); game->face_count.fetch_add(1); }
                    if ((block & 32) == 0) { m._add_z_face(x + x_off,    y + y_off, z + z_off + 1, false); game->face_count.fetch_add(1); }
                }
            }
        }
    }

    // TODO: Now fix this bit...
    /*for (OctNode* node : visible_nodes) 
    {
        int blocks_processed = 0;

        for (int z = 0; z < game->lod_min; z++) 
        {
            for (int y = 0; y < game->lod_min; y++) 
            {
                for (int x = 0; x < game->lod_min; x++) 
                {
                    uint8_t block = node->chunk->data[z][y][x];
                    if (block & 128) 
                    {
                        if ((block & 1) == 0) { _add_x_face(m, x + x_off,     y + y_off, z + z_off, true); game->face_count.fetch_add(1); }
                        if ((block & 2) == 0) { _add_x_face(m, x + x_off + 1, y + y_off, z + z_off, false); game->face_count.fetch_add(1); }

                        if ((block & 4) == 0) { _add_y_face(m, x + x_off,     y + y_off, z + z_off, true); game->face_count.fetch_add(1); }
                        if ((block & 8) == 0) { _add_y_face(m, x + x_off,     y + y_off + 1, z + z_off, false); game->face_count.fetch_add(1); }

                        if ((block & 16) == 0) { _add_z_face(m, x + x_off,    y + y_off, z + z_off, true); game->face_count.fetch_add(1); }
                        if ((block & 32) == 0) { _add_z_face(m, x + x_off,    y + y_off, z + z_off + 1, false); game->face_count.fetch_add(1); }
                        
                        blocks_processed++;
                    }
                }
            }
        }

        //std::cout << "Processed " << blocks_processed << " blocks for node at " << node->pos.x << ", " << node->pos.y << ", " << node->pos.z << std::endl;
    }*/
}

int RLGame::process_node_in_background(RLGame *game, OctNode *node) {
    if (node->lod == game->lod_min) {
        return game->_generate_and_check_node(game, node);
    } else {
        return game->_split_node(game, node); // TODO
    }
}

int RLGame::_split_node(RLGame *game, OctNode *node) 
{
    int half_lod = node->lod >> 1;
    node->blocks = 0;
    for (int z = 0; z < 2; z++) 
    {
        for (int y = 0; y < 2; y++) 
        {
            for (int x = 0; x < 2; x++) 
            {
                OctNode &child = node->children.emplace_back();
                child.pos = {
                    node->pos.x + x * half_lod, 
                    node->pos.y + y * half_lod, 
                    node->pos.z + z * half_lod
                };

                child.lod = half_lod;
                child.chunk = nullptr;

                child.blocks = 0;

                // process child node
                node->blocks += game->process_node_in_background(game, &child);
            }
        }
    }
    return node->blocks; // TODO 
}

int RLGame::_generate_and_check_node(RLGame *game, OctNode *node) {
    // generate node and check if it is empty or full
    // if empty, set node->full_flag = 0
    // if full, set node->full_flag = 1

    node->blocks = 0;
    node->chunk = game->get_chunk();

    for (int z = 0; z < game->lod_min; z++) 
    {
        for (int y = 0; y < game->lod_min; y++) 
        {
            for (int x = 0; x < game->lod_min; x++) 
            {
                // check if block is empty or full
                // if empty, set node->full_flag = 0
                // if full, set node->full_flag = 1
                float x_pos = node->pos.x + x;
                float y_pos = node->pos.y + y;
                float z_pos = node->pos.z + z;

                bool block = false;
                
                float value = game->maps[game->current_map].noise[0].GetNoise(
                    x_pos + game->maps[game->current_map].noise_offset[0].x, 
                    y_pos + game->maps[game->current_map].noise_offset[0].y, 
                    z_pos + game->maps[game->current_map].noise_offset[0].z);

                value = (value + 1.0f) / 2.0f; // normalize to 0-1

                if (value > game->maps[game->current_map].noise_range[0].min && 
                    value < game->maps[game->current_map].noise_range[0].max) 
                {
                    block = true;

                    if (game->maps[game->current_map].noise_use_extra) 
                    {
                        float remove_value = game->maps[game->current_map].noise[1].GetNoise(
                            x_pos + game->maps[game->current_map].noise_offset[1].x, 
                            y_pos + game->maps[game->current_map].noise_offset[1].y, 
                            z_pos + game->maps[game->current_map].noise_offset[1].z);

                        remove_value = (remove_value + 1.0f) / 2.0f; // normalize to 0-1

                        if (remove_value > game->maps[game->current_map].noise_range[1].min && 
                            remove_value < game->maps[game->current_map].noise_range[1].max) 
                        {
                            block = false;
                        }
                    }

                    if (block) {
                        node->chunk->data[z & 7][y & 7][x & 7] = 0x80; // bit 7 set
                        node->blocks++;
                    }
                }
            }
        }
    }

    int lod = game->lod_min * game->lod_min * game->lod_min;

    if (node->blocks < game->noise_bias) 
    {
        node->blocks = 0;
        game->put_chunk(node->chunk);
        node->chunk = nullptr;
    } 
    else if (node->blocks >= lod - game->noise_bias) 
    {
        node->blocks = lod;
        game->put_chunk(node->chunk);
        node->chunk = nullptr;
    }

    return node->blocks;
}

}
