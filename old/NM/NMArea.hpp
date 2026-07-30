#ifndef NMAREA_HPP
#define NMAREA_HPP

//#include "NM.hpp"

#include <list>
#include <vector>
#include <mutex>
#include <thread>

#include "NMOctant.hpp"

#include "NMShape.hpp"

namespace NM {
struct Area
{
    Area();
    ~Area();

    int                     lods[10] = { 8, 16, 32, 64, 128, 256, 512, 1024, 2048, 4096 };
    
    int                     lod_indices[2] = { 0, 5 };// index in lod array
    int                     min_lod, max_lod;
    int                     filter = 0;

    struct { int x, y, z; } min_extents, max_extents;
    //Vector3I                min_extents, max_extents;
    
    std::vector<Octant *>   roots;

    std::vector<Shape>      shapes {
        Shape(),
        {.block_add = false}
    };
    int                     shape_index = 0;

    bool                    test_mode = false;

    // threads

    int                     thread_count = 16;
    bool                    thread_exit = false;
    int                     octant_index = -1;
    std::list<std::thread *> threads;
    std::mutex              mutex;

    void                    start_threads();
    void                    stop_threads();
    
    // methods
    
    void                    BuildCache();
    static void             BuildCacheThreadFunction(NM::Area *area, int thread_index);
    
    void                    GetExtents();
    Octant                  *GetNextOctant();

    std::list<unsigned char *>  pool;
    std::mutex  pool_mutex;
    
    unsigned char           *GetDataPool();
    void                    ReturnDataPool(unsigned char *data);

    bool                    GetNoisePoint(int x, int y, int z);
};
};

#endif