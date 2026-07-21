#ifndef NMAREA_HPP
#define NMAREA_HPP

#include <vector>
#include <thread>
#include <mutex>

class Vector3I {
public:
    int X, Y, Z;
};
class NMOctant;
class NMShape;

class NMArea {
public:
    int                     min_lod = 32, max_lod = 256;
    int                     filter = 0;
    Vector3I                min_extents, max_extents;
    std::vector<NMShape>    shapes;

    bool                    test_mode = false;
    int                     thread_count = 4;
    std::vector<std::thread> threads;
    std::mutex              mutex;
    int                     octant_index;

    std::vector<NMOctant *> octants;

    void BuildCache();
    static void BuildCacheThreadFunction();
    void GetExtents();

    std::vector<uint8_t *> pool;
    std::mutex pool_mutex;
    
    uint8_t *GetDataPool();
    void ReturnDataPool(uint8_t *data);
};

#endif // NMAREA_HPP