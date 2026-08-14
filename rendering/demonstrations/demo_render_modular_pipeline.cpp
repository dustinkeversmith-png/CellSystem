#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <memory>

#include "framework/render_types.hpp"
#include "framework/render_math.hpp"
#include "framework/camera.hpp"
#include "framework/mesh_generator_base.hpp"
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
    printHeader("DEMONSTRATION: MODULAR CELL MESH GENERATION PIPELINE & AUTO-INSPECTION");

    std::cout << "Description:\n";
    std::cout << "  Demonstrates passing arbitrarily configured modular Cells to MeshGeneratorBase.\n";
    std::cout << "  The generator automatically inspects cell dimensions, attached surfaces, organelle states,\n";
    std::cout << "  and executes modular generation passes according to the generation checklist.\n\n";

    // 1. Construct 3 Distinct Modular Cells with Different Topologies
    std::cout << "1. Assembling 3 Modular Cells:\n";

    // Cell A: Outer Hair Cell (Apical bundle + Prestin Wall + Basal Synapse + 2 Nerves)
    Cell ohc = CellBuilder()
        .named("Cochlear Outer Hair Cell (Motile)")
        .withPosition(0.70f, 0.50f)
        .withConfiguration(CellStructuralConfiguration::OuterHairCellConfig(0.70f))
        .withApicalHairSurface("Apical Stereocilia Bundle", UVBounds(0.0f, 0.85f, 1.0f, 1.0f), 36, 4.0f, 0.003f, 1.2f)
        .withPrestinMotors(12000.0f, "Prestin Motor Matrix", UVBounds(0.0f, 0.20f, 1.0f, 0.85f))
        .withRibbonSynapse("Basal Ribbon Active Zone", UVBounds(0.0f, 0.0f, 1.0f, 0.20f))
        .withNerveConnection("afferent_I", std::make_shared<TypeIAfferentNerve>())
        .withNerveConnection("efferent_inhibitory", std::make_shared<UninnervatedConnection>())
        .build();

    // Cell B: Inner Hair Cell (Standard Sensory Receptor)
    Cell ihc = CellBuilder()
        .named("Cochlear Inner Hair Cell (Sensory Transducer)")
        .withPosition(0.30f, 0.50f)
        .withConfiguration(CellStructuralConfiguration::InnerHairCellConfig(0.30f))
        .withApicalHairSurface("Sensory Stereocilia Fan", UVBounds(0.0f, 0.85f, 1.0f, 1.0f), 24, 6.0f, 0.002f, 1.0f)
        .withLateralSurface("Lateral Junctional Wall", UVBounds(0.0f, 0.15f, 1.0f, 0.85f))
        .withRibbonSynapse("Basal Presynaptic Ribbon", UVBounds(0.0f, 0.0f, 1.0f, 0.15f))
        .withNerveConnection(std::make_shared<TypeIAfferentNerve>())
        .build();

    // Cell C: Replicating Cell (Mitotic state with disassembled nuclear envelope)
    Cell mitotic_cell = CellBuilder()
        .named("Progenitor Supporting Cell (Mitotic Division)")
        .withPosition(0.50f, 0.50f)
        .withConfiguration(CellStructuralConfiguration::default_config())
        .withLateralSurface("Junctional Boundary", UVBounds(0.0f, 0.0f, 1.0f, 1.0f))
        .build();
    mitotic_cell.getNucleus().getEnvelope().disassembleForMitosis();

    std::vector<Cell> cells = {ohc, ihc, mitotic_cell};

    // 2. Instantiate Polymorphic Mesh Generator Base Class
    std::unique_ptr<RenderEngine::MeshGeneratorBase> generator = std::make_unique<RenderEngine::CellMeshGenerator>();

    // Configure Generation Checklist (Enable Mitochondria Network Pass)
    generator->getChecklist().generate_mitochondria_network = true;

    // 3. Inspect and Generate Geometry for Each Modular Cell
    UVZFunction acoustic_shear = UVZFunction::TectorialMembraneShear(0.75f, 1.3f);

    for (size_t i = 0; i < cells.size(); ++i) {
        const auto& cell = cells[i];
        std::cout << "\n========================================================================\n";
        std::cout << "  CELL " << (i + 1) << ": " << cell.getName() << "\n";
        std::cout << "========================================================================\n";

        // Generator investigates cell surfaces and properties
        RenderEngine::CellInspectionReport report = generator->inspectCell(cell);
        report.print();

        // Generator executes checklist passes
        std::vector<RenderEngine::RenderMesh> meshes = generator->generate(cell, acoustic_shear);

        std::cout << ">> Mesh Generation Passes Completed: " << meshes.size() << " distinct 3D mesh buffers produced:\n";
        size_t total_verts = 0;
        size_t total_tris = 0;
        for (const auto& m : meshes) {
            std::cout << "   * [" << m.name << "]: " << m.getVertexCount() << " vertices, " << m.getTriangleCount() << " triangles\n";
            total_verts += m.getVertexCount();
            total_tris += m.getTriangleCount();
        }
        std::cout << ">> Total Composite Scene Geometry: " << total_verts << " vertices, " << total_tris << " triangles.\n";
    }

    // 4. Launch Interactive GLFW Viewer with the Generated Scene
    std::cout << "\n4. Launching GLFW Interactive 3D Viewer for Outer Hair Cell Mesh Group:\n";
    RenderEngine::GLFWWindowApp app("Modular Cell Mesh Generation Viewer", 1280, 720);
    app.getCamera().applyPreset(RenderEngine::Camera3D::PresetView::Isometric, ohc.getCellLength_um(), ohc.getCellDiameter_um() * 0.5f);

    auto ohc_meshes = generator->generate(ohc, acoustic_shear);

    app.run([&](RenderEngine::GLRenderer& renderer, RenderEngine::Camera3D& cam) {
        for (const auto& mesh : ohc_meshes) {
            renderer.renderMesh(mesh);
        }
    });

    printHeader("MODULAR MESH GENERATOR PIPELINE DEMONSTRATION COMPLETE");
    return 0;
}
