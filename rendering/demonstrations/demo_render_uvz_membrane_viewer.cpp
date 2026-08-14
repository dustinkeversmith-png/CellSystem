#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <memory>

#include "framework/render_types.hpp"
#include "framework/render_math.hpp"
#include "framework/camera.hpp"
#include "framework/mesh_generator.hpp"
#include "framework/gl_renderer.hpp"
#include "framework/glfw_window.hpp"
#include "math/uv_math.hpp"

void printHeader(const std::string& title) {
    std::cout << "\n" << std::string(92, '=') << "\n";
    std::cout << "  " << title << "\n";
    std::cout << std::string(92, '=') << "\n";
}

int main() {
    printHeader("DEMONSTRATION: 3D UVZ MEMBRANE DISPLACEMENT SURFACE GLFW VIEWER");

    std::cout << "Description (Reference: rendering/demonstrations/README.md):\n";
    std::cout << "  Interactive GLFW 3D window demonstrating 3D parametric rendering of continuous UVZ\n";
    std::cout << "  membrane displacement fields, projecting deformation surfaces with heatmaps and orbit controls.\n\n";

    // 1. Define Multiple Distinct Continuous Membrane Displacement Functions
    std::vector<UVZFunction> membrane_fields = {
        UVZFunction::TectorialMembraneShear(0.90f, 1.6f),
        UVZFunction::Uniform(0.50f),
        UVZFunction::AmpullaryEndolymphDrag(5.0f),
        UVZFunction::Collision(0.85f, 1.2f)
    };

    std::vector<RenderEngine::RenderMesh> meshes;
    for (size_t idx = 0; idx < membrane_fields.size(); ++idx) {
        meshes.push_back(RenderEngine::MeshGenerator::generateUVZParametricSurface(
            membrane_fields[idx],
            UVBounds(0.0f, 0.0f, 1.0f, 1.0f),
            25, 25,
            25.0f,
            8.0f
        ));
    }

    std::cout << "1. Prepared 3D Parametric Heightfield Meshes:\n";
    for (size_t idx = 0; idx < membrane_fields.size(); ++idx) {
        std::cout << "  [" << (idx + 1) << "] Field: " << std::left << std::setw(38) << membrane_fields[idx].getName()
                  << " | Vertices: " << std::setw(6) << meshes[idx].getVertexCount()
                  << " | Triangles: " << std::setw(6) << meshes[idx].getTriangleCount() << "\n";
    }

    // 2. Launch Interactive GLFW Window Application
    std::cout << "\n2. Launching GLFW 3D Membrane Field Viewer Window:\n";
    RenderEngine::GLFWWindowApp app("UVZ Membrane Displacement Field 3D Viewer", 1280, 720);
    app.getCamera().applyPreset(RenderEngine::Camera3D::PresetView::Isometric, 20.0f, 10.0f);

    app.run([&](RenderEngine::GLRenderer& renderer, RenderEngine::Camera3D& cam) {
        // Render primary tectorial shear membrane field
        if (!meshes.empty()) {
            renderer.renderMesh(meshes[0]);
        }
    });

    std::cout << "  [View Completed]: Eye is at (" << app.getCamera().getEyePosition().x << ", "
              << app.getCamera().getEyePosition().y << ", " << app.getCamera().getEyePosition().z << ")\n";

    printHeader("UVZ MEMBRANE VIEWER DEMONSTRATION COMPLETE");
    return 0;
}
