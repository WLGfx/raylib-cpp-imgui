#include "FastNoiseLite.h"
#include "NM.hpp"

#include <iostream>
#include <mutex>
#include <ostream>
#include <thread>

NM::Area::Area() 
{
    // TODO: Initialize resources

    start_threads();
}

NM::Area::~Area() 
{
    stop_threads();
}

void NM::Area::start_threads() 
{
    for (int i = 0; i < thread_count; i++) 
    {
        std::thread *thread = new std::thread(&NM::Area::BuildCacheThreadFunction, this, i);
        threads.push_back(thread);
    }
}

void NM::Area::stop_threads() 
{
    thread_exit = true;
    
    for (std::thread *thread : threads) 
    {
        if (thread->joinable()) 
        {
            thread->join();
        }
        
        delete thread;
    }
    
    threads.clear();
    thread_exit = false;
}

void NM::Area::BuildCache() 
{
    if (test_mode) 
    {
        roots.front()->Process();
        return;
    }

    mutex.lock();
    bool busy = octant_index < roots.size();
    mutex.unlock();
    
    if (busy) 
    {
        std::cout << "Area is busy" << std::endl;
        return;
    }

    std::cout << "Building cache... " << roots.size() << " octants" << std::endl << std::flush;

    octant_index = 0;
}

void NM::Area::BuildCacheThreadFunction(NM::Area *area, int thread_index) 
{
    Octant *octant = nullptr;

    do {
        octant = area->GetNextOctant();

        if (octant != nullptr) 
        {
            octant->Process();
            
            if (octant->lod == area->max_lod)
                std::cout << "Processed {" 
                    << octant->pos.X << ", " << octant->pos.Y << ", " << octant->pos.Z 
                    << "} with lod " << octant->lod << " and " 
                    << octant->blocks << " blocks " << octant->blocks / 3 / 1024
                    << "kb" << std::endl << std::flush;
        }
        // sleep for 10 milliseconds
        
    } while (octant != nullptr);

    std::cout << "Thread " << thread_index << " finished" << std::endl;
}

NM::Octant *NM::Area::GetNextOctant() 
{
    mutex.lock();

    if (octant_index < roots.size()) 
    {
        Octant *octant = roots[octant_index];
        octant_index++;

        mutex.unlock();

        return octant;
    }

    mutex.unlock();

    return nullptr;
}
/*
void NM::Area::GetExtents() 
{
    roots.clear();
    
    min_extents.X = min_extents.Y = min_extents.Z = 0;
    max_extents.X = max_extents.Y = max_extents.Z = 0;

    min_lod = lods[lod_indices[0]];
    max_lod = lods[lod_indices[1]];

    for (NM::Shape &shape : shapes) 
    {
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

    int oct_count_x = (max_extents.X - min_extents.X) / max_lod + 1;
    int oct_count_y = (max_extents.Y - min_extents.Y) / max_lod + 1;
    int oct_count_z = (max_extents.Z - min_extents.Z) / max_lod + 1;

    for (int z = 0; z < oct_count_z; z++) 
    {
        for (int y = 0; y < oct_count_y; y++) 
        {
            for (int x = 0; x < oct_count_x; x++) 
            {
                NM::Octant *octant = new NM::Octant();

                octant->Init(this, max_lod, min_extents.X + x * max_lod, min_extents.Y + y * max_lod, min_extents.Z + z * max_lod);
                roots.push_back(octant);
            }
        }
    }
    std::cout << "Area initialized with " << roots.size() << " octants - "
              << "Min extents: " << min_extents.X << ", " << min_extents.Y << ", " << min_extents.Z
              << " - Max extents: " << max_extents.X << ", " << max_extents.Y << ", " << max_extents.Z << std::endl;
}*/

uint8_t *NM::Area::GetDataPool() 
{
    uint8_t *data;
    pool_mutex.lock();

    if (pool.size() > 0) 
    {
        data = pool.back();
        pool.pop_back();
    } 
    else 
    {
        data = new uint8_t[min_lod * min_lod * min_lod];
    }

    pool_mutex.unlock();
    return data;
}

void NM::Area::ReturnDataPool(uint8_t *data) 
{
    pool_mutex.lock();
    pool.push_back(data);
    pool_mutex.unlock();
}

/*bool NM::Area::GetNoisePoint(int x, int y, int z) {
    bool bit = false, result = false;
    float value, xc, yc, zc;

    for (NM::Shape& shape : shapes) 
    {
        if (x < shape.pos.X || x >= shape.pos.X + shape.size.X ||
            y < shape.pos.Y || y >= shape.pos.Y + shape.size.Y ||
            z < shape.pos.Z || z >= shape.pos.Z + shape.size.Z) 

            return false;

        value = shape.noise.GetNoise((float)x, (float)y, (float)z);

        // TODO: Fix curves

        result = value > shape.min_range && value < shape.max_range;

        if (result) 
        {
            if (shape.block_add) bit = result;
            else bit = false;
        }

        //if (shape.block_add) bit = result;
        //else if (result) bit = false; 
    }
    
    return bit;
}*/


