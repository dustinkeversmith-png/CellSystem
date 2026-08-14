#pragma once
#include <string>
#include <vector>
#include <iostream>

namespace RenderEngine {

struct ColorRGBA {
    float r{1.0f}, g{1.0f}, b{1.0f}, a{1.0f};
    ColorRGBA() = default;
    ColorRGBA(float red, float green, float blue, float alpha = 1.0f)
        : r(red), g(green), b(blue), a(alpha) {}

    static ColorRGBA Gold()        { return {0.95f, 0.85f, 0.20f, 1.0f}; }
    static ColorRGBA Cyan()        { return {0.20f, 0.85f, 0.90f, 1.0f}; }
    static ColorRGBA Amber()       { return {0.90f, 0.55f, 0.15f, 1.0f}; }
    static ColorRGBA Purple()      { return {0.70f, 0.30f, 0.85f, 1.0f}; }
    static ColorRGBA Emerald()     { return {0.20f, 0.80f, 0.40f, 1.0f}; }
    static ColorRGBA Ruby()        { return {0.90f, 0.25f, 0.30f, 1.0f}; }
    static ColorRGBA DeepBlue()    { return {0.15f, 0.30f, 0.75f, 1.0f}; }
    static ColorRGBA Silver()      { return {0.75f, 0.80f, 0.85f, 1.0f}; }
    static ColorRGBA White()       { return {1.0f, 1.0f, 1.0f, 1.0f}; }
    static ColorRGBA DarkSlate()   { return {0.10f, 0.12f, 0.15f, 1.0f}; }
};

struct Vertex3D {
    float x{0.0f}, y{0.0f}, z{0.0f};       // Cartesian coordinates (um)
    float nx{0.0f}, ny{0.0f}, nz{1.0f};    // Surface normal vector
    float u{0.0f}, v{0.0f};                // Parametric UV coordinates
    float r{1.0f}, g{1.0f}, b{1.0f}, a{1.0f}; // RGBA Color
};

class RenderMesh {
public:
    std::string name{"Generic Mesh"};
    std::vector<Vertex3D> vertices{};
    std::vector<unsigned int> indices{};
    bool is_wireframe{false};

    RenderMesh() = default;
    explicit RenderMesh(const std::string& mesh_name) : name(mesh_name) {}

    void addVertex(const Vertex3D& v) {
        vertices.push_back(v);
    }

    void addTriangle(unsigned int i0, unsigned int i1, unsigned int i2) {
        indices.push_back(i0);
        indices.push_back(i1);
        indices.push_back(i2);
    }

    void addLine(unsigned int i0, unsigned int i1) {
        indices.push_back(i0);
        indices.push_back(i1);
    }

    size_t getVertexCount() const { return vertices.size(); }
    size_t getTriangleCount() const { return indices.size() / 3; }
    size_t getBufferSizeInBytes() const { return vertices.size() * sizeof(Vertex3D); }
    size_t getIndexBufferSizeInBytes() const { return indices.size() * sizeof(unsigned int); }

    void clear() {
        vertices.clear();
        indices.clear();
    }
};

} // namespace RenderEngine
