#ifndef MAP_HPP
#define MAP_HPP

#include "FastNoiseLite.h"
#include <cstdint>
#include <fstream>
#include <vector>
#include <raylib.h>

namespace WL {

    void write_i32(std::ofstream &file, int32_t value);
    int32_t read_i32(std::ifstream &file);

    void write_f32(std::ofstream &file, float value);
    float read_f32(std::ifstream &file);

struct RLGame {
    RLGame();
    ~RLGame();

    bool run();

    Camera3D camera = {
            {0, 400, -600}, 
            {0, 0, 0}, 
            {0, 1, 0},
            45,
            CAMERA_PERSPECTIVE
    };
};

struct OctNode {
    uint16_t lod;

    int32_t x, y, z;    // position

    OctNode *child[8];
    uint8_t *data; // null or ptr to 64 bytes of voxel bit data

    struct {
        uint32_t blocks;
        uint32_t empty;
        uint32_t full;
    } total;
};

struct ChunkBits {
    uint8_t data[64];
};

struct Map {
    FastNoiseLite noise[2]; // add blocks and remove blocks
    Vector3 position;

    std::vector<OctNode*> nodes;
    std::vector<ChunkBits> data;

    std::vector<uint32_t> data_used;
    std::vector<uint32_t> data_free;

    void write_noise_to_file(FastNoiseLite *noise, const char *filename);
}; // Map

} // namespace

#endif // MAP_HPP