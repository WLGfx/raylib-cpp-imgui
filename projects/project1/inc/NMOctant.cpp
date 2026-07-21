#include "NMOctant.hpp"

void NMOctant::Init(NMArea *_area, int _lod, int x, int y, int z) {
    area = _area;
    lod = _lod;
    pos.X = x;
    pos.Y = y;
    pos.Z = z;
}

void NMOctant::Process(){
    blocks = 0;

    if (lod > area->min_lod) Split();
    else GenerateDataBuffer();
}

void NMOctant::Split() {
    int half_lod = lod / 2;
    for (int z = 0; z < 2; z++) {
        for (int y = 0; y < 2; y++) {
            for (int x = 0; x < 2; x++) {
                NMOctant *octant = new NMOctant();
                octant->Init(area, half_lod, pos.X + x * half_lod, pos.Y + y * half_lod, pos.Z + z * half_lod);
                octants.push_back(octant);
                octant->Process();
            }
        }
    }

    int empty = 0, full = 0;

    for (NMOctant *octant : octants) {
        if (octant->blocks == 0) 
            empty++;
        else if (octant->blocks == octant->lod * octant->lod * octant->lod) 
            full++;

        blocks += octant->blocks;
    }

    if (empty == 8) {
        for (NMOctant *octant : octants) {
            delete octant;
        }
        octants.clear();
    } /*else if (full == 8) {
        for (NMOctant *octant : octants) {
            delete octant;
        }
        octants.clear();
    }*/
}

void NMOctant::GenerateDataBuffer() {
    // TODO
}

