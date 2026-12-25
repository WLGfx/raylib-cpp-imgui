#ifndef WL_CACHE_HPP
#define WL_CACHE_HPP

#include <cstdint>
namespace wl {

struct ChunkBits {
    uint8_t *data = nullptr;
    uint32_t lod = 0; //
};

struct CacheManager {

};

//CacheManager manager;

} // namespace wl

#endif