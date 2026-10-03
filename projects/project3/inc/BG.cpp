#include "App.h"
#include <iostream>
#include <mutex>

namespace wl {

void App::_init_threads()
{
    bg.running = true;

    for (int i = 0; i < ui.thread_count; i++)
    {
        bg.threads.emplace_back(bg_thread_func, std::ref(*this));
    }
}

void App::_close_threads()
{
    bg.running = false;
    for (auto& thread : bg.threads)
    {
        if (thread.joinable())
        {
            thread.join();
        }
    }
    bg.threads.clear();
}

void App::bg_thread_func(App &app)
{
    std::cout << "Thread started...\n";
    while (app.bg.running)
    {
        BG::ThreadState out_state = BG::THREAD_IDLE;
        int id = -1;

        {
            std::lock_guard<std::mutex> lock(app.bg.mutex);
            //app.bg.mutex.lock();
            
            if (app.bg.thread_state == BG::THREAD_IDLE && app.map.roots.empty())
            {
                out_state = BG::THREAD_BUILDING_TREE;
                app.bg.thread_state = out_state;
            }
            if (app.bg.thread_state == BG::THREAD_GENERATING_CACHE)
            {
                if (!app.bg.queue.empty())
                {
                    out_state = BG::THREAD_GENERATING_CACHE;

                    id = app.bg.queue.back();
                    app.bg.queue.pop_back();
                    
                    app.bg.thread_state = out_state;
                }
                else
                {
                    out_state = BG::THREAD_GENERATING_MESH;
                    app.bg.thread_state = out_state;

                    for (int i = 0; i < app.map.roots.size(); i++)
                    {
                        app.bg.queue.push_back(i);
                    }
                }
            }

            //app.bg.mutex.unlock();
        }

        if (out_state == BG::THREAD_BUILDING_TREE)
        {
            app._build_octree();
            app.bg.thread_state = BG::THREAD_GENERATING_CACHE;
        }

        if (out_state == BG::THREAD_GENERATING_CACHE && id != -1)
        {
            app.map._process_root(app.map.roots[id]);
            std::cout << "Processed root " << id << " {" 
                      << app.map.roots[id].x << ", " 
                      << app.map.roots[id].y << ", " 
                      << app.map.roots[id].z << "} Total blocks: " 
                      << app.map.roots[id].total_blocks << "\n";
        }
        
        if (out_state == BG::THREAD_GENERATING_MESH) // TODO: doesn't get here
        {
            if (id != -1)
            {
            //app._generate_mesh(app.map, app.map.roots[id]);
            std::cout << "Generating mesh for root " << id << " {" 
                      << app.map.roots[id].x << ", " 
                      << app.map.roots[id].y << ", " 
                      << app.map.roots[id].z << "} Total blocks: " 
                      << app.map.roots[id].total_blocks << "\n";
            }
        }

        if (out_state == BG::THREAD_IDLE) std::this_thread::sleep_for(std::chrono::milliseconds(SLEEP_ON_IDLE_MILLIS));
        else std::this_thread::yield();
    }
}

void App::_build_octree()
{
    std::cout << "Building octree...\n";
    std::cout << "LOD: " << (1 << map.lod_steps) << "\n";

    map.roots.clear();

    uint16_t lod = 1 << map.lod_steps; // 10 = 1024

    int min_x = -(map.size.x / lod) - 1;
    int min_y = -(map.size.y / lod) - 1;
    int min_z = -(map.size.z / lod) - 1;

    map.bounds.min = { min_x * lod, min_y * lod, min_z * lod };

    int max_x = (map.size.x / lod) + 1;
    int max_y = (map.size.y / lod) + 1;
    int max_z = (map.size.z / lod) + 1;

    map.bounds.max = { max_x * lod, max_y * lod, max_z * lod };

    for (int x = min_x; x < max_x; x++)
    {
        for (int y = min_y; y < max_y; y++)
        {
            for (int z = min_z; z < max_z; z++)
            {
                int x_pos = x * lod;
                int y_pos = y * lod;
                int z_pos = z * lod;

                map.roots.push_back(OctreeNode
                {
                    .x = x_pos,
                    .y = y_pos,
                    .z = z_pos,
                    .lod = lod
                });
            }
        }
    }

    std::cout << "Octree roots = " << map.roots.size() << "\n";
    std::cout << "min {" << min_x << ", " << min_y << ", " << min_z << "}\n";
    std::cout << "max {" << max_x << ", " << max_y << ", " << max_z << "}\n";

    // add all indices to the queue
    std::lock_guard<std::mutex> lock(bg.mutex);

    for (size_t i = 0; i < map.roots.size(); i++)
    {
        bg.queue.push_back(i);
    }
}

void App::MapInfo::_process_root(OctreeNode& node)
{
    node.total_blocks = 0;

    if (node.lod > MIN_LOD)         // SPLIT
    {
        // Recursively split into 8 children
        uint16_t half = node.lod / 2;

        node.children.clear();
        node.children.reserve(8);

        for (int z = 0; z < 2; z++)
        {
            for (int y = 0; y < 2; y++)
            {
                for (int x = 0; x < 2; x++)
                {
                    node.children.push_back(OctreeNode
                    {
                        .x = (node.x + x * half),
                        .y = (node.y + y * half),
                        .z = (node.z + z * half),
                        .lod = half
                    });

                    OctreeNode& child = node.children.back();
                    _process_root(child);

                    if (child.total_blocks > 0) 
                    {
                        // update running total
                        node.total_blocks += child.total_blocks;
                    }
                    else
                    {
                        // remove empty nodes
                        node.children.pop_back();
                    }
                }
            }
        }

        if (node.total_blocks == 0 || 
            node.total_blocks == node.lod * node.lod * node.lod)
        {
            node.children.clear();
            // optimise search by removing empty or full nodes
            // total_blocks determines this with an empty array
        }
    }
    else                                // GENERATE BLOCKS DATA
    {
        // Generate bit cache for this node
        node.bits.clear();
        node.bits.resize(MIN_LOD * MIN_LOD);
        
        for (int z = 0; z < MIN_LOD; z++)
        {
            for (int y = 0; y < MIN_LOD; y++)
            {
                uint8_t cache_byte = 0;
                
                for (int x = MIN_LOD - 1; x >= 0; x--)
                {
                    Vector3 noise_pos = {
                        float(node.x + x),
                        float(node.y + y),
                        float(node.z + z)
                    };

                    float value = (1.0f + noise[0].noise.GetNoise(
                        noise_pos.x + noise[0].offset.x,
                        noise_pos.y + noise[0].offset.y,
                        noise_pos.z + noise[0].offset.z
                    )) / 2.0f;
                    bool block = value > noise[0].range.x && value < noise[0].range.y;

                    if ( block && noise.size() > 1) 
                    {
                        value = (1.0f + noise[1].noise.GetNoise(
                            noise_pos.x + noise[1].offset.x,
                            noise_pos.y + noise[1].offset.y,
                            noise_pos.z + noise[1].offset.z
                        )) / 2.0f;
                        if (value > noise[1].range.x && value < noise[1].range.y) 
                        {
                            block = false;
                        }
                    }

                    if (block) 
                    {
                        cache_byte |= (1 << x);
                        node.total_blocks++;
                    }
                }
                
                node.bits[z * MIN_LOD + y] = cache_byte;
            }
        }

        // nb. map.bias adjusts the bounds for empty or full chunks
        if (node.total_blocks <= bias) 
        {
            // remove empty node
            node.bits.clear();
            //node.bits.reserve(0);
            node.total_blocks = 0;
        }
        else if (node.total_blocks >= (MIN_LOD * MIN_LOD * MIN_LOD) - bias) 
        {
            // fully occupied node
            node.bits.clear(); // clear the data but keep the count
            //node.bits.reserve(0);
            node.total_blocks = MIN_LOD * MIN_LOD * MIN_LOD;
        }

        // nb. Although node.bits.clear() is used here. The memory will not
        // be assigned when the cache is pre-loaded.
    }
}

bool App::MapInfo::get_block(int x, int y, int z) 
{
    int root_index = roots.empty() ? -1 : 0;

    while (root_index < roots.size()) {
        OctreeNode& node = roots[root_index];
        
        if (x < node.x) return false;
        if (y < node.y) return false;
        if (z < node.z) return false;

        if (x < node.x + node.lod && 
            y < node.y + node.lod && 
            z < node.z + node.lod) 
        {
            return node.get_block(x, y, z);
        }

        root_index++;
    }
    return false;
}

void App::MapInfo::set_block(int x, int y, int z, bool bit)
{
    int root_index = roots.empty() ? -1 : 0;

    while (root_index < roots.size())
    {
        OctreeNode& node = roots[root_index];

        if (x < node.x) return;
        if (y < node.y) return;
        if (z < node.z) return;

        if (x < node.x + node.lod && 
            y < node.y + node.lod && 
            z < node.z + node.lod) 
        {
            node.set_block(x, y, z, bit);
            return;
        }
    }
}

bool OctreeNode::get_block(int x, int y, int z)
{
    if (lod == MIN_LOD)
    {
        if (bits.empty()) return total_blocks > 0;

        int byte_index = (y % MIN_LOD) * (z % MIN_LOD);
        int bit_index = 7 - (x % MIN_LOD);
        
        return (bits[byte_index] & (1 << bit_index)) != 0;
    }
    
    return false;
}

void OctreeNode::set_block(int x, int y, int z, bool bit)
{
    if (lod == MIN_LOD)
    {
        if (bits.empty())
        {
            bits.resize(MIN_LOD * MIN_LOD);
        }
        
        int byte_index = (y % MIN_LOD) * (z % MIN_LOD);
        int bit_index = 7 - (x % MIN_LOD);
        
        if (bit)
        {
            bits[byte_index] |= (1 << bit_index);
        }
        else
        {
            bits[byte_index] &= ~(1 << bit_index);
        }
    }
    else if (lod > MIN_LOD)
    {
        for (auto &node : children)
        {
            if (x < node.x + node.lod &&
                y < node.y + node.lod &&
                z < node.z + node.lod)
            {
                node.set_block(x, y, z, bit);
                break;
            }
        }
    }
}

// TODO: Need to look at the set and get block functions as at the moment
// they are optimised for a sorted array of root nodes.

}