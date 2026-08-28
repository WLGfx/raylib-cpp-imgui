#ifndef MAP_HPP
#define MAP_HPP

#include "FastNoiseLite.h"
#include <raylib.h>
#include <cstdint>
#include <fstream>
#include <vector>

namespace WL {

    void write_i32(std::ofstream &file, int32_t value);
    int32_t read_i32(std::ifstream &file);

    void write_f32(std::ofstream &file, float value);
    float read_f32(std::ifstream &file);



/******************
          +Y   +Z
           |   /
           |  /
           | /
           |/   +X
   --------/-------
    -X    /|
         / |
        /  |
       /   |
      /    |
     /     |
    /-Z    |-Y
******************/
struct Vector3I { int32_t x, y, z; };

/************************************************************************
    8x8x8 = 512 bytes per chunk
    1 byte [z][y][x] - [   7  |  6  |  5  |  4  |  3  |  2  |  1  |  0  ]
                       [ blk  |  .  | -Z  | +Z  | -Y  | +Y  | -X  | +X  ]
                       [      | ful |     |     |     |     |     |     ]
    
************************************************************************/
struct ChunkBits { uint8_t data[8][8][8]; };

struct OctNode {
    Vector3I pos;   // position
    
    uint16_t lod;

    std::vector<OctNode> children;
    int32_t chunk_index; // -1 if no chunk

    struct {
        uint32_t blocks;
        uint32_t empty;
        uint32_t full;
    } total;
};

struct Range { float min, max; };

struct Map {
    FastNoiseLite noise[2]; // 0 - add blocks  1 - remove blocks
    Range noise_range[2] = { // using normalised noise values
        {0.01f, 1.0f}, 
        {0.01f, 1.0f}
    };
    Vector3 noise_offset[2];
    int noise_edit_index = 0; // 0 or 1

    int lod_min = 8, lod_max = 1024;

    Vector3I position, pos_min, pos_max;

    std::vector<OctNode> nodes;
    std::vector<ChunkBits> data;

    std::vector<OctNode*> nodes_list_thread;

    std::vector<uint32_t> data_used;
    std::vector<uint32_t> data_free;

    void write_noise_to_file(FastNoiseLite *noise, const char *filename);

    void build_nodes(Camera3D *camera);
}; // Map

struct RLGame {
    RLGame();
    ~RLGame();

    bool run();

    void _draw_ui();
    void _draw_main_ui();
    void _draw_map_ui();
    void _draw_noise_ui();

    float ui_zoom = 2.5f;
    int ui_fps = 60;
    int ui_threads = 4;

    bool edit;

    Camera3D camera = {
            {0, 24, -80}, 
            {0, 0, 0}, 
            {0, 1, 0},
            45,
            CAMERA_PERSPECTIVE
    };

    struct {
        const char *NoiseTypeNames[6] = { "OpenSimplex2", "OpenSimplex2S", "Cellular", "Perlin", "ValueCubic", "Value" };
        const char *RotationType3DNames[3] = { "None", "ImproveXYPlanes", "ImproveXZPlanes" };
        const char *FractalTypeNames[6] = { "None", "FBm", "Ridged", "PingPong", "DomainWarpProgressive", "DomainWarpIndependant" };
        const char *CellularDistanceFunctionNames[4] = { "Euclidean", "EuclideanSq", "Manhattan", "Hybrid" };
        const char *CellularReturnTypeNames[7] = { "CellValue", "Distance", "Distance2", "Distance2Add", "Distance2Sub", "Distance2Mul", "Distance2Div" };
        const char *DomainWarpTypeNames[3] = { "OpenSimplex2", "OpenSimplex2Reduced", "BasicGrid" };

    } type_names;

    Map map;
};

} // namespace

#endif // MAP_HPP