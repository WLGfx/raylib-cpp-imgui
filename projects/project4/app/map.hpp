#ifndef WL_MAP_HPP
#define WL_MAP_HPP

#include <cstdint>
#include <raylib.h>
#include <string>
#include <vector>
#include "FastNoiseLite.h"

#include "curves.hpp"

/*  Now the question is whether to store each block as a bit or bits.
    Nah, the smaller the better. They can be fetched as a byte per block
    afterwards. That leaves the MIN lod shift would be 8 to a byte,
    after that in muliples of bytes. Keeping in mind multiple chunks
    and being cache friendly.
    The entire view starts at 0,0,0

    8^3/8 = 64 bytes        8^3 = 512 bytes
    16^3/8 = 512 bytes      16^3 = 4096 bytes
    32^3/8 = 4096 bytes     32^3 = 32768 bytes 32kb
    64^3/8 = 32768 bytes    64^3 = 262144 bytes 256kb
                            128^3 = 2048kb 2mb
                            256^3 = 16384kb 16mb
                            512^3 = 128mb
                            1024^3 = 1024mb

    512^3 at 128mb per quadrant isn't too bad...
    8 octants = 1024mb

    what each byte (voxel) contains
    bit info
    0   xneg face -+
    1   xpos       |
    2   yneg       |
    3   ypos       |
    4   zneg       | do i need these?
    5   zpos      -+
    6   // maybe 1 empty and 3 block types
    7
    or
    0   -+
    1    | tile id 0-127
    2    |
    3    |
    4    |
    5    |
    6   -+
    7   block or empty

    type (example type settings)
    00 empty
    01 water
    10 soft ground
    11 hard ground

    Initialise
    1   cpu/gpu cache data

    On the fly updates
    1   track grid updates
        a   trigger cleanup
        b   trigger update

    compute idea

    main () {
        sample surroundind if block exists and set faces
    }

    Instanced rendering always takes up the max amount of spatial space (AABB)

    Using minimun chunk lod as 8

    Grid positions:

    Binary representation

        Bottom      Top         or Negative/Positive, -half_lod, etc
      Y +---+---+ Y +---+---+
        |010|011|   |110|111|
        +---+---+   +---+---+
        |000|001|   |100|101|
        +---+---+   +---+---+
       /       X           X

    Bit 0 = X axis
    Bit 1 = Y axis
    Bit 2 = Z axis

    Bit         Bit
    0   1       16  65536
    1   2       17  131072  (128kb)
    2   4       18  262144  (256kb)
    3   8       19  524288  (512kb)
    4   16      20  1048576 (1024kb)
    5   32      21  2097152 (2048kb)
    6   64      22          4096kb
    7   128     23          8192kb
    8   256     24          16384kb
    9   512     25          32768kb
    10  1024    26          65536kb
    11  2048    27          131072kb    1mb
    12  4096    28                      2mb
    13  8192    29                      4mb
    14  16384   30                      8mb
    15  32768   31                      16mb

    bit
    32  32mb            40
    33  64mb            41
    34  128mb            42
    35  256mb            43
    36  512mb            44
    37  1024mb
    38  2gb
    39  4gb

    40
    41

    To offset from 0, 0, 0 use negative half lod

    NB. This propagates all the way down the ^2 bit number
    NB++. However in this case I am using 64 bit unsigned integers

    minimum LOD is 64

    64 ^ 3     = 262144 (bit 18) 256kb
    64 ^ 3 / 8 = 32768  (bit 15) 32kb

    1mb = 4 * 256kb

    8 * 32kb = 256kb

    8192k
    |           512k
    |           |        65536
    |           |        |     16384
    |           |        |     |  8192     1024  256   64
    |           |        |  +  |  |        |     |     |
    7  6  5  4  3  2  1  0  7  6  5  4  3  2  1  0  7  6  5  4  3  2  1  0
    1  1  1  1  1  1  1  1  F  E  D  C  B  A  9  8

    NB: I was also considering 2^3 or 8 bits per chunk,
        but that would be 8x the size of the data and not
        very cache friendly. So I will stick with 1 bit
        per voxel for now.
    
    What can I fit into a bit pattern

    voxel type 2 bits 0 to 3
        0       empty / air
        1       solid
        2       fluid
        3       gas
    Empty/Air (velocity)
    */

namespace wl {

    #define LOD_BYTES 2
    // Bytes used per axis (ie 2 x 8, 16 bits)

    struct vec2i { int x, y; };
    struct vec3i { int x, y, z; };

    struct MapNoise
    {
        FastNoiseLite noise;
        float         height = 0.8f; // height multiplier

        bool          flags = true; // bit 0 add/remove 1/0
        std::vector<CurveType> curves;
    };

    struct Octant
    {
        Octant();
        ~Octant();

        void set_voxel(int x, int y, int z);
        bool clear_voxel(int x, int y, int z); // result 0 if empty
        bool get_voxel(int x, int y, int z);

        vec3i   offset;
        int32_t lod;

        // 1 bit 8 chunk flags 1=full 0=empty
        // great for LOD and culling, finer detail in child octants
        uint8_t bit_flags;

        Octant *children[8] = { nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr };
        Octant *parent = nullptr;
        uint8_t *cache = nullptr; // persistant cache (stored to disk)
    };

    #define LOD_MIN 8

    struct Map
    {
        Map();
        ~Map();

        void init();
        void cleanup();

        bool get_voxel(int x, int y, int z);
        void set_voxel(int x, int y, int z, bool voxel);

        // path to save cache data
        std::string           path;

        // noise generators for the map
        std::vector<MapNoise> noise;

        // map extents (in power of 2)
        vec3i                 size = { 2048, 1024, 2048 };
        vec3i                 size_shift = { 11, 10, 11 }; // size in power of 2 (2^x)

        // octants for the map
        Octant                *root;
    };

    /* My TODO list...
    1. Implement a method to save the octant tree to disk and load it back into memory.
    2. Implement a method to generate the octant tree based on the noise generators and the map extents.
    3. Implement a method to update the octant tree based on the camera position and the LOD settings.
    4. Implement a method to render the octant tree using instanced rendering and frustum culling.
    5. Implement a method to handle user input and modify the octant tree (add/remove voxels).
    6. Implement a method to visualize the octant tree and the LOD levels in the editor.
    7. To think about the above in the main TODO list.
    8. Implement a method to move chunks of the octant tree from one position to another (for streaming).
    9. Implement a method to clear the local cache when the camera moves too far away

    */

} // namespace wl


#endif