#ifndef NM_SHAPE_H
#define NM_SHAPE_H

#include <vector>
#include "NMCurve.hpp"
#include "NMNoise.hpp"

namespace NM {
struct Shape 
{
    struct { int x, y, z; }
        pos = { -500, -200, -500 },
        size = { 1000, 500, 1000};

    struct { float min, max; }
        range = { 0.1f, 0.4f };

    float    min_range = 0.6f, 
             max_range = 0.8f;

    bool     block_add = true;

    std::vector<Curve> curves[3];

    NM::Noise noise;
};
};

#endif // NM_SHAPE_H