#include "App.h"

namespace wl {

const char* noise_type_names[3] = {
    "Add",
    "Remove",
    "Invert"
};

size_t Octree::Chunks::get_chunk() 
{
    if (free.empty()) {
        data.emplace_back();
        return data.size() - 1;
    }
    size_t index = free.back();
    free.pop_back();
    return index;
}

void Octree::Chunks::put_chunk(size_t index) 
{
    free.push_back(index);
}



}

