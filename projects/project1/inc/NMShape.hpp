#ifndef NMSHAPE_HPP
#define NMSHAPE_HPP

#include <raylib-cpp.hpp>
#include "FastNoiseLite.h"

class Vector3I { int X, Y, Z; };
class Curve {};

// Map information, position and size
class NMShape {
public:
    NMShape() {}
    ~NMShape() {}

    float min_range = 0.01f, max_range = 0.99f;
    bool block_add = true;
    Curve curve_x, curve_y, curve_z;
    Vector3I pos, size;
    FastNoiseLite noise;
};

#endif // NMSHAPE_HPP