#ifndef NOISEMAP_HPP
#define NOISEMAP_HPP

#include "Camera3D.hpp"
#include "FastNoiseLite.h"
#include "Image.hpp"
#include "Texture.hpp"
#include "Window.hpp"
#include <mutex>
//#include <raylib.h>
#include <thread>
#include <vector>
//#include <bit>

struct NoiseMapChunkData
{
    bool full = false; // used if data is empty (full or empty)
    std::vector<unsigned char> data; // min lod is 8 (1 byte)

    // 7   6   5   4   3   2   1   0
    //         -Z  Z+  -Y  Y+  -X  X+ (6 bits used for now)
    std::vector<unsigned char> face_cache;
    
    int blocks() const { int count = 0; for (unsigned char i : data) count += std::__popcount(i); return count; }
};

struct NoiseMapShape 
{
    struct { int x, y, z; }     pos    = { 0, 0, 0 },
                                size   = { 500, 300, 500};

    struct { float min, max; }  range  = { 0.1f, 0.4f };

    int                         filter = 0;
    bool                        block_add = true;

    struct { float x, y, z; }   offset = { 0, 0, 0 };
    FastNoiseLite               noise;

    std::vector<NoiseMapChunkData> chunks;
    int                         blocks, empty, full;
};

/*struct NoiseMapOctant 
{
    int                           lod;
    struct { int x, y, z; }       pos;
    int                           blocks;
    unsigned char *               data;
    std::vector<NoiseMapOctant *> octants;
    
    NoiseMapOctant() : lod(0), pos{0,0,0}, blocks(0), data(nullptr) {}
    ~NoiseMapOctant() { if (data) delete[] data; }
};*/

struct NoiseMapChunkDirty
{
    int x, y, z, i;
    NoiseMapShape *shape;
};

// doc: Have you ever considered hearing aids?
// me: I've been married twice, I'm quite happy, but thanks.
// doc: (laughs)

struct NoiseMapEditor 
{
    NoiseMapEditor();
    ~NoiseMapEditor();

    bool run();

    std::vector<NoiseMapShape>  shapes;
    //std::vector<NoiseMapOctant> roots;

    struct { int x=0, y=0, z=0; }     min, max, chunk_size;

    struct { int min = 32, max = 1024; } lod;

    //std::vector<NoiseMapChunkData> chunks;
    std::vector<NoiseMapChunkDirty> dirty_chunks;

    std::mutex chunks_mutex;
    std::vector<std::thread> threads;
    std::vector<NoiseMapChunkDirty> thread_chunks_debug; // which coords the thread is currently at
    int thread_count = 16;
    int thread_count_max = 32; // TODO: get max thread count available
    int thread_status = 0;
    
    void thread_manager();
    void update_cache();
    
    void thread_process_dirty_chunks(int index);
    void start_threads_generate_cache();
    void stop_threads();
    void _process_chunk(NoiseMapChunkDirty &chunk);
    
    // UI Controls and such
    
    void draw_ui();
    void draw_ui_main();
    void draw_ui_shapes();

    void draw_ui_noise(bool update);
    void draw_ui_preview(bool update);
    void draw_ui_cache();

    struct 
    {
        RWindow        window;
        raylib::Camera3D camera = 
        { {
            {0, 400, -600}, 
            {0, 0, 0}, 
            {0, 1, 0},
            45,
            CAMERA_PERSPECTIVE
        } };

        float   zoom = 1.4f;
        int     fps = 60;
        int     shape_index = -1;
        bool    view_debug = true;
        bool    view_noise = true;
        bool    view_range = false;
        bool    view_update = true;

        int     camera_distance = 600;

        RImage   image;
        RTexture texture;

        const char* noise_type_names[7] = {
            "OpenSimplex2",
            "OpenSimplex2S",
            "Cellular",
            "Perlin",
            "ValueCubic",
            "Value"
        };
        const FastNoiseLite::NoiseType noise_types[6] = {
            FastNoiseLite::NoiseType_OpenSimplex2,
            FastNoiseLite::NoiseType_OpenSimplex2S,
            FastNoiseLite::NoiseType_Cellular,
            FastNoiseLite::NoiseType_Perlin,
            FastNoiseLite::NoiseType_ValueCubic,
            FastNoiseLite::NoiseType_Value
        };

        const char* fractal_type_names[6] = {
            "None",
            "FBm",
            "Ridged",
            "PingPong",
            "DWProg",
            "DWInd"
        };
        const FastNoiseLite::FractalType fractal_types[6] = {
            FastNoiseLite::FractalType_None,
            FastNoiseLite::FractalType_FBm,
            FastNoiseLite::FractalType_Ridged,
            FastNoiseLite::FractalType_PingPong,
            FastNoiseLite::FractalType_DomainWarpProgressive,
            FastNoiseLite::FractalType_DomainWarpIndependent
        };

        const char* cell_dist_names[4] = {
            "Euclidean",
            "EuclideanSq",
            "Manhattan",
            "Hybrid"
        };
        const FastNoiseLite::CellularDistanceFunction cell_dist_funcs[4] = {
            FastNoiseLite::CellularDistanceFunction_Euclidean,
            FastNoiseLite::CellularDistanceFunction_EuclideanSq,
            FastNoiseLite::CellularDistanceFunction_Manhattan,
            FastNoiseLite::CellularDistanceFunction_Hybrid
        };

        const char* cell_return_type_names[7] = {
            "CellValue",
            "Distance",
            "Distance2",
            "Distance2Add",
            "Distance2Sub",
            "Distance2Mul",
            "Distance2Div"
        };
        const FastNoiseLite::CellularReturnType cell_return_types[7] = {
            FastNoiseLite::CellularReturnType_CellValue,
            FastNoiseLite::CellularReturnType_Distance,
            FastNoiseLite::CellularReturnType_Distance2,
            FastNoiseLite::CellularReturnType_Distance2Add,
            FastNoiseLite::CellularReturnType_Distance2Sub,
            FastNoiseLite::CellularReturnType_Distance2Mul,
            FastNoiseLite::CellularReturnType_Distance2Div
        };

        const char* domain_warp_type_names[3] = {
            "OpenSimplex2",
            "OpenSimplex2Reduced",
            "BasicGrid"
        };
        const FastNoiseLite::DomainWarpType domain_warp_types[3] = {
            FastNoiseLite::DomainWarpType_OpenSimplex2,
            FastNoiseLite::DomainWarpType_OpenSimplex2Reduced,
            FastNoiseLite::DomainWarpType_BasicGrid
        };
    } ui;
};

#endif
