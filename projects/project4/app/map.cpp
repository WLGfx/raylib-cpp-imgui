#include "app.hpp"

namespace wl
{
bool OctNode::get_block(int x, int y, int z)
{
    return false;
}

void OctNode::set_block(int x, int y, int z, bool value)
{
    if (lod > 8)
    {
        for (auto &child : children) 
        {
            if (x >= child.position.x && x < child.position.x + child.size.x &&
                y >= child.position.y && y < child.position.y + child.size.y &&
                z >= child.position.z && z < child.position.z + child.size.z) 
            {
                child.set_block(x, y, z, value);
                return;
            }
        }
        // If no child exists for this block, create a new child node
    }
    else
    {
        int bx = x & 7;
        int by = y & 7;
        int bz = z & 7;
    }
}

bool Map::get_block(int x, int y, int z)
{
    return false;
}

void Map::set_block(int x, int y, int z, bool value)
{
    if (x < 0 || y < 0 || z < 0 || x >= size.x || y >= size.y || z >= size.z) return;

    for (auto& root : roots)
    {
        if (x >= root.position.x && x < root.position.x + root.size.x &&
            y >= root.position.y && y < root.position.y + root.size.y &&
            z >= root.position.z && z < root.position.z + root.size.z)
        {
            // Implement logic to set block in octree
            root.set_block(x, y, z, value);
        }
    }
}

};