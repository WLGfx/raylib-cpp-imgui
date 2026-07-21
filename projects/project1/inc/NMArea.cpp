#include "NMArea.hpp"

void NMArea::BuildCache() {}

void NMArea::BuildCacheThreadFunction() {}

void NMArea::GetExtents() {
    min_extents.X = min_extents.Y = min_extents.Z = 0;
    max_extents.X = max_extents.Y = max_extents.Z = 0;
    for (NMShape &shape : shapes) {
        if (shape.pos.X < min_extents.X) min_extents.X = shape.pos.X;
        if (shape.pos.Y < min_extents.Y) min_extents.Y = shape.pos.Y;
        if (shape.pos.Z < min_extents.Z) min_extents.Z = shape.pos.Z;
        if (shape.pos.X + shape.size.X > max_extents.X) max_extents.X = shape.pos.X + shape.size.X;
        if (shape.pos.Y + shape.size.Y > max_extents.Y) max_extents.Y = shape.pos.Y + shape.size.Y;
        if (shape.pos.Z + shape.size.Z > max_extents.Z) max_extents.Z = shape.pos.Z + shape.size.Z;
    }
    min_extents.X = ((min_extents.X - max_lod) / max_lod) * max_lod;
    min_extents.Y = ((min_extents.Y - max_lod) / max_lod) * max_lod;
    min_extents.Z = ((min_extents.Z - max_lod) / max_lod) * max_lod;
    max_extents.X = (max_extents.X / max_lod) * max_lod;
    max_extents.Y = (max_extents.Y / max_lod) * max_lod;
    max_extents.Z = (max_extents.Z / max_lod) * max_lod;
    int oct_count_x = (max_extents.X - min_extents.X) / max_lod;
    int oct_count_y = (max_extents.Y - min_extents.Y) / max_lod;
    int oct_count_z = (max_extents.Z - min_extents.Z) / max_lod;
    for (int z = 0; z < oct_count_z; z++) {
        for (int y = 0; y < oct_count_y; y++) {
            for (int x = 0; x < oct_count_x; x++) {
                NMOctant *octant = new NMOctant();
                octant->Init(this, max_lod, min_extents.X + x * max_lod, min_extents.Y + y * max_lod, min_extents.Z + z * max_lod);
                octants.push_back(octant);
            }
        }
    }

    uint8_t *NMArea::GetDataPool() {
        uint8_t *data;
        pool_mutex.lock();

        if (pool.size() > 0) {
            data = pool.back();
            pool.pop_back();
        } else {
            data = new uint8_t[min_lod * min_lod * min_lod];
        }

        pool_mutex.unlock();
        return data;
    }

    void NMArea::ReturnDataPool(uint8_t *data) {
        pool_mutex.lock();
        pool.push_back(data);
        pool_mutex.unlock();
    }
}