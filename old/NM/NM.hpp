#ifndef NM_HPP
#define NM_HPP

#include <raylib.h>

/*namespace NM {
    struct Octant; // forward decl
    struct Vector3I { int X, Y, Z; };
    struct Shape;
    struct Area;
    struct Curve;
    struct Noise;
}*/

#include "NMShape.hpp"
#include "NMArea.hpp"
#include "NMNoise.hpp"
#include "NMCurve.hpp"

#define LODX (2000)
#define LODY (250)
#define LODZ (500)

// Namespace for project1 classes (to be used in future especially)

//                      Shape


//                      Area


//                      Octant



//                      Curve





//                      UI

/*struct _UI_MAIN 
{
    NM::Area    area;   // Main data structures
    NM::Shape   shape;

    std::vector<NM::Noise> noise;
    int noise_index = -1;

    void draw();
    void draw_nmarea();
    void draw_shape();
    void draw_noise();

    void set_noise(int index);

private:
    //const char *text_min_extents = "Min extents: ";
    //const char *text_max_extents = "Max extents: ";

    float ui_zoom = 1.5f;

    const char *lod_list[10] = { "8", "16", "32", "64", "128", "256", "512", "1024", "2048", "4096" };

    const char *noise_type_list[5] = { "Value", "Perlin", "Simplex", "Simplex Smooth", "Cellular" };
    const FastNoiseLite::NoiseType noise_type_values[5] = { 
        FastNoiseLite::NoiseType_Value, 
        FastNoiseLite::NoiseType_Perlin, 
        FastNoiseLite::NoiseType_OpenSimplex2, 
        FastNoiseLite::NoiseType_OpenSimplex2S, 
        FastNoiseLite::NoiseType_Cellular 
    };

    const char *rotation_type_list[3] = { "None", "Improve XY Plance", "Improve XZ Plance" };
    const FastNoiseLite::RotationType3D rotation_type_values[3] = { 
        FastNoiseLite::RotationType3D_None, 
        FastNoiseLite::RotationType3D_ImproveXYPlanes, 
        FastNoiseLite::RotationType3D_ImproveXZPlanes 
    };

    const char *fractal_type_list[5] = { "None", "FBM", "Ridged", "Ping Pong", "Domain Warp Independent" };
    const FastNoiseLite::FractalType fractal_type_values[5] = { 
        FastNoiseLite::FractalType_None, 
        FastNoiseLite::FractalType_FBm, 
        FastNoiseLite::FractalType_Ridged, 
        FastNoiseLite::FractalType_PingPong, 
        FastNoiseLite::FractalType_DomainWarpIndependent 
    };

    const char *cell_distance_list[4] = { "Euclidean", "EuclideanSq", "Manhattan", "Hybrid" };
    const FastNoiseLite::CellularDistanceFunction cell_distance_values[4] = { 
        FastNoiseLite::CellularDistanceFunction_Euclidean, 
        FastNoiseLite::CellularDistanceFunction_EuclideanSq, 
        FastNoiseLite::CellularDistanceFunction_Manhattan, 
        FastNoiseLite::CellularDistanceFunction_Hybrid 
    };

    const char *cell_return_list[4] = { "Cell Value", "Distance", "Distance 2", "Distance 2 Add" };
    const FastNoiseLite::CellularReturnType cell_return_values[7] = { 
        FastNoiseLite::CellularReturnType_CellValue, 
        FastNoiseLite::CellularReturnType_Distance, 
        FastNoiseLite::CellularReturnType_Distance2, 
        FastNoiseLite::CellularReturnType_Distance2Add,
        FastNoiseLite::CellularReturnType_Distance2Sub,
        FastNoiseLite::CellularReturnType_Distance2Mul,
        FastNoiseLite::CellularReturnType_Distance2Div
    };

    const char *domain_warp_type_list[3] = { "None", "OpenSimplex2", "OpenSimplex2Reduced" };
    const FastNoiseLite::DomainWarpType domain_warp_type_values[3] = { 
        FastNoiseLite::DomainWarpType_BasicGrid, 
        FastNoiseLite::DomainWarpType_OpenSimplex2, 
        FastNoiseLite::DomainWarpType_OpenSimplex2Reduced 
    };

    bool show_noise_image_flag = true;

    int fps_cap = 60; // >0 = value capped at
};*/

#endif // NM_HPP