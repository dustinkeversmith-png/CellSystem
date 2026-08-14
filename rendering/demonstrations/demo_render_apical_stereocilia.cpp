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
#include "math/uv_math.hpp"

void printHeader(const std::string& title) {
    std::cout << "\n" << std::string(92, '=') << "\n";
    std::cout << "  " << title << "\n";
    std::cout << std::string(92, '=') << "\n";
}

int main() {
    printHeader("DEMONSTRATION: 3D APICAL SURFACE & STEREOCILIA HAIR BUNDLE GLFW VIEWER");

    std::cout << "Description (Reference: rendering/demonstrations/README.md):\n";
    std::cout << "  Interactive GLFW 3D window demonstrating rendering of the apical cuticular plate and\n";
    std::cout << "  sensory stereocilia bundle, visualizing dynamic tip deflection under tectorial shear.\n\n";

    // 1. Build Auditory Hair Cell with Apical Stereocilia Bundle
    Cell cell = CellBuilder()
        .named("Vestibular Type-I Hair Cell")
        .withPosition(0.5f, 0.5f)
        .withConfiguration(CellStructuralConfiguration::VestibularHairCellConfig(true))
        .withApicalHairSurface("Apical Stereocilia Bundle", UVBounds(0.0f, 0.85f, 1.0f, 1.0f), 24, 6.0f, 0.002f, 1.5f)
        .withLateralSurface("Lateral Calyx Region", UVBounds(0.0f, 0.20f, 1.0f, 0.85f))
        .withRibbonSynapse("Basal Zone", UVBounds(0.0f, 0.0f, 1.0f, 0.20f))
        .build();

    float height = cell.getCellLength_um();
    float radius = cell.getCellDiameter_um() * 0.5f;

    std::cout << "1. Apical Surface Architecture:\n";
    std::cout << "  - Cell: " << cell.getName() << "\n";
    std::cout << "  - Apical Surface Bounds: U[0, 1] x V[0.85, 1.0]\n";
    std::cout << "  - Stereocilia Count: " << cell.getTotalHairCount() << " hairs in staircase organization\n";

    // 2. Define Dynamic Deflection Field
    UVZFunction deflection_field = UVZFunction::TectorialMembraneShear(0.80f, 1.5f);
    std::cout << "\n2. Applying Mechanical Deflection Field:\n";
    std::cout << "  - Field: " << deflection_field.getName() << " (Shear = 0.80 um)\n";
    cell.deflectStereocilia(deflection_field);

    // 3. Generate 3D Meshes
    RenderEngine::RenderMesh soma_mesh = RenderEngine::MeshGenerator::generateSomaCylinder(cell, 32, 16);
    RenderEngine::RenderMesh plate_mesh = RenderEngine::MeshGenerator::generateCuticularPlate(cell, 32);
    RenderEngine::RenderMesh hairs_mesh = RenderEngine::MeshGenerator::generateStereociliaBundle(cell, deflection_field);

    std::cout << "\n3. Generated Meshes:\n";
    std::cout << "  - [Cuticular Plate]: " << plate_mesh.getVertexCount() << " vertices, " << plate_mesh.getTriangleCount() << " triangles\n";
    std::cout << "  - [Stereocilia Bundle]: " << hairs_mesh.getVertexCount() << " vertices, " << hairs_mesh.getTriangleCount() << " triangles\n";

    // 4. Launch Interactive GLFW Window Application
    std::cout << "\n4. Launching GLFW 3D Apical Bundle Viewer Window:\n";
    RenderEngine::GLFWWindowApp app("Apical Stereocilia Bundle 3D Viewer", 1280, 720);
    app.getCamera().applyPreset(RenderEngine::Camera3D::PresetView::ApicalCloseUp, height, radius);

    app.run([&](RenderEngine::GLRenderer& renderer, RenderEngine::Camera3D& cam) {
        renderer.renderMesh(plate_mesh);
        renderer.renderMesh(hairs_mesh);
        renderer.renderMesh(soma_mesh);
    });

    std::cout << "  [View Completed]: Eye Target(" << app.getCamera().getTarget().x << ", "
              << app.getCamera().getTarget().y << ", " << app.getCamera().getTarget().z << ") | Distance = "
              << app.getCamera().getDistance() << " um | Total Triangles = "
              << (plate_mesh.getTriangleCount() + hairs_mesh.getTriangleCount() + soma_mesh.getTriangleCount()) << "\n";

    printHeader("APICAL STEREOCILIA RENDERING DEMONSTRATION COMPLETE");
    return 0;
}
