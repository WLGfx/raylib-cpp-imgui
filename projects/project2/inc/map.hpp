#ifndef MAP_HPP
#define MAP_HPP

#include "FastNoiseLite.h"
#include <atomic>
#include <mutex>
#include <raylib.h>
#include <raymath.h>
#include <cstdint>
#include <fstream>
#include <thread>
#include <vector>

namespace WL {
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

void   write_i32(std::ofstream &file, int32_t value);
int32_t read_i32(std::ifstream &file);

void   write_f32(std::ofstream &file, float value);
float   read_f32(std::ifstream &file);

void write_string(std::ofstream &file, const char* value);
void  read_string(std::ifstream &file, char* buffer, size_t buffer_size);

struct MeshData { // TODO destroy on application close
    ~MeshData();

    void upload();
    void unload();
    
    Mesh *mesh = nullptr;

    Matrix transform_matrix; // this variable is used to offset the mesh vertices in the world space
    Vector3I pos;

    std::vector<Vector3> vertices;
    std::vector<Vector3> normals;
    std::vector<Vector2> uvs;
    std::vector<uint16_t> indices;
    
    bool uploaded = false;

    void _add_x_face(float x, float y, float z, bool neg = false);
    void _add_y_face(float x, float y, float z, bool neg = false);
    void _add_z_face(float x, float y, float z, bool neg = false);
};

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
    
    uint32_t blocks;
    std::vector<OctNode> children;
    ChunkBits* chunk = nullptr; // null if no chunk

    MeshData m;
};

struct Range { float min, max; };

struct Map {
    char name[256] = "New Map";
    std::vector<FastNoiseLite>  noise {{}, {}}; // 0 - add blocks  1 - remove blocks
    std::vector<Range>          noise_range {{0.01f, 1.0f}, {0.01f, 1.0f}}; // using normalised noise values
    std::vector<Vector3>        noise_offset {{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}};
    bool                        noise_use_extra = false;
}; // Map

struct RLGame {
    RLGame();
    ~RLGame();

    bool run();
    int _get_thread_list_left();

    void _draw_ui();
    void _draw_main_ui();
    void _draw_map_ui();
    void _draw_noise_ui();

    void draw_active_meshes();
    int mesh_count = 0;
    std::atomic_int face_count = 0;
    int triangle_count = 0;

    float ui_zoom = 2.0f;
    int ui_fps = 144;
    int ui_threads = 16;

    bool edit;

    Camera3D camera = {
            {10, 24, -80}, 
            {0, 0, 0}, 
            {0, 1, 0},
            45,
            CAMERA_PERSPECTIVE
    };

    struct 
    {
        const char *NoiseTypeNames[6] = { "OpenSimplex2", "OpenSimplex2S", "Cellular", "Perlin", "ValueCubic", "Value" };
        const char *RotationType3DNames[3] = { "None", "ImproveXYPlanes", "ImproveXZPlanes" };
        const char *FractalTypeNames[6] = { "None", "FBm", "Ridged", "PingPong", "DomainWarpProgressive", "DomainWarpIndependant" };
        const char *CellularDistanceFunctionNames[4] = { "Euclidean", "EuclideanSq", "Manhattan", "Hybrid" };
        const char *CellularReturnTypeNames[7] = { "CellValue", "Distance", "Distance2", "Distance2Add", "Distance2Sub", "Distance2Mul", "Distance2Div" };
        const char *DomainWarpTypeNames[3] = { "OpenSimplex2", "OpenSimplex2Reduced", "BasicGrid" };

    } type_names;

    std::vector<Map> maps;
    int current_map = 0;

    void build_nodes(Camera3D *camera);

    std::vector<std::thread> threads;
    std::atomic_int threads_state = 0; // 0 = waiting for node chunks, 1 = waiting for face data
    std::atomic_int threads_active = 0;

    std::mutex mutex;
    std::mutex chunks_mutex;

    std::vector<ChunkBits*> chunks_used;
    std::vector<ChunkBits*> chunks_free;

    ChunkBits* get_chunk();
    void put_chunk(ChunkBits* chunk);

    const char* map_file = "map.dat";

    static void process_nodes_thread(RLGame *game);
    int process_node_in_background(RLGame *game, OctNode *node);
    int _split_node(RLGame *game, OctNode *node);
    int _generate_and_check_node(RLGame *game, OctNode *node);

    void generate_face_data(RLGame *game, OctNode *node);

    void write_maps_to_file(const char *filename);
    void _write_noise_to_file(std::ofstream &file, const FastNoiseLite &noise);
    void _write_map_details(std::ofstream &file, int map_index);

    void read_file_to_maps(const char *filename);
    void _read_noise_from_file(std::ifstream &file, FastNoiseLite &noise);
    void _read_map_details(std::ifstream &file, int map_index);

    int noise_edit_index = 0; // 0 or 1
    int noise_bias = 0; // 8x8x8 = 512 blocks bias adds a boundary when checking block count per chunk
    
    int lod_min = 8, lod_max = 32, lod_distance_step = 4;

    Vector3I position, pos_min, pos_max;
    std::vector<OctNode> nodes;
    std::atomic_uint64_t nodes_total_block_count = 0;

    bool get_block(int x, int y, int z);

    //std::vector<ChunkBits> chunks;
    
    std::vector<OctNode*> nodes_chunks;
    std::vector<OctNode*> nodes_faces;

    Material material_default;
    Mesh test_mesh;
};

} // namespace

#endif // MAP_HPP