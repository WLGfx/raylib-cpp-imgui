#include "viewarea.hpp"

#include <cstring>
#include <iostream>

namespace wl {

ViewArea::ViewArea()
{
    _init_local_cache();
}

ViewArea::~ViewArea()
{
    _clear_local_cache();
}

//void ViewArea::move_chunk(vec3i from, vec3i to) {}

void ViewArea::_init_local_cache()
{
    if (data)
    {
        delete[] data;
    }

    // allocate memory for map data in local cache based on lod steps and distance
    // size = (lod.steps * lod.distance * 2 + 1) ^ 3 in chunks of flod size (1 << lod.shift)

    int flod = 1 << lod.shift;
    int size = (lod.steps * lod.distance * 2 + 1) * flod;

    data = new uint8_t[size * size * size / 8]; // 1 bit per voxel, 8 voxels per byte

    // voxels in order Z, Y, X (row-major order)
    // chunks of 64 ^ 3 voxels at 32768 bytes per chunk (64 * 64 * 64 / 8)

    std::cout << "Local cache initialized with size: "
        << size << " x " << size << " x " << size
        << " (" << (size * size * size / 8 / 1024) << " KB)"
        << std::endl;
}

void ViewArea::_clear_local_cache()
{
    if (data)
    {
        delete[] data;
        data = nullptr;
    }
}

void ViewArea::update()
{
    _update_grid();
}

vec3i ViewArea::_get_camera_position()
{
    int flod = 1 << lod.shift;
    int mask = flod - 1;
    int hlod = flod >> 1;

    // use cameras target position to get grid position
    vec3i p = { (int)camera.target.x,
                (int)camera.target.y,
                (int)camera.target.z };

    // convert to grid and ajust if over half lod distance
    p.x = (p.x >> lod.shift) - (p.x & mask) < hlod ? 1 : 0;
    p.y = (p.y >> lod.shift) - (p.y & mask) < hlod ? 1 : 0;
    p.z = (p.z >> lod.shift) - (p.z & mask) < hlod ? 1 : 0;

    return p;
}

void ViewArea::_update_grid()
{
    vec3i p = _get_camera_position();

    // grid position different from last?
    if (p.x == pos.old.x &&
        p.y == pos.old.y &&
        p.z == pos.old.z) return;

    // now update the grid
    pos.center = pos.old = p;

    // get grid extents
    pos.start.x = pos.center.x - lod.steps * lod.distance;
    pos.start.y = pos.center.y - lod.steps * lod.distance;
    pos.start.z = pos.center.z - lod.steps * lod.distance;

    pos.end.x = pos.center.x + lod.steps * lod.distance;
    pos.end.y = pos.center.y + lod.steps * lod.distance;
    pos.end.z = pos.center.z + lod.steps * lod.distance;
}

} // namespace wl