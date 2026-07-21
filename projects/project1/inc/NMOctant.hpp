#ifndef NMOCTANT_HPP
#define NMOCTANT_HPP

#include <vector>
#include <cstdint>


class NMArea;

struct Vector3I {
    int X, Y, Z;
};

class NMOctant {
public:
    int lod;
    Vector3I pos;

    std::vector<NMOctant *> octants;
    int blocks;
    uint8_t *data;

    NMArea *area;

    void Init(NMArea *_area, int _lod, int x, int y, int z);
    void Process();
    void Split();
    void GenerateDataBuffer();
};

#endif // NMOCTANT_HPP
