#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <memory>

#include "geometry/uv_coords.hpp"
#include "fluid/fluid.hpp"
#include "cell/cell.hpp"
#include "cell/builder/cell_builder.hpp"
#include "nerve/nerve_connection.hpp"

void printHeader(const std::string& title) {
    std::cout << "\n" << std::string(92, '=') << "\n";
    std::cout << "  " << title << "\n";
    std::cout << std::string(92, '=') << "\n";
}

int main() {
    printHeader("DEMONSTRATION 1: UPDATING CELL GENES & PHENOTYPE VIA GENE EXPRESSION");

    std::cout << "Description:\n";
    std::cout << "  Demonstrates dynamic transcriptional upregulation, promoter activation,\n";
    std::cout << "  and phenotypic conversion of a progenitor epithelial cell into a differentiated\n";
    std::cout << "  electromotile sensory hair cell via proneural transcription factor induction.\n\n";

    // 1. Initial State: Undifferentiated Progenitor Supporting Cell
    Cell cell("Progenitor Sensory Epithelial Cell", UVPoint(0.5f, 0.5f));
    cell.attach(std::make_shared<SmoothApicalSurface>("Smooth Cuticular Apical Surface"));
    cell.attach(std::make_shared<CellLateralSurface>("Lateral Wall"));
    
    auto basal_anchor = std::make_shared<CellBasolateralSurface>("Basal Footplate");
    basal_anchor->withNonInnervatedAnchor();
    cell.attach(basal_anchor);
    cell.setNerveConnection(std::make_shared<UninnervatedConnection>());

    std::cout << "Initial Cell State:\n";
    std::cout << "  - Cell Name: " << cell.getName() << "\n";
    std::cout << "  - Has Sensory Hairs: " << (cell.hasHairs() ? "YES" : "NO (Smooth Cuticular Plate)") << "\n";
    std::cout << "  - Lateral Motor Activity: None (Standard Junctional Wall)\n";
    std::cout << "  - Available ATP Pool: " << cell.getATPPool_uM() << " uM\n";

    // 2. Transcribing & Upregulating Proneural Transcription Factor (Atoh1)
    std::cout << "\n[Step 1]: Inducing ATOH1 Transcription Factor Cascade:\n";
    auto atoh1_factors = cell.expressGene("ATOH1", 2.0f);
    std::cout << "  -> Transcribed & Translated " << atoh1_factors.size() << " active Atoh1 proneural transcription factor complexes\n";
    std::cout << "  -> Atoh1 binds to E-box promoter motifs, inducing sensory stereocilia & hair cell differentiation\n";

    // Differentiation: Adding apical stereocilia patch
    auto sensory_apical = std::make_shared<CellApicalSurface>("Differentiated Apical Hair Surface");
    sensory_apical->attach(SteriociliaPatch(18, 0.9f, 1.2f, 4.5f));
    cell.addSurface(sensory_apical);
    std::cout << "  -> Apical Phenotypic Remodeling: Differentiated " << cell.getTotalHairCount() << " stereocilia bundles with MET channels!\n";

    // 3. Upregulating Prestin (SLC26A5) Gene Expression for Outer Hair Cell Motility
    std::cout << "\n[Step 2]: Upregulating Prestin (SLC26A5) Gene Expression:\n";
    auto prestin_motors = cell.expressGene("SLC26A5", 2.5f);
    std::cout << "  -> Transcribed & Translated " << prestin_motors.size() << " Prestin electromotile motor proteins\n";

    // Insert prestin motors into lateral membrane
    auto prestin_wall = std::make_shared<CellLateralSurface>("Prestin-Dense Lateral Wall");
    prestin_wall->withElectromotileMotors(10000.0f);
    cell.addSurface(prestin_wall);
    std::cout << "  -> Lateral Phenotypic Remodeling: Integrated prestin motors into lateral plasma membrane\n";

    // 4. Upregulating Otoferlin (OTOF) & CaV1.3 for Synaptic Exocytosis
    std::cout << "\n[Step 3]: Upregulating Otoferlin (OTOF) for Synaptic Vesicle Priming:\n";
    auto otof_proteins = cell.expressGene("OTOF", 1.8f);
    std::cout << "  -> Synthesized " << otof_proteins.size() << " Otoferlin calcium sensor proteins\n";

    auto basal_synapse = std::make_shared<CellBasolateralSurface>("Presynaptic Ribbon Active Zone");
    basal_synapse->withRibbonSynapse();
    cell.addSurface(basal_synapse);
    cell.addNerveConnection("afferent", std::make_shared<TypeIAfferentNerve>());
    std::cout << "  -> Basal Phenotypic Remodeling: Assembled presynaptic ribbon active zone and Type-I afferent innervation\n";

    // 5. Functional Verification of Differentiated Cell
    std::cout << "\n[Step 4]: Functional Mechanosensory & Electromotile Verification:\n";
    Endolymph endolymph(80.0f);
    cell.deflectStereocilia(0.85f);
    cell.stepTransduction(endolymph);
    bool fired = cell.stepNerveTransmission();

    std::cout << "  - Transduction K+ Current: " << cell.getLastKCurrent_pA() << " pA\n";
    std::cout << "  - Apical Depolarization (Vm): " << cell.getLastApicalPotential_mV() << " mV\n";
    std::cout << "  - Synaptic Glutamate Release: " << cell.getLastGlutamateReleased_uM() << " uM\n";
    std::cout << "  - Neural Action Potential: " << (fired ? ">> ACTION POTENTIAL FIRED!" : "Subthreshold") << "\n";
    std::cout << "  - Post-differentiation ATP: " << cell.getATPPool_uM() << " uM\n";

    printHeader("DEMONSTRATION 1 COMPLETED SUCCESSFULLY");
    return 0;
}
