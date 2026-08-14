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

#include "cell/cell.hpp"
#include "cell/builder/cell_builder.hpp"

void printHeader(const std::string& title) {
    std::cout << "\n" << std::string(92, '=') << "\n";
    std::cout << "  " << title << "\n";
    std::cout << std::string(92, '=') << "\n";
}

int main() {
    printHeader("DEMONSTRATION: 3D SOMA CYLINDER & INTERNAL NUCLEUS GLFW VIEWER");

    std::cout << "Description (Reference: rendering/demonstrations/README.md):\n";
    std::cout << "  Interactive GLFW 3D window demonstrating rendering of the cylindrical soma membrane\n";
    std::cout << "  and internal nucleus parameterized by somatic height, diameter, radius, and nuclear envelope state.\n\n";

    // 1. Construct a Model Auditory Sensory Hair Cell
    Cell hair_cell = CellBuilder()
        .named("Auditory Inner Hair Cell")
        .withPosition(0.5f, 0.5f)
        .withConfiguration(CellStructuralConfiguration::InnerHairCellConfig(0.5f))
        .withApicalHairSurface("Apical Surface", UVBounds(0.0f, 0.85f, 1.0f, 1.0f), 20, 5.0f, 0.003f, 1.0f)
        .withLateralSurface("Lateral Wall", UVBounds(0.0f, 0.15f, 1.0f, 0.85f))
        .withRibbonSynapse("Basal Synapse", UVBounds(0.0f, 0.0f, 1.0f, 0.15f))
        .build();

    float height = hair_cell.getCellLength_um();
    float diameter = hair_cell.getCellDiameter_um();
    float radius = diameter * 0.5f;

    std::cout << "1. Cell Geometric Parameters:\n";
    std::cout << "  - Cell Name: " << hair_cell.getName() << "\n";
    std::cout << "  - Soma Height: " << height << " um\n";
    std::cout << "  - Soma Diameter: " << diameter << " um (Radius = " << radius << " um)\n";
    std::cout << "  - Nuclear Genome: " << hair_cell.getNucleus().getDNA().getGenome().size() << " registered genes\n";
    std::cout << "  - Nuclear Envelope State: " << (hair_cell.getNucleus().getEnvelope().isIntact() ? "Intact (Interphase)" : "Disassembled (Mitosis)") << "\n";

    // 2. Generate 3D Meshes
    RenderEngine::RenderMesh soma_mesh = RenderEngine::MeshGenerator::generateSomaCylinder(hair_cell, 32, 20);
    RenderEngine::RenderMesh cuticular_mesh = RenderEngine::MeshGenerator::generateCuticularPlate(hair_cell, 32);
    RenderEngine::RenderMesh nucleus_mesh = RenderEngine::MeshGenerator::generateNucleusSphere(hair_cell, radius * 0.65f, 16, 24);

    std::cout << "\n2. Generated 3D Mesh Geometry Buffers:\n";
    std::cout << "  - [Mesh 1] " << soma_mesh.name << ": " << soma_mesh.getVertexCount() << " vertices, " << soma_mesh.getTriangleCount() << " triangles\n";
    std::cout << "  - [Mesh 2] " << cuticular_mesh.name << ": " << cuticular_mesh.getVertexCount() << " vertices, " << cuticular_mesh.getTriangleCount() << " triangles\n";
    std::cout << "  - [Mesh 3] " << nucleus_mesh.name << ": " << nucleus_mesh.getVertexCount() << " vertices, " << nucleus_mesh.getTriangleCount() << " triangles\n";

    // 3. Launch Interactive GLFW Window Application
    std::cout << "\n3. Launching GLFW 3D Soma & Nucleus Viewer Window:\n";
    RenderEngine::GLFWWindowApp app("Soma & Internal Nucleus 3D Viewer", 1280, 720);
    app.getCamera().applyPreset(RenderEngine::Camera3D::PresetView::Isometric, height, radius);

    app.run([&](RenderEngine::GLRenderer& renderer, RenderEngine::Camera3D& cam) {
        renderer.renderMesh(soma_mesh);
        renderer.renderMesh(cuticular_mesh);
        renderer.renderMesh(nucleus_mesh);
    });

    std::cout << "  [View Completed]: Eye(" << app.getCamera().getEyePosition().x << ", "
              << app.getCamera().getEyePosition().y << ", " << app.getCamera().getEyePosition().z << ") | Rendered "
              << (soma_mesh.getTriangleCount() + cuticular_mesh.getTriangleCount() + nucleus_mesh.getTriangleCount()) << " triangles\n";

    printHeader("SOMA & NUCLEUS MESH RENDERING DEMONSTRATION COMPLETE");
    return 0;
}
