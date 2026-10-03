#include <thread>
#include <mutex>
#include <vector>
#include <cstdint>

#include "raylib.h"
#include "FastNoiseLite.h"

namespace wl 
{

#define SLEEP_ON_IDLE_MILLIS 1
#define MIN_LOD 8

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

extern const char *NoiseTypeNames[6];
extern const char *RotationType3DNames[3];
extern const char *TransformType3DNames[4];
extern const char *FractalTypeNames[6];
extern const char *CellularDistanceFunctionNames[4];
extern const char *CellularReturnTypeNames[7];
extern const char *DomainWarpTypeNames[3];

struct CurveInfo
{
    CurveType type = CurveType::NONE;
    float scale = 0.5f;
};

struct OctreeNode 
{
    std::vector<OctreeNode> children;
    std::vector<uint8_t> bits;

    uint16_t  lod;
    int       x, y, z;
    uint16_t  total_blocks;

    bool      get_block(int x, int y, int z);
    void      set_block(int x, int y, int z, bool bit);

};

struct Octree 
{
    std::vector<OctreeNode> root;
};

struct NoiseInfo
{
    FastNoiseLite noise;
    Vector3       offset;
    Vector2       range = { 0.2f, 1.0f };
};

struct Map {
    std::vector<OctreeNode> roots;

    NoiseInfo noise_add;
    NoiseInfo noise_sub;

    int       lod = 1024;

    bool      get_block(int x, int y, int z);
    void      set_block(int x, int y, int z, bool bit);
};

struct QueueItem
{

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

    struct MapInfo
    {
        char name[64] = "map\0";
        int  current_noise = -1;
        
        struct { int x = 63, y = 63, z = 63; } size;
        struct { CurveInfo x, y, z; } curve = 
        {
            .x = {CurveType::CURVE_01, 0.5f},
            .y = {CurveType::CURVE_02, 0.5f},
            .z = {CurveType::CURVE_03, 0.5f}
        };

        struct {
            struct Bounds{int x, y, z;} min, max;
        } bounds;
        
        std::vector<NoiseInfo>  noise = { {} }; // at least 1 noise setting
        std::vector<OctreeNode> roots;

        bool get_block(int x, int y, int z);
        void set_block(int x, int y, int z, bool bit);

        int    lod_steps = 7; // 1 << 6 steps = 64
        int    bias = 0;
        // lod_steps
        // 1 - 2
        // 2 - 4
        // 3 - 8
        // 4 - 16
        // 5 - 32
        // 6 - 64
        // 7 - 128
        // 8 - 256
        // 9 - 512
        // 10 - 1024

        void _process_root(OctreeNode& node);
    } map;

    struct Defaults
    {
        int  preview_size = 128;
        bool show_preview = true;

        bool previews_dirty = true;

        Image     preview[3] = {{.data=NULL}, {.data=NULL}, {.data=NULL}};
        Texture2D textures[3] = {{0}, {0}, {0}};

        FastNoiseLite noise;

        int render_lod_distance = 2;
        int render_lod_lod_size = 5;

        void init();
        void cleanup();

      
        void draw_image_curve(Image &img, CurveInfo &info); // only on the first 7 curve types
        void draw_image_ease(Image &img, CurveInfo &info);  // only on the easings types

        void _ui_show_curve_previews(MapInfo &map);
    } defaults;                     // Default resources

    struct UI
    {
        float zoom             = 1.5f;
        int   fps_cap          = 60;
        int   thread_count     = 8;
        int   thread_count_max = 8;

        bool  dark_mode        = true;
        //bool main_window = true;
    } ui;                           // UI settings

    struct BG
    {
        enum ThreadState
        {
            THREAD_IDLE,
            THREAD_BUILDING_TREE,
            THREAD_GENERATING_CACHE,
            THREAD_GENERATING_MESH,
            THREAD_DELETING_CHUNK
        };
        
        std::vector<std::thread> threads;

        std::vector<size_t> queue;
        std::mutex          mutex;
        bool                running{false};

        ThreadState         thread_state{THREAD_IDLE};
    } bg;
    
    bool running();
    void update();
    
    void _draw3d();
    void _drawui();
    
    void _ui_settings();
    void _ui_map();
    void _ui_noise();
    
    void _init_threads();
    void _close_threads();
    static void bg_thread_func(App &app);

    void _build_octree();
    
};


}

