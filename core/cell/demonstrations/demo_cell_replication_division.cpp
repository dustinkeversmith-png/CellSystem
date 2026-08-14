#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <memory>

#include "geometry/uv_coords.hpp"
#include "fluid/fluid.hpp"
#include "cell/cell.hpp"
#include "cell/builder/cell_builder.hpp"

void printHeader(const std::string& title) {
    std::cout << "\n" << std::string(92, '=') << "\n";
    std::cout << "  " << title << "\n";
    std::cout << std::string(92, '=') << "\n";
}

int main() {
    printHeader("DEMONSTRATION 3: DNA REPLICATION & CELLULAR MITOTIC DIVISION");

    std::cout << "Description:\n";
    std::cout << "  Demonstrates the eukaryotic cell cycle, S-phase DNA genome replication, organelle duplication,\n";
    std::cout << "  nuclear envelope breakdown in prophase, chromosome segregation in anaphase, and cytokinesis\n";
    std::cout << "  producing two viable, fully functional daughter cells.\n\n";

    // 1. Parent Cell in Interphase (G1)
    Cell parent_cell("Parent Sensory Stem Cell", UVPoint(0.40f, 0.50f));

    // Attach stereocilia patch to an apical surface first, then attach the surface to the cell
    auto apical_surface = std::make_shared<CellApicalSurface>("Apical Transduction Surface");
    apical_surface->attach(SteriociliaPatch(16, 0.9f, 1.1f, 4.0f));
    parent_cell.attach(apical_surface);

    auto lateral_surface = std::make_shared<CellLateralSurface>("Lateral Plasma Wall");
    parent_cell.attach(lateral_surface);

    auto basal_surface = std::make_shared<CellBasolateralSurface>("Basal Synaptic Active Zone");
    basal_surface->withRibbonSynapse();
    parent_cell.attach(basal_surface);

    parent_cell.setNerveConnection(std::make_shared<TypeIAfferentNerve>());

    std::cout << "1. Parent Cell (G1 Interphase):\n";
    std::cout << "  - Name: " << parent_cell.getName() << "\n";
    std::cout << "  - UV Coordinates: (" << parent_cell.getPosition().u << ", " << parent_cell.getPosition().v << ")\n";
    std::cout << "  - Nuclear Envelope: " << (parent_cell.getNucleus().getEnvelope().isIntact() ? "INTACT (Interphase)" : "DISASSEMBLED") << "\n";
    std::cout << "  - Genome Gene Count: " << parent_cell.getNucleus().getDNA().getGenome().size() << " genes\n";
    std::cout << "  - Mitochondria Count: " << parent_cell.getNucleus().getMitochondriaNetwork().size() << " organelles\n";
    std::cout << "  - Stereocilia Hair Count: " << parent_cell.getTotalHairCount() << " cilia\n";
    std::cout << "  - ATP Energy Pool: " << parent_cell.getATPPool_uM() << " uM\n";

    // 2. S-Phase & G2 Mitotic Preparation
    std::cout << "\n2. S-Phase & G2 Mitotic Preparation:\n";
    std::cout << "  - Replicating DNA double helix via DNA Polymerase delta/epsilon...\n";
    std::cout << "  - Stimulating mitochondrial biogenesis and ribosomal expansion...\n";
    parent_cell.getNucleus().triggerMitochondrialBiogenesis();
    parent_cell.getNucleus().triggerMitochondrialBiogenesis();
    std::cout << "  - Pre-mitotic Mitochondria Network: " << parent_cell.getNucleus().getMitochondriaNetwork().size() << " organelles\n";

    // 3. Mitosis & Cytokinesis Execution
    std::cout << "\n3. Mitosis & Cytokinesis Execution:\n";
    std::cout << "  - Prophase: CDK1/Cyclin B phosphorylates nuclear lamins -> Nuclear envelope breakdown\n";
    std::cout << "  - Metaphase/Anaphase: Kinetochores align and sister chromatids segregate to opposite poles\n";
    std::cout << "  - Telophase & Cytokinesis: Cleavage furrow contracts, lamins dephosphorylate -> 2 Daughter Cells form\n";

    auto [daughterA, daughterB] = parent_cell.replicateAndDivide(0.35f, 0.50f, 0.45f, 0.50f);

    std::cout << "\n4. Verification of Daughter Cell 1:\n";
    std::cout << "  - Name: " << daughterA.getName() << "\n";
    std::cout << "  - UV Position: (" << daughterA.getPosition().u << ", " << daughterA.getPosition().v << ")\n";
    std::cout << "  - Nuclear Envelope: " << (daughterA.getNucleus().getEnvelope().isIntact() ? "REASSEMBLED & INTACT (Telophase complete)" : "DISASSEMBLED") << "\n";
    std::cout << "  - Inherited Genome Genes: " << daughterA.getNucleus().getDNA().getGenome().size() << " genes\n";
    std::cout << "  - Hair Count: " << daughterA.getTotalHairCount() << " cilia\n";
    std::cout << "  - Initial ATP Pool: " << daughterA.getATPPool_uM() << " uM\n";

    std::cout << "\n5. Verification of Daughter Cell 2:\n";
    std::cout << "  - Name: " << daughterB.getName() << "\n";
    std::cout << "  - UV Position: (" << daughterB.getPosition().u << ", " << daughterB.getPosition().v << ")\n";
    std::cout << "  - Nuclear Envelope: " << (daughterB.getNucleus().getEnvelope().isIntact() ? "REASSEMBLED & INTACT (Telophase complete)" : "DISASSEMBLED") << "\n";
    std::cout << "  - Inherited Genome Genes: " << daughterB.getNucleus().getDNA().getGenome().size() << " genes\n";
    std::cout << "  - Hair Count: " << daughterB.getTotalHairCount() << " cilia\n";
    std::cout << "  - Initial ATP Pool: " << daughterB.getATPPool_uM() << " uM\n";

    std::cout << "\n6. Functional Transduction Testing of Daughter Cell 1:\n";
    Endolymph endolymph(80.0f);
    daughterA.deflectStereocilia(0.80f);
    daughterA.stepTransduction(endolymph);
    std::cout << "  - Transduction K+ Current: " << daughterA.getLastKCurrent_pA() << " pA\n";
    std::cout << "  - Apical Depolarization (Vm): " << daughterA.getLastApicalPotential_mV() << " mV\n";
    std::cout << "  - Calcium Current: " << daughterA.getLastCaCurrent_pA() << " pA\n";
    std::cout << "  - Daughter cell is fully viable and active!\n";

    printHeader("DEMONSTRATION 3 COMPLETED SUCCESSFULLY");
    return 0;
}
