#ifndef NMNOISE_HPP
#define NMNOISE_HPP

#include "../FastNoiseLite.h"

namespace NM {
struct Noise
{
    FastNoiseLite                   noise;

    struct { float x, y, z; }       offset;
    
    int                             seed=1337;
    float                           freq=0.02f;
    //FastNoiseLite::NoiseType        noise_type;
    int                             noise_type_index;
    //FastNoiseLite::RotationType3D   rotation_type;
    int                             rotation_type_index;
    //FastNoiseLite::FractalType      fractal_type;
    int                             fractal_type_index;
    int                             octaves=3;
    float                           lacunarity=2.0f;
    float                           gain=0.5f;
    float                           weighted_strength=0.0f;
    float                           ping_pong_strength=0.0f;
    //FastNoiseLite::CellularDistanceFunction cellular_distance_function;
    int                             cell_distance_index;
    //FastNoiseLite::CellularReturnType cellular_return_type;
    int                             cell_return_index;
    float                           cell_jitter=1.0f;
    //FastNoiseLite::DomainWarpType   domain_warp_type;
    int                             domain_warp_type_index;
    float                           domain_warp_amp=1.0f;

    //void Set();
};
};

#endif
