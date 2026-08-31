#include "map.hpp"
#include <cstdint>
#include <imgui.h>
#include <raylib.h>
#include <raymath.h>

namespace WL {

MeshData::~MeshData() {
    if (mesh) {
        delete mesh;
        mesh = nullptr;
    }
}

void MeshData::upload() {
    if (!mesh) {
        mesh = new Mesh();
    }

    // create mesh
    bzero(mesh, sizeof(Mesh));

    mesh->vertexCount = vertices.size();
    mesh->triangleCount = vertices.size() / 3;
    mesh->vertices = (float*)vertices.data();
    mesh->texcoords = (float*)uvs.data();
    mesh->normals = (float*)normals.data();
    //mesh->indices = (unsigned short*)indices.data();
    //mesh->texcoords2 = mesh->tangents = mesh->animNormals = mesh->animVertices = mesh->boneWeights = nullptr;
    
    UploadMesh(mesh, false);
    uploaded = true;
}

void MeshData::unload() {
    if (uploaded) {
        UnloadMesh(*mesh);
    }
    if (mesh) {
        delete mesh;
        mesh = nullptr;
    }
    uploaded = false;
}

void _add_x_face(MeshData &m, float x, float y, float z, bool neg) {
    float xn = neg ? -1.0f : 1.0f;
    // first triangle
    m.vertices.push_back({x, y,     z});
    m.vertices.push_back({x, y + 1, z});
    m.vertices.push_back({x, y + 1, z + 1});
    // second triangle
    m.vertices.push_back({x, y,     z + 1});
    m.vertices.push_back({x, y + 1, z + 1});
    m.vertices.push_back({x, y,     z});
    // normals
    m.normals.push_back({xn, 0, 0});
    m.normals.push_back({xn, 0, 0});
    m.normals.push_back({xn, 0, 0});
    m.normals.push_back({xn, 0, 0});
    m.normals.push_back({xn, 0, 0});
    m.normals.push_back({xn, 0, 0});
    // uvs
    m.uvs.push_back({0, 0});
    m.uvs.push_back({1, 0});
    m.uvs.push_back({1, 1});
    m.uvs.push_back({0, 0});
    m.uvs.push_back({1, 1});
    m.uvs.push_back({0, 1});
    // indices
    m.indices.push_back(m.vertices.size() - 6);
    m.indices.push_back(m.vertices.size() - 5);
    m.indices.push_back(m.vertices.size() - 4);
    m.indices.push_back(m.vertices.size() - 3);
    m.indices.push_back(m.vertices.size() - 2);
    m.indices.push_back(m.vertices.size() - 1);
}

void _add_y_face(MeshData &m, float x, float y, float z, bool neg) {
    float yn = neg ? -1.0f : 1.0f;
    // first triangle
    m.vertices.push_back({x,     y, z});
    m.vertices.push_back({x + 1, y, z});
    m.vertices.push_back({x + 1, y, z + 1});
    // second triangle
    m.vertices.push_back({x,     y, z + 1});
    m.vertices.push_back({x + 1, y, z + 1});
    m.vertices.push_back({x,     y, z});
    // normals
    m.normals.push_back({0, yn, 0});
    m.normals.push_back({0, yn, 0});
    m.normals.push_back({0, yn, 0});
    m.normals.push_back({0, yn, 0});
    m.normals.push_back({0, yn, 0});
    m.normals.push_back({0, yn, 0});
    // uvs
    m.uvs.push_back({0, 0});
    m.uvs.push_back({1, 0});
    m.uvs.push_back({1, 1});
    m.uvs.push_back({0, 0});
    m.uvs.push_back({1, 1});
    m.uvs.push_back({0, 1});
    // indices
    m.indices.push_back(m.vertices.size() - 6);
    m.indices.push_back(m.vertices.size() - 5);
    m.indices.push_back(m.vertices.size() - 4);
    m.indices.push_back(m.vertices.size() - 3);
    m.indices.push_back(m.vertices.size() - 2);
    m.indices.push_back(m.vertices.size() - 1);
}

void _add_z_face(MeshData &m, float x, float y, float z, bool neg) {
    float zn = neg ? -1.0f : 1.0f;
    // first triangle
    m.vertices.push_back({x,     y,     z});
    m.vertices.push_back({x + 1, y,     z});
    m.vertices.push_back({x + 1, y + 1, z});
    // second triangle
    m.vertices.push_back({x,     y,     z});
    m.vertices.push_back({x + 1, y + 1, z});
    m.vertices.push_back({x,     y + 1, z});
    // normals
    m.normals.push_back({0, 0, zn});
    m.normals.push_back({0, 0, zn});
    m.normals.push_back({0, 0, zn});
    m.normals.push_back({0, 0, zn});
    m.normals.push_back({0, 0, zn});
    m.normals.push_back({0, 0, zn});
    // uvs
    m.uvs.push_back({0, 0});
    m.uvs.push_back({1, 0});
    m.uvs.push_back({1, 1});
    m.uvs.push_back({0, 0});
    m.uvs.push_back({1, 1});
    m.uvs.push_back({0, 1});
    // indices
    m.indices.push_back(m.vertices.size() - 6);
    m.indices.push_back(m.vertices.size() - 5);
    m.indices.push_back(m.vertices.size() - 4);
    m.indices.push_back(m.vertices.size() - 3);
    m.indices.push_back(m.vertices.size() - 2);
    m.indices.push_back(m.vertices.size() - 1);
}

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

void write_string(std::ofstream &file, const char* value) {
    file.write(value, strlen(value) + 1); // for 0 byte
}

void read_string(std::ifstream &file, char* buffer, size_t buffer_size) {
    char c;
    size_t i = 0;
    while (i < buffer_size && file.get(c) && c != '\0') {
        buffer[i++] = c;
    }
    buffer[i] = '\0';
}


} // namespace

// 18th sept Matt