#ifndef NM_HPP
#define NM_HPP

#include <raylib.h>
#include <vector>

#include <thread>
#include <mutex>

#include "FastNoiseLite.h"

#define LODX (2000)
#define LODY (250)
#define LODZ (500)

// Namespace for project1 classes (to be used in future especially)
namespace NM {
    struct Octant; // forward decl
    struct Vector3I { int X, Y, Z; };
    struct Shape;
    struct Area;
    struct Octant;
    struct Curve;
}

//                      Shape

struct NM::Shape 
{
    Vector3I pos  = {-LODX/2, -LODY/2, -LODZ/2 }, 
             size = { LODX,  LODY,  LODZ};
    
    Vector2 range = { 0.6f, 0.8f };

    float    min_range = 0.6f, 
             max_range = 0.8f;

    bool     block_add = true;

    std::vector<Curve> curves[3];

    FastNoiseLite noise;
};

//                      Area

struct NM::Area
{
    int                     lods[10] = { 8, 16, 32, 64, 128, 256, 512, 1024, 2048, 4096 };
    
    int                     lod_indices[2] = { 0, 5 };// index in lod array
    int                     min_lod, max_lod;
    int                     filter = 0;

    Vector3I                min_extents, max_extents;

    std::vector<Shape>      shapes {
        Shape(),
        {.block_add = false}
    };
    int                     shape_index = 0;

    bool                    test_mode = false;

    int                     thread_count = 16;
    std::vector<std::thread *> threads;

    std::mutex              mutex;
    int                     octant_index = -1;

    std::vector<Octant *>   roots;
    
    // methods
    
    void                    BuildCache();
    static void             BuildCacheThreadFunction(NM::Area *area, int thread_index);
    
    void                    GetExtents();
    Octant                  *GetNextOctant();

    std::vector<uint8_t *>  pool;
    std::mutex  pool_mutex;
    
    uint8_t                 *GetDataPool();
    void                    ReturnDataPool(uint8_t *data);

    bool                    GetNoisePoint(int x, int y, int z);
};

//                      Octant

struct NM::Octant
{
    int lod;
    Vector3I pos;

    std::vector<Octant *> octants;
    int blocks;
    uint8_t *data;

    Area *area;

    void Init(Area *_area, int _lod, int x, int y, int z);
    void Process();
    void Split();
    void GenerateDataBuffer();
};

//                      Curve

struct NM::Curve
{
    /*Curve() { AddPoint(); }

    void AddPoint(float _x = 0.5f, float _y = 0.5f) 
    {
        Vector2 *point = new Vector2();
        point->x = _x;
        point->y = _y;
        points.push_back(point);
    }

    bool RemovePoint(int _index = 0) 
    {
        if (points.size() > 0 && _index < points.size()) 
        {
            delete points[_index];
            points.erase(points.begin() + _index);
            return true;
        }
        return false;
    }

    // using rlimgui to define a curve editor
    // user initially adds the first point on the display
    // a single point on the display is not affected 
    // added at a height of 0.5 (height goes from 0.0f to 1.0f),
    // and width of 0.5 (width of curve editor display from 0.0f to 1.0f),
    // and a nuetral grab handle that allows user to alter
    std::vector<Vector2*> points;
    */
};

//                      UI

struct _UI_MAIN 
{
    NM::Area    area;   // Main data structures
    NM::Shape   shape;

    void draw();
    void draw_nmarea();
    void draw_shape();

private:
    const char *text_min_extents = "Min extents: ";
    const char *text_max_extents = "Max extents: ";

    const char *lod_list[10] = { "8", "16", "32", "64", "128", "256", "512", "1024", "2048", "4096" };
};

#endif // NM_HPP