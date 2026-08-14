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
    printHeader("OPENGL / GLFW 3D CELL PROJECTION & SURFACE RENDERING DRIVER");

    std::cout << "Description (Reference: rendering/DRIVER.MD & vcpkg.json):\n";
    std::cout << "  Interactive 3D visualization viewer projecting UV cellular coordinates into 3D space.\n";
    std::cout << "  Renders somatic cylinder, cuticular plate, internal nucleus, and deflected stereocilia bundles\n";
    std::cout << "  with full mouse orbit/pan/zoom and camera preset controls via GLFWWindowApp.\n\n";

    // 1. Construct Modular Sensory Outer Hair Cell with Multi-Nerve Innervation
    Cell cell = CellBuilder()
        .named("Modular Auditory Outer Hair Cell (Tonotopic U = 0.7)")
        .withPosition(0.7f, 0.5f)
        .withConfiguration(CellStructuralConfiguration::OuterHairCellConfig(0.7f))
        .withApicalHairSurface("Apical Mechanosensory Hair Bundle", UVBounds(0.0f, 0.8f, 1.0f, 1.0f), 24, 4.5f, 0.0025f, 1.2f)
        .withPrestinMotors(12000.0f, "Prestin Electromotile Wall", UVBounds(0.0f, 0.2f, 1.0f, 0.8f))
        .withRibbonSynapse("Basal Ribbon Synaptic Active Zone", UVBounds(0.0f, 0.0f, 1.0f, 0.2f))
        .withNerveConnection("afferent_type_I", std::make_shared<TypeIAfferentNerve>())
        .withNerveConnection("efferent_inhibitory", std::make_shared<UninnervatedConnection>())
        .build();

    float height = cell.getCellLength_um();
    float radius = cell.getCellDiameter_um() * 0.5f;

    std::cout << "1. Cell Blueprint & Configured Topology:\n";
    std::cout << "  - Name: " << cell.getName() << "\n";
    std::cout << "  - Somatic Dimensions: Height = " << height << " um | Diameter = " << cell.getCellDiameter_um() << " um\n";
    std::cout << "  - Configured Surfaces: " << cell.getSurfaceCount() << " surfaces in map\n";
    for (const auto& s : cell.getSurfaces()) {
        std::cout << "    * [" << s->getAttributes().getRoleString() << "] " << s->getSurfaceName()
                  << " (Bounds: U[" << s->getSurfaceBounds().min_u << "-" << s->getSurfaceBounds().max_u
                  << "] V[" << s->getSurfaceBounds().min_v << "-" << s->getSurfaceBounds().max_v << "])\n";
    }
    std::cout << "  - Total Sensory Stereocilia Count: " << cell.getTotalHairCount() << " hairs\n";
    std::cout << "  - Multi-Nerve Connections: " << cell.getNerveConnectionCount() << " connected nerves\n";

    // 2. Continuous UV-Z Deflection Field
    UVZFunction tectorial_field = UVZFunction::TectorialMembraneShear(0.65f, 1.4f);
    std::cout << "\n2. Applying UV-Z Spatial Deflection Field:\n";
    std::cout << "  - Field Name: " << tectorial_field.getName() << "\n";
    std::cout << "  - Base Shear Magnitude: 0.65 um with radial slope 1.4\n";
    cell.deflectStereocilia(tectorial_field);

    // 3. Generate 3D Meshes using RenderEngine Framework
    std::cout << "\n3. Generating 3D Mesh Geometry Buffers:\n";
    RenderEngine::RenderMesh soma_mesh = RenderEngine::MeshGenerator::generateSomaCylinder(cell, 32, 20);
    RenderEngine::RenderMesh plate_mesh = RenderEngine::MeshGenerator::generateCuticularPlate(cell, 32);
    RenderEngine::RenderMesh nucleus_mesh = RenderEngine::MeshGenerator::generateNucleusSphere(cell, radius * 0.60f, 16, 24);
    RenderEngine::RenderMesh hair_mesh = RenderEngine::MeshGenerator::generateStereociliaBundle(cell, tectorial_field);

    std::cout << "  -> [Mesh 1] " << soma_mesh.name << ": " << soma_mesh.getVertexCount() << " vertices, " << soma_mesh.getTriangleCount() << " triangles (" << soma_mesh.getBufferSizeInBytes() << " bytes)\n";
    std::cout << "  -> [Mesh 2] " << plate_mesh.name << ": " << plate_mesh.getVertexCount() << " vertices, " << plate_mesh.getTriangleCount() << " triangles (" << plate_mesh.getBufferSizeInBytes() << " bytes)\n";
    std::cout << "  -> [Mesh 3] " << nucleus_mesh.name << ": " << nucleus_mesh.getVertexCount() << " vertices, " << nucleus_mesh.getTriangleCount() << " triangles (" << nucleus_mesh.getBufferSizeInBytes() << " bytes)\n";
    std::cout << "  -> [Mesh 4] " << hair_mesh.name << ": " << hair_mesh.getVertexCount() << " vertices, " << hair_mesh.getTriangleCount() << " triangles (" << hair_mesh.getBufferSizeInBytes() << " bytes)\n";

    // 4. Initialize Interactive GLFW Window App
    std::cout << "\n4. Launching GLFW Window Application:\n";
    RenderEngine::GLFWWindowApp app("CellSystem 3D Hair Cell Viewer", 1280, 720);
    app.getCamera().applyPreset(RenderEngine::Camera3D::PresetView::Isometric, height, radius);

    // Run interactive rendering loop
    app.run([&](RenderEngine::GLRenderer& renderer, RenderEngine::Camera3D& cam) {
        renderer.renderMesh(soma_mesh);
        renderer.renderMesh(plate_mesh);
        renderer.renderMesh(nucleus_mesh);
        renderer.renderMesh(hair_mesh);
    });

    std::cout << "  - Frame Render Completed: Total Triangles = "
              << (soma_mesh.getTriangleCount() + plate_mesh.getTriangleCount() + nucleus_mesh.getTriangleCount() + hair_mesh.getTriangleCount())
              << " triangles.\n";

    // 5. Electrophysiological Transduction Response under Projected Deflection
    Endolymph endolymph(80.0f);
    cell.stepTransduction(endolymph);
    bool fired = cell.stepNerveTransmission();

    std::cout << "\n5. Live Sensory & Electromotile Transduction State:\n";
    std::cout << "  - Transduction K+ Current: " << cell.getLastKCurrent_pA() << " pA\n";
    std::cout << "  - Apical Depolarization (Vm): " << cell.getLastApicalPotential_mV() << " mV\n";
    std::cout << "  - Basolateral Calcium Current: " << cell.getLastCaCurrent_pA() << " pA\n";
    std::cout << "  - Exocytosed Synaptic Glutamate: " << cell.getLastGlutamateReleased_uM() << " uM\n";
    std::cout << "  - Multi-Nerve Action Potential: " << (fired ? ">> ACTION POTENTIAL FIRED ON CONNECTED AFFERENT!" : "Subthreshold") << "\n";

    printHeader("OPENGL / GLFW CELL RENDERING DRIVER EXECUTION COMPLETED SUCCESSFULLY");
    return 0;
}
