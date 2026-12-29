#include "map.hpp"
#include <algorithm>

namespace wl {

Map::Map()
{
    init();
}
Map::~Map()
{
    cleanup();
}

void Map::init()
{
    // TODO check if atomics are needed

    // initialize the root octant
    root = new Octant();

    root->offset = { 0, 0, 0 };

    int size_max = std::max(std::max(size.x, size.y), size.z);
    int lod = LOD_MIN; // minimum lod size (8x8x8)

    while (lod < size_max)
    {
        lod <<= 1;
    }

    root->lod = lod;
}

void Map::cleanup()
{
    // cleanup the octant tree and free memory
    delete root;
}

bool Map::get_voxel(int x, int y, int z)
{
    if (x < 0 || x >= size.x || y < 0 || y >= size.y || z < 0 || z >= size.z)
        return false;

    return root->get_voxel(x, y, z);
}

void Map::set_voxel(int x, int y, int z, bool voxel)
{
    if (x < 0 || x >= size.x || y < 0 || y >= size.y || z < 0 || z >= size.z)
        return;

    if (voxel)
    {
        root->set_voxel(x, y, z);
    }
    else
    {
        if (!root->clear_voxel(x, y, z))
        {
            root->bit_flags = 0; // if the root octant is empty, reset its bit flags
        }
    }
}

/*****************************************************************************

Octant class implementation

******************************************************************************/

Octant::Octant()
{
    offset = { 0, 0, 0 };
    lod = LOD_MIN;
    bit_flags = 0;
    cache = nullptr;

    for (int i = 0; i < 8; ++i)
        children[i] = nullptr;
}

Octant::~Octant()
{
    // cleanup child octants
    for (int i = 0; i < 8; ++i)
    {
        if (children[i])
        {
            delete children[i]; // TODO use memory pool
            children[i] = nullptr;
        }
    }

    // cleanup cache
    if (cache)
    {
        delete[] cache; // TODO use memory pool
        cache = nullptr;
    }
}

void Octant::set_voxel(int x, int y, int z)
{
    if (lod > LOD_MIN)
    {
        int half = lod / 2;
        int index = (x >= half) | ((y >= half) << 1) | ((z >= half) << 2);

        if (!children[index])
        {
            children[index] = new Octant(); // TODO use memory pool

            children[index]->offset = { offset.x + (index & 1) * half,
                                       offset.y + ((index >> 1) & 1) * half,
                                       offset.z + ((index >> 2) & 1) * half };
            children[index]->lod = half;
            children[index]->parent = this;
        }

        children[index]->set_voxel(x - (index & 1) * half,
                                   y - ((index >> 1) & 1) * half,
                                   z - ((index >> 2) & 1) * half);
        bit_flags |= (1u << index);
    }
    else
    {
        if (!cache)
            cache = new uint8_t[(LOD_MIN * LOD_MIN * LOD_MIN) / 8]; // TODO use a managed cache system

        int bit_index = (z * LOD_MIN * LOD_MIN) + (y * LOD_MIN) + x;
        int byte_index = bit_index / 8;
        int bit_offset = bit_index % 8;

        cache[byte_index] |= (1u << bit_offset);
    }
}

// returns true if the octant is not empty after clearing the voxel, false if it is empty
bool Octant::clear_voxel(int x, int y, int z)
{
    if (lod > LOD_MIN)
    {
        int half = lod / 2;
        int index = (x >= half) | ((y >= half) << 1) | ((z >= half) << 2);

        if (children[index])
        {
            bool child_is_not_empty =
                children[index]->clear_voxel(x - (index & 1) * half,
                                             y - ((index >> 1) & 1) * half,
                                             z - ((index >> 2) & 1) * half);

            if (!child_is_not_empty)
            {
                delete children[index]; // TODO use memory pool
                children[index] = nullptr;
                bit_flags &= ~(1u << index);
            }
            else
            {
                bit_flags |= (1u << index);
            }
        }

        // check if all children are empty
        for (int i = 0; i < 8; ++i)
        {
            if (children[i])
                return true;
        }

        bit_flags = 0;
        return false;
    }
    else
    {
        if (!cache) // should not happen, but just in case
            return false;

        int bit_index = (z * LOD_MIN * LOD_MIN) + (y * LOD_MIN) + x;
        int byte_index = bit_index / 8;
        int bit_offset = bit_index % 8;

        cache[byte_index] &= ~(1u << bit_offset);

        for (int i = 0; i < (LOD_MIN * LOD_MIN * LOD_MIN) / 8; ++i)
        {
            if (cache[i] != 0)
                return true;
        }

        delete[] cache;
        cache = nullptr;
        return false;
    }
}

bool Octant::get_voxel(int x, int y, int z)
{
    if (lod > LOD_MIN)
    {
        int half = lod / 2;
        int index = (x >= half) | ((y >= half) << 1) | ((z >= half) << 2);

        if (!children[index])
            return false;

        return children[index]->get_voxel(x - (index & 1) * half,
                                          y - ((index >> 1) & 1) * half,
                                          z - ((index >> 2) & 1) * half);
    }

    if (cache)
    {
        int bit_index = (z * LOD_MIN * LOD_MIN) + (y * LOD_MIN) + x;
        int byte_index = bit_index / 8;
        int bit_offset = bit_index % 8;
        return (cache[byte_index] & (1u << bit_offset)) != 0;
    }

    return false;
}



} // namespace wl