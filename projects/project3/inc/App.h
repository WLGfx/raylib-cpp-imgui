
#include "raylib.h"
#include <thread>
#include <mutex>
#include <atomic> // especially for fetch_set
#include <vector>
#include <cstdint>

#include "FastNoiseLite.h"

namespace wl 
{
    /**
        Structure for the voxel data various sizes.
        8x8x8 bit-packed CPU usage expanded to
        32x32x32 for GPU processing.
    */
    struct Chunk_GPU32
    {
        uint32_t data[32][32][32]; // 32768 bytes
    };

    struct Chunk        // 512 bytes for GPU
    {
        uint8_t data[8][8][8];
    };

    struct ChunkBits    // 64 bytes
    {
        uint8_t bits[8][8];
    };

    struct OctreeNode 
    {
        int pos_x, pos_y, pos_z;
        uint16_t lod;

        std::vector<OctreeNode> children;

        Chunk *chunk;
        ChunkBits *bits;

        uint16_t bit_count;
    };

    struct Octree 
    {
        std::vector<OctreeNode> root;

        struct Chunks 
        {
            std::vector<Chunk> data;

            size_t get_chunk();
            void put_chunk(size_t index);

            Chunk& operator[](size_t index) { return data[index]; }

            std::vector<size_t> used;
            std::vector<size_t> free;

        } chunks;
    };

    enum NoiseType
    {
        BLOCK_ADD,
        BLOCK_REMOVE,
        BLOCK_INVERT
    };

    struct NoiseInfo
    {
        FastNoiseLite noise;
        Vector3       offset;
        Vector2       range;
        NoiseType     type;
    };

    struct MapInfo
    {
        std::vector<NoiseInfo> noise;
    };

    /**
     * @brief Application class
     * 
     */
    struct App 
    {
        App(int width = 1280, int height = 720, const char *title = "App");
        ~App();

        Camera3D  camera = {
            .position = {10.0f, 10.0f, 10.0f},
            .target = {0.0f, 0.0f, 0.0f},
            .up = {0.0f, 1.0f, 0.0f},
            .fovy = 60.0f,
            .projection = CAMERA_PERSPECTIVE
        };

        struct Defaults
        {
            Image         image;
            Texture2D     texture;
            FastNoiseLite noise;
        } defaults;                     // Default resources
    
        MapInfo           map;

        struct UI
        {
            float zoom = 1.5f;
            int   fps_cap = 60;
            bool  dark_mode = true;
            int   thread_count = 4;
            int   thread_count_max;
        } ui;                           // UI settings

        struct BG
        {
            // TODO: Add background thread management here
            std::vector<std::thread> threads;

            struct QueueItem
            {
                int x, y, z;
                uint16_t lod;
            };
            
            std::vector<QueueItem> queue;
            std::mutex queue_mutex;
            std::atomic<bool> running{false};
        } bg;

        bool running();
        void update();

        void _draw3d();
        void _drawui();

        void _ui_settings();
        void _ui_map();

        void _init_threads();
    };


}
