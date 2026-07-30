#ifndef NMOCTANT_HPP
#define NMOCTANT_HPP

#include <vector>

namespace NM {
struct Octant
{
    int lod = -1; // thread can find octant with this lod to be processed
    struct {int X, Y, Z; } pos;

    std::vector<Octant *> octants;
    int blocks;
    unsigned char *data;

    void Init(int _lod, int x, int y, int z);
    void Process();
    void Split();
    void GenerateDataBuffer();
};
};

#endif