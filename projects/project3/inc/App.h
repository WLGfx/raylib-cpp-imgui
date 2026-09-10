#include <thread>
#include <mutex>
#include <atomic> // especially for fetch_set
#include <vector>
#include <cstdint>

#include "raylib.h"
#include "FastNoiseLite.h"

namespace wl 
{
    // 7 curve function (input -1 to 1)
    
    float curve_01(float x, float y);
    float curve_02(float x, float y);
    float curve_03(float x, float y);
    float curve_04(float x, float y);
    float curve_05(float x, float y);
    float curve_06(float x, float y);
    float curve_07(float x, float y);

    // 10 easing functions with 3 variations (in, out, in-out) (input 0 to 1)

    float easeInSine(float x);
    float easeOutSine(float x);
    float easeInOutSine(float x);
    
    float easeInQuad(float x);
    float easeOutQuad(float x);
    float easeInOutQuad(float x);
    
    float easeInCubic(float x);
    float easeOutCubic(float x);
    float easeInOutCubic(float x);
    
    float easeInQuart(float x);
    float easeOutQuart(float x);
    float easeInOutQuart(float x);
    
    float easeInQuint(float x);
    float easeOutQuint(float x);
    float easeInOutQuint(float x);
    
    float easeInExpo(float x);
    float easeOutExpo(float x);
    float easeInOutExpo(float x);
    
    float easeInCirc(float x);
    float easeOutCirc(float x);
    float easeInOutCirc(float x);
    
    float easeInBack(float x);
    float easeOutBack(float x);
    float easeInOutBack(float x);
    
    float easeInElastic(float x);
    float easeOutElastic(float x);
    float easeInOutElastic(float x);
    
    float easeInBounce(float x);
    float easeOutBounce(float x);
    float easeInOutBounce(float x);

    enum class CurveType
    {
        NONE,

        // output values between 0 and 1

        CURVE_01, // 7 variations 0.5 to 3.5 (steps of 0.5)
        CURVE_02, // input values -1 to 1
        CURVE_03,
        CURVE_04,
        CURVE_05,
        CURVE_06,
        CURVE_07,

        EASE_IN_SINE, // input values 0 to 1
        EASE_OUT_SINE,
        EASE_IN_OUT_SINE,
        EASE_IN_QUAD,
        EASE_OUT_QUAD,
        EASE_IN_OUT_QUAD,
        EASE_IN_CUBIC,
        EASE_OUT_CUBIC,
        EASE_IN_OUT_CUBIC,
        EASE_IN_QUART,
        EASE_OUT_QUART,
        EASE_IN_OUT_QUART,
        EASE_IN_QUINT,
        EASE_OUT_QUINT,
        EASE_IN_OUT_QUINT,
        EASE_IN_EXPO,
        EASE_OUT_EXPO,
        EASE_IN_OUT_EXPO,
        EASE_IN_CIRC,
        EASE_OUT_CIRC,
        EASE_IN_OUT_CIRC,
        EASE_IN_BACK,
        EASE_OUT_BACK,
        EASE_IN_OUT_BACK,
        EASE_IN_ELASTIC,
        EASE_OUT_ELASTIC,
        EASE_IN_OUT_ELASTIC,
        EASE_IN_BOUNCE,
        EASE_OUT_BOUNCE,
        EASE_IN_OUT_BOUNCE,
        COUNT
    };

    extern const char* curve_names[38];

    struct CurveInfo
    {
        CurveType type = CurveType::NONE;
        float scale = 0.5f;
    };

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
        int       pos_x, pos_y, pos_z;
        uint16_t  lod;

        std::vector<OctreeNode> children;

        Chunk     *chunk;
        ChunkBits *bits;

        uint16_t  bit_count;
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

    extern const char* noise_type_names[3];

    struct NoiseInfo
    {
        FastNoiseLite noise;
        Vector3       offset;
        Vector2       range;
        NoiseType     type;
    };
    
    struct MapInfo
    {
        char                    name[64] = "map\0";
        std::vector<NoiseInfo>  noise;
        int                     current_noise = -1;
        struct { int x = 512, y = 512, z = 512; } size;
        struct { CurveInfo x, y, z; } curve;

        Octree                  tree;
        int                     lod_steps = 5; // 1 << 5 steps = 32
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
            .position   = {10.0f, 10.0f, 10.0f},
            .target     = {0.0f, 0.0f, 0.0f},
            .up         = {0.0f, 1.0f, 0.0f},
            .fovy       = 60.0f,
            .projection = CAMERA_PERSPECTIVE
        };

        struct Defaults
        {
            int preview_size = 128;
            bool show_preview = true;

            bool previews_dirty = true;

            Image preview[3] = {{.data=NULL}, {.data=NULL}, {.data=NULL}};
            Texture2D textures[3] = {{0}, {0}, {0}};

            FastNoiseLite noise;

            void init();
            void cleanup();

            // only on the first 7 curve types
            void draw_image_curve(Image &img, CurveInfo &info);

            // only on the easings types
            void draw_image_ease(Image &img, CurveInfo &info);

            void _ui_show_curve_previews(MapInfo &map);
        } defaults;                     // Default resources
    
        MapInfo           map;

        struct UI
        {
            float zoom             = 1.5f;
            int   fps_cap          = 60;
            bool  dark_mode        = true;
            int   thread_count     = 4;
            int   thread_count_max = 4;
        } ui;                           // UI settings

        enum QueueItemType
        {
            CHUNK_GENERATE,
            CHUNK_UPDATE,
            CHUNK_DELETE
        };

        struct QueueItem
        {
            QueueItemType type;
            int x, y, z;
            uint16_t lod;
        };

        struct BG
        {
            // TODO: Add background thread management here
            std::vector<std::thread> threads;
            
            std::vector<QueueItem> queue;
            std::mutex             queue_mutex;
            std::atomic<bool>      running{false};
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

