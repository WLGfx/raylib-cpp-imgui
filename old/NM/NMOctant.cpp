#include "NM.hpp"
//#include <iostream>

void NM::Octant::Init(int _lod, int x, int y, int z) 
{
    lod = _lod;
    pos.X = x;
    pos.Y = y;
    pos.Z = z;
}

/*void NM::Octant::Process()
{
    blocks = 0;
    
    if (lod > area->min_lod) Split();
    else GenerateDataBuffer();

    //if (lod == area->max_lod)
    //    std::cout << "Processed octant at " << pos.X << ", " << pos.Y << ", " << pos.Z << " with lod " << lod << " and " << blocks << " blocks" << std::endl;
}

void NM::Octant::Split() 
{
    int half_lod = lod / 2;
    for (int z = 0; z < 2; z++) 
    {
        for (int y = 0; y < 2; y++) 
        {
            for (int x = 0; x < 2; x++) 
            {
                NM::Octant *octant = new NM::Octant();
                octant->Init(area, half_lod, pos.X + x * half_lod, pos.Y + y * half_lod, pos.Z + z * half_lod);
                octants.push_back(octant);
                octant->Process();
            }
        }
    }

    int empty = 0, full = 0;

    for (NM::Octant *octant : octants) 
    {
        if (octant->blocks == 0) 
            empty++;
        else if (octant->blocks == octant->lod * octant->lod * octant->lod) 
            full++;

        blocks += octant->blocks;
    }

    if (empty == 8) 
    {
        for (NM::Octant *octant : octants) 
        {
            delete octant;
        }
        octants.clear();
    }
    // NO! leave the octants intact, octant.data is null anyway
    else if (full == 8) 
    {
        for (NM::Octant *octant : octants) 
        {
            delete octant;
        }
        octants.clear();
    }
}*/

/*void NM::Octant::GenerateDataBuffer() 
{
    blocks = 0;

    uint8_t *data = area->GetDataPool();

    int loda = area->min_lod;

    for (int z = 0; z < loda; z++)
    {
        for (int y = 0; y < loda; y++)
        {
            for (int x = 0; x < loda; x += 8)
            {
                int posx = pos.X + x;
                int posy = pos.Y + y;
                int posz = pos.Z + z;
                
                int index = (x >> 3) + y * loda + z * loda * loda;
                uint8_t bits = 0;

                for (int bit = 0; bit < 8; bit++)
                {
                    bool block = area->GetNoisePoint(posx + bit, posy, posz);

                    if (block)
                    {
                        blocks++;
                        bit |= 128 >> bit;
                    }

                    data[index] = bits;
                }
            }
        }
    }

    if (blocks <= area->filter) // empty
    {
        area->ReturnDataPool(data);
        data = nullptr;
        blocks = 0;
    }
    else if (blocks >= loda * loda * loda - area->filter)
    {
        area->ReturnDataPool(data);
        data = nullptr;
        blocks = loda * loda * loda;
    }
}*/


