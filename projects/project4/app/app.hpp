#include <raylib.h>

#include <vector>
#include <cstdint>

#include "FastNoiseLite.h"

#include "curves.hpp"

#define LOD_MIN  8
#define LOD_MASK 7

namespace wl
{

class App
{
public:
    App(int width, int height, const char* title);
    
    void update();
    bool running();

private:
    bool _running;
};

struct OctNode
{
    struct { int x, y, z; } position;
    struct { int x, y, z; } size;
    int                     lod;

    std::vector<OctNode>    children;
    std::vector<uint8_t>    data; // 8 bits 1 voxel per bit x axis 8 ^ 3 = 64 bytes

    int                     block_count;

    std::vector<Vector3>    _vertices;
    std::vector<Vector3>    _normals;
    std::vector<Vector2>    _uvs;
    std::vector<Color>      _colors;

    bool get_block(int x, int y, int z);
    void set_block(int x, int y, int z, bool value);
};

struct Map
{
    char                    name[32];
    struct { int x, y, z; } size;
    int                     lod;
    
    std::vector<OctNode>    roots;

    struct {
        struct { wl::CurveType x, y, z; } curve;
        struct { float x, y; }            range;
        FastNoiseLite                     noise;
    } blocks_add, blocks_sub;

    bool get_block(int x, int y, int z);
    void set_block(int x, int y, int z, bool value);
};

} // namespace wl
