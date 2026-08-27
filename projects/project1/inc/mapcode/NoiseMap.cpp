#include "NoiseMap.hpp"

#include <imgui.h>
#include <thread>
#include "rlImGui.h"

void NoiseMapEditor::thread_manager() {
    if (thread_status == 0) return;

    if (threads.size() && dirty_chunks.empty())
    {
        stop_threads();

        NoiseMapShape &shape = shapes[ui.shape_index];
        shape.blocks = 0;
        for (NoiseMapChunkData &chunk : shape.chunks)
        {
            shape.blocks += chunk.blocks();
            if (chunk.data.empty())
            {
                shape.empty += !chunk.full ? 1 : 0;
                shape.full += chunk.full ? 1 : 0;
            }
        }
    }

    thread_status = 0;
}
void NoiseMapEditor::start_threads_generate_cache() {
    if (thread_status != 0) return;

    if (shapes.empty()) return;

    stop_threads();

    for (int i = 0; i < thread_count; i++) 
    {
        thread_chunks_debug.push_back({0, 0, 0});
        threads.emplace_back(&NoiseMapEditor::thread_process_dirty_chunks, this, i);
    }

    thread_status = 1; // busy stage 1
}
void NoiseMapEditor::stop_threads() {
    if (threads.size()) 
    {
        for (std::thread &thread : threads) 
        {
            if (thread.joinable()) thread.join();
        }
    }

    threads.clear();
    thread_chunks_debug.clear();

    thread_status = 0; // back to idle
}
void NoiseMapEditor::thread_process_dirty_chunks(int index) {
    bool busy = true;

    do {
        chunks_mutex.lock();
        
        if (dirty_chunks.size()) 
        {
            thread_chunks_debug[index] = dirty_chunks.back();
            dirty_chunks.pop_back();

            //std::cout << "Thread " << index << " processing chunk " << 
            //thread_chunks_debug[index].x << "," << thread_chunks_debug[index].y << 
            //"," << thread_chunks_debug[index].z << std::endl << std::flush;
            
            chunks_mutex.unlock();

            _process_chunk(thread_chunks_debug[index]);

            // TODO process the face cache for the chunk
        }
        else 
        {
            chunks_mutex.unlock();

            busy = false;
            thread_chunks_debug[index] = {0, 0, 0};
        }
    } while (busy);
}
void NoiseMapEditor::_process_chunk(NoiseMapChunkDirty &chunk) {
    NoiseMapChunkData *map_chunk = &chunk.shape->chunks[chunk.i];
    std::vector<unsigned char> &data = map_chunk->data;
    data.resize((lod.min * lod.min * lod.min) >> 3);

    int px = chunk.x * lod.min - ((max.x - min.x) >> 1);
    int py = chunk.y * lod.min - ((max.y - min.y) >> 1);
    int pz = chunk.z * lod.min - ((max.z - min.z) >> 1);

    int i = 0;

    int bc = 0; // block count

    for (int z = 0; z < lod.min; z++)
    {
        for (int y = 0; y < lod.min; y++)
        {
            for (int x = 0; x < lod.min; x += 8)
            {
                data[i] = 0;

                for (int b = 0; b < 8; b++)
                {
                    float xp = x + px + b;
                    float yp = y + py;
                    float zp = z + pz;
                    
                    float v = chunk.shape->noise.GetNoise(xp, yp, zp);
                    v = (v + 1.0f) / 2.0f;

                    if (v > chunk.shape->range.min && v < chunk.shape->range.max)
                    {
                        data[i] |= 128 >> b;
                        bc++;
                    }
                }
                i++;
            }
        }
    }

    if (bc <= chunk.shape->filter)
    {
        data.clear();
        map_chunk->full = false;
    }
    else if (bc >= (lod.min * lod.min * lod.min) - chunk.shape->filter)
    {
        data.clear();
        map_chunk->full = true;
    }
}
void NoiseMapEditor::update_cache() {
    if (shapes.empty()) return;

    // Calculate min and max coordinates from all shapes
    min = {0, 0, 0};
    max = {0, 0, 0};
    
    // Find min and max across all shapes
    for (const NoiseMapShape& shape : shapes)
    {
        min.x = std::min(min.x, shape.pos.x - (shape.size.x >> 1));
        min.y = std::min(min.y, shape.pos.y - (shape.size.y >> 1));
        min.z = std::min(min.z, shape.pos.z - (shape.size.z >> 1));
        
        max.x = std::max(max.x, shape.pos.x + (shape.size.x >> 1));
        max.y = std::max(max.y, shape.pos.y + (shape.size.y >> 1));
        max.z = std::max(max.z, shape.pos.z + (shape.size.z >> 1));
    }

    // align min and max to lod.min (default 32)

    min.x = (min.x - lod.min) / lod.min * lod.min;
    min.y = (min.y - lod.min) / lod.min * lod.min;
    min.z = (min.z - lod.min) / lod.min * lod.min;
    
    max.x = (max.x + lod.min) / lod.min * lod.min;
    max.y = (max.y + lod.min) / lod.min * lod.min;
    max.z = (max.z + lod.min) / lod.min * lod.min;

    //create the dirty chunks queue ready for thread processing

    chunk_size.x = (max.x - min.x) / lod.min;
    chunk_size.y = (max.y - min.y) / lod.min;
    chunk_size.z = (max.z - min.z) / lod.min;
    
    // For each chunk in the volume, add it to the queue
    // This will be processed by worker threads to generate mesh data

    dirty_chunks.reserve(chunk_size.x * chunk_size.y * chunk_size.z);
    int i = 0;

    for (int z = 0; z < chunk_size.z; z++)
    {
        for (int y = 0; y < chunk_size.y; y++)
        {
            for (int x = 0; x < chunk_size.x; x++)
            {
                dirty_chunks.push_back(
                    {x,y,z,i,
                    &shapes[ui.shape_index]} );
                i++;
            }
        }
    }

    shapes[ui.shape_index].chunks.clear();
    shapes[ui.shape_index].chunks.resize(chunk_size.x * chunk_size.y * chunk_size.z);

    //start_threads();
}
NoiseMapEditor::NoiseMapEditor() {
    ui.window.Init(1280,800,"NoiseMap Editor");
    ui.window.SetTargetFPS(ui.fps);
    ui.window.SetState(FLAG_WINDOW_RESIZABLE | FLAG_WINDOW_MAXIMIZED | FLAG_MSAA_4X_HINT | FLAG_WINDOW_HIGHDPI);
    
    rlImGuiSetup(true);

    ui.image = RImage::Cellular(256, 256, 8);
    ui.texture = RTexture(ui.image);
}
NoiseMapEditor::~NoiseMapEditor() {
    ui.texture.Unload();
    ui.image.Unload();

    rlImGuiShutdown();
    ui.window.Close();
}
bool NoiseMapEditor::run()  {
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
                ::DrawCubeWiresV(pos, size, GREEN);
                ::DrawCubeV(pos, size, {0, 200, 0, 16});
            }
        }

        ui.camera.Update(CAMERA_ORBITAL);
        ui.camera.EndMode();

        // Draw ImGui first to test render state
        draw_ui();

        ui.window.EndDrawing();

        thread_manager(); // handle background tasks
    }
    
    return exit;
}
void NoiseMapEditor::draw_ui_main() {
    ImGui::Begin("Noise Map Editor");

    ImGui::DragFloat("Zoom", &ui.zoom, 0.1f, 0.5f, 3.0f);

    ImGui::Text("FPS: %d", GetFPS());
    if (ImGui::DragInt("FPS Cap", &ui.fps, 1, 0, 120)) 
        SetTargetFPS(ui.fps);

    if (ImGui::DragInt("Camera", &ui.camera_distance))
    {
        // move camera using target and sitance
        raylib::Camera3D *cam = &ui.camera;
        Vector3 cam_normal = Vector3Normalize(Vector3Subtract(cam->position, cam->target)); // TODO: wrong direction?
        Vector3 new_dist = Vector3Scale(cam_normal, ui.camera_distance);
        cam->position = Vector3Add(cam->target, new_dist);
    }

    ImGui::End();
}
void NoiseMapEditor::draw_ui_shapes() {
    ImGui::Begin("Map shapes");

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
        if (ImGui::Button("Load shapes")) {}
        ImGui::SameLine();
        if (ImGui::Button("Save shapes")) {}
        
        ImGui::SliderInt("index", &ui.shape_index, 0, shapes.size() - 1);
        ImGui::DragInt3("pos", &shapes[ui.shape_index].pos.x, 8, -10000, 10000);
        ImGui::DragInt3("size", &shapes[ui.shape_index].size.x, 8, -10000, 10000);
        update |= ImGui::DragFloat2("range", &shapes[ui.shape_index].range.min, 0.01f, 0.0f, 1.0f);
        ImGui::DragInt("filter", &shapes[ui.shape_index].filter, 1, 0, 4096);
        ImGui::Checkbox("add", &shapes[ui.shape_index].block_add);
        
        ImGui::SameLine();
        ImGui::Checkbox("debug", &ui.view_debug);

        int chunk_count = (int)shapes[ui.shape_index].chunks.size();
        int chunk_empty = shapes[ui.shape_index].empty;
        int chunk_full = shapes[ui.shape_index].full;
        int chunk_used = chunk_count - chunk_empty - chunk_used;
        ImGui::Text("Blocks: %d", shapes[ui.shape_index].blocks);
        ImGui::Text("Empty: %d", chunk_empty);
        ImGui::Text("Full: %d", chunk_full);
        ImGui::Text("Chunks: %d", chunk_used);

        ImGui::End();
        draw_ui_noise(update);
    } else {
        ImGui::Text("No shapes");
        ImGui::End();
    }
}
void NoiseMapEditor::draw_ui_noise(bool update) {
    ImGui::Begin("Noise Settings");
    
    update |= ImGui::DragInt("Seed", &shapes[ui.shape_index].noise.mSeed, 1, 0, 10000);
    ImGui::SameLine();
    if (ImGui::Button("?"))
    {
        shapes[ui.shape_index].noise.mSeed = rand() % 10000;
    }

    update |= ImGui::DragFloat3("Offset", &shapes[ui.shape_index].offset.x);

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

    update |= ImGui::DragFloat("frequency", &shapes[ui.shape_index].noise.mFrequency, 0.002f, 0.001f, 2.0f);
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

    ImGui::Checkbox("show", &ui.view_noise);
    ImGui::SameLine();
    update |= ImGui::Checkbox("range", &ui.view_range);

    ImGui::End();

    draw_ui_preview(update);
}
void NoiseMapEditor::draw_ui_preview(bool update) {
    if (update) ui.view_update = true;
    
    if (ui.view_noise)
    {
        ImGui::Begin("Noise Preview");

        if (ui.view_update)
        {
            // Update image and texture with new noise (cheap I know, but ...)
            for (int w = 0; w < 256; w++)
            {
                for (int h = 0; h < 256; h++)
                {
                    float v = shapes[ui.shape_index].noise.GetNoise(
                        (float)w - 128.0f + shapes[ui.shape_index].offset.x, 
                        (float)h - 128.0f + shapes[ui.shape_index].offset.y, 
                        shapes[ui.shape_index].offset.z);

                    v = (v + 1.0f) * 0.5f; // Normalize to 0-1
                    v = Clamp(v, 0.0f, 1.0f);

                    if (ui.view_range)
                    {
                        if (v > shapes[ui.shape_index].range.min && 
                            v < shapes[ui.shape_index].range.max)
                        {
                            ui.image.DrawPixel(w, h, WHITE);
                        }
                        else
                        {
                            ui.image.DrawPixel(w, h, BLACK);
                        }
                    }
                    else
                    {
                        unsigned char c = (unsigned char)(v * 255.0f);
                        ui.image.DrawPixel(w, h, {c, c, c, 255});
                    }
                }
            }
            ui.image.DrawLine({128, 0}, {128, 255}, BLUE);
            ui.image.DrawLine({0, 128}, {256, 128}, RED);

            UpdateTexture(ui.texture, ui.image.GetData());
            
            ui.view_update = false;
        }
        ImGui::Image(ui.texture.id, {256, 256});
        
        ImGui::End();
    }
}
void NoiseMapEditor::draw_ui_cache() {
    ImGui::Begin("Cache");

    ImGui::Text("Bytes: %d", lod.min * lod.min * lod.min / 8);
    ImGui::DragInt2("Lod", &lod.min, 8, 8, 2048);

    if (ImGui::Button("Update cache"))
    {
        update_cache();
    }
    ImGui::SameLine();
    if (ImGui::Button("Generate"))
    {
        start_threads_generate_cache();
    }
    ImGui::SliderInt("threads", &thread_count, 1, thread_count_max);

    ImGui::Text("Dirty chunks: %d", (int)dirty_chunks.size());
    ImGui::Text("min: %d,%d,%d", min.x, min.y, min.z);
    ImGui::Text("max: %d,%d,%d", max.x, max.y, max.z);

    ImGui::Text("chunk_size: %d,%d,%d", chunk_size.x, chunk_size.y, chunk_size.z);
    ImGui::Text("Total chunk: %d", chunk_size.x * chunk_size.y * chunk_size.z);
    ImGui::Text("Mb: %d", (chunk_size.x * chunk_size.y * chunk_size.z * lod.min * lod.min * lod.min / 8) / 1024 / 1024);

    // here check for all threads finished and clean up
    // TODO: going in a function of its own

    /*if (threads.size() && dirty_chunks.empty())
    {
        stop_threads();

        NoiseMapShape &shape = shapes[ui.shape_index];
        shape.blocks = 0;
        for (NoiseMapChunkData &chunk : shape.chunks)
        {
            shape.blocks += chunk.blocks();
            if (chunk.data.empty())
            {
                shape.empty += !chunk.full ? 1 : 0;
                shape.full += chunk.full ? 1 : 0;
            }
        }
    }*/

    ImGui::End();
}
void NoiseMapEditor::draw_ui()  {
    rlImGuiBegin();
    //ImGui::PushFont(NULL, ImGui::GetStyle().FontSizeBase * ui.zoom);

    draw_ui_main();
    draw_ui_shapes();
    draw_ui_cache();
    
    //ImGui::PopFont();
    ImGui::ShowDemoWindow();
    rlImGuiEnd();
}
