#include "map.hpp"

namespace WL {

void write_i32(std::ofstream &file, int32_t value) {
    file.write(reinterpret_cast<const char*>(&value), sizeof(int32_t));
}

int32_t read_i32(std::ifstream &file) {
    int32_t value;
    file.read(reinterpret_cast<char*>(&value), sizeof(int32_t));
    return value;
}

void write_f32(std::ofstream &file, float value) {
    file.write(reinterpret_cast<const char*>(&value), sizeof(float));
}

float read_f32(std::ifstream &file) {
    float value;
    file.read(reinterpret_cast<char*>(&value), sizeof(float));
    return value;
}

void Map::write_noise_to_file(FastNoiseLite *noise, const char *filename) {
    std::ofstream file(filename, std::ios::binary);
    if (!file) {
        return;
    }
    
    //write_i32(file, noise->GetNoise(0, 0));
}

} // namespace

// 18th sept Matt