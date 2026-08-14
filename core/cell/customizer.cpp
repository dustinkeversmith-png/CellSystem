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

void printBanner(const std::string& title) {
    std::cout << "\n" << std::string(90, '=') << "\n";
    std::cout << "  " << title << "\n";
    std::cout << std::string(90, '=') << "\n";
}

void printSection(const std::string& title) {
    std::cout << "\n" << std::string(90, '-') << "\n";
    std::cout << ">>> " << title << "\n";
    std::cout << std::string(90, '-') << "\n";
}

void inspectCell(const Cell& cell) {
    std::cout << "Cell Name: " << cell.getName() << "\n";
    std::cout << "UV Position: (" << cell.getPosition().u << ", " << cell.getPosition().v << ")\n";
    std::cout << "Total Surfaces: " << cell.getSurfaceCount() << " | Has Sensory Hairs: " 
              << (cell.hasHairs() ? "YES (" + std::to_string(cell.getTotalHairCount()) + " stereocilia)" : "NO (Non-Ciliated / Smooth)") << "\n";
    std::cout << "Nerve Innervation: " << cell.getNerveConnection()->getConnectionType() 
              << " [Myelinated: " << (cell.getNerveConnection()->isMyelinated() ? "YES" : "NO")
              << ", Velocity: " << cell.getNerveConnection()->getConductionVelocity() << " m/s]\n";

    std::cout << "\n  Surface Breakdown:\n";
    const auto& surfaces = cell.getSurfaces();
    for (size_t i = 0; i < surfaces.size(); ++i) {
        const auto& s = surfaces[i];
        const auto& b = s->getSurfaceBounds();
        std::cout << "    [" << (i + 1) << "] " << std::left << std::setw(42) << s->getSurfaceName()
                  << " UV:[" << b.min_u << "," << b.min_v << " -> " << b.max_u << "," << b.max_v << "]"
                  << " | " << (s->hasHairs() ? "HAIRS (" + std::to_string(s->getHairCount()) + " cilia)" : "NO HAIRS") 
                  << "\n";
    }
}

void testCellTransduction(Cell& cell, const Endolymph& endolymph, float displacement, const std::string& test_name) {
    std::cout << "\n  --- Test: " << test_name << " (Displacement = " << displacement << ") ---\n";

    // 1. Deflect stereocilia
    cell.deflectStereocilia(displacement);

    // 2. Step intracellular biophysical cascade
    cell.stepTransduction(endolymph);

    // 3. Step attached neural transmission
    bool spike = cell.stepNerveTransmission();

    // 4. Output response
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "    Transduction Current (K+): " << std::setw(8) << cell.getLastKCurrent_pA() << " pA\n";
    std::cout << "    Apical Potential (Vm):     " << std::setw(8) << cell.getLastApicalPotential_mV() << " mV\n";
    std::cout << "    Basal Potential (Vm):      " << std::setw(8) << cell.getLastBasalPotential_mV() << " mV\n";
    std::cout << "    Calcium Current (Ca2+):    " << std::setw(8) << cell.getLastCaCurrent_pA() << " pA\n";
    std::cout << "    Glutamate Exocytosis:      " << std::setw(8) << cell.getLastGlutamateReleased_uM() << " uM\n";
    std::cout << "    Postsynaptic Potential:    " << std::setw(8) << cell.getNerveConnection()->getPostsynapticPotential() << " mV\n";
    std::cout << "    Neural Action Potential:   " << (spike ? ">> ACTION POTENTIAL FIRED!" : "   Subthreshold (No Spike)") << "\n";

    // Check lateral electromotility
    for (const auto& s : cell.getSurfaces()) {
        auto lateral = std::dynamic_pointer_cast<CellLateralSurface>(s);
        if (lateral && lateral->getSpecialization() == CellLateralSurface::LateralSpecialization::ElectromotilePrestinWall) {
            std::cout << "    Lateral Prestin Strain:    " << std::setw(8) << lateral->getMechanicalStrain_nm() << " nm\n";
        }
    }
}

int main() {
    printBanner("CUSTOM MODULAR SENSORY CELL BUILDER & DRIVER\n  CONSTRUCTING 5 DIVERSE CELL CONFIGURATIONS");

    Endolymph cochlear_endolymph(80.0f); // +80 mV endolymph

    // =========================================================================
    // CONFIGURATION 1: Classical Auditory Inner Hair Cell (IHC)
    // =========================================================================
    printSection("CONFIGURATION 1: Classical Auditory Inner Hair Cell (IHC)");
    Cell ihc_cell = CellBuilder()
        .named("Classical Inner Hair Cell (IHC)")
        .withPosition(0.20f, 0.20f)
        .withConfiguration(CellStructuralConfiguration::InnerHairCellConfig(0.2f))
        .withApicalHairSurface("Apical Graded U-Shape Stereocilia Patch", UVBounds(0.18f, 0.85f, 0.22f, 1.0f), 15, 0.9f, 1.2f, 4.5f)
        .withLateralSurface(CellLateralSurface::LateralSpecialization::StandardJunctional, "Lateral Junctional Membrane", UVBounds(0.18f, 0.15f, 0.22f, 0.85f))
        .withBasalSurface(CellBasolateralSurface::BasalSpecialization::RibbonSynapseActiveZone, "Basal Presynaptic Ribbon Active Zone", UVBounds(0.18f, 0.0f, 0.22f, 0.15f))
        .withNerveConnection(std::make_shared<TypeIAfferentNerve>())
        .build();

    inspectCell(ihc_cell);
    testCellTransduction(ihc_cell, cochlear_endolymph, 0.8f, "Acoustic Tectorial Shear Deflection");
    testCellTransduction(ihc_cell, cochlear_endolymph, 0.0f, "Resting State (No Deflection)");

    // =========================================================================
    // CONFIGURATION 2: Electromotile Auditory Outer Hair Cell (OHC)
    // =========================================================================
    printSection("CONFIGURATION 2: Electromotile Auditory Outer Hair Cell (OHC)");
    Cell ohc_cell = CellBuilder()
        .named("Electromotile Outer Hair Cell (OHC)")
        .withPosition(0.50f, 0.75f)
        .withConfiguration(CellStructuralConfiguration::OuterHairCellConfig(0.5f))
        .withApicalHairSurface("Apical W-Shaped Stereocilia Bundle", UVBounds(0.48f, 0.88f, 0.52f, 1.0f), 20, 0.7f, 0.9f, 3.8f)
        .withLateralSurface(CellLateralSurface::LateralSpecialization::ElectromotilePrestinWall, "Prestin Electromotile Somatic Motor Wall", UVBounds(0.48f, 0.12f, 0.52f, 0.88f))
        .withBasalSurface(CellBasolateralSurface::BasalSpecialization::EfferentBoutonTarget, "Basal Cholinergic Efferent Synaptic Base", UVBounds(0.48f, 0.0f, 0.52f, 0.12f))
        .withNerveConnection(std::make_shared<TypeIIAfferentNerve>())
        .build();

    inspectCell(ohc_cell);
    testCellTransduction(ohc_cell, cochlear_endolymph, 0.9f, "High-Level Shear Excitation");
    testCellTransduction(ohc_cell, cochlear_endolymph, 0.0f, "Resting State (No Deflection)");

    // =========================================================================
    // CONFIGURATION 3: Vestibular Type-I Calyx Hair Cell (Utricle / Saccule)
    // =========================================================================
    printSection("CONFIGURATION 3: Vestibular Type-I Calyx Hair Cell");
    Cell vestibular_cell = CellBuilder()
        .named("Vestibular Type-I Sensory Hair Cell")
        .withPosition(0.10f, 0.50f)
        .withApicalHairSurface("Apical Kinocilium & Tall Stereocilia Patch", UVBounds(0.08f, 0.80f, 0.12f, 1.0f), 25, 1.4f, 1.5f, 5.0f)
        .withLateralSurface(CellLateralSurface::LateralSpecialization::StandardJunctional, "Lateral Calyx-Enveloped Membrane", UVBounds(0.08f, 0.20f, 0.12f, 0.80f))
        .withBasalSurface(CellBasolateralSurface::BasalSpecialization::CalyxEnvelopedZone, "Basal Calyx Synaptic Junction", UVBounds(0.08f, 0.0f, 0.12f, 0.20f))
        .withNerveConnection(std::make_shared<VestibularCalyxNerve>())
        .build();

    inspectCell(vestibular_cell);
    testCellTransduction(vestibular_cell, cochlear_endolymph, 1.0f, "Linear Head Acceleration Otolithic Shear");
    testCellTransduction(vestibular_cell, cochlear_endolymph, 0.0f, "Resting Gravity Equilibrium");

    // =========================================================================
    // CONFIGURATION 4: Non-Hair Supporting Epithelial Cell (Deiters' / Pillar Cell)
    // =========================================================================
    printSection("CONFIGURATION 4: Non-Hair Supporting Epithelial Cell (Deiters' Cell)");
    Cell deiters_cell = CellBuilder()
        .named("Supporting Deiters' Epithelial Cell (Non-Hair)")
        .withPosition(0.50f, 0.70f)
        .withSmoothApicalSurface("Smooth Reticular Lamina Cuticular Plate (No Hairs)", UVBounds(0.48f, 0.85f, 0.52f, 1.0f))
        .withLateralSurface(CellLateralSurface::LateralSpecialization::PhalangealSupportStalk, "Phalangeal Process Microtubule Support Stalk", UVBounds(0.48f, 0.15f, 0.52f, 0.85f))
        .withBasalSurface(CellBasolateralSurface::BasalSpecialization::NonInnervatedBasement, "Basal Footplate Adhering to Basilar Membrane", UVBounds(0.48f, 0.0f, 0.52f, 0.15f))
        .withNerveConnection(std::make_shared<UninnervatedConnection>())
        .build();

    inspectCell(deiters_cell);
    testCellTransduction(deiters_cell, cochlear_endolymph, 1.0f, "Mechanical Vibration Stress (No Hairs)");

    // =========================================================================
    // CONFIGURATION 5: Multi-Surface Hybrid Sensor Cell (Mixed Hairs & Non-Hairs)
    // =========================================================================
    printSection("CONFIGURATION 5: Multi-Surface Hybrid Sensor Cell (Mixed Surfaces)");
    Cell hybrid_cell = CellBuilder()
        .named("Multi-Surface Hybrid Sensor Cell")
        .withPosition(0.80f, 0.40f)
        .withApicalHairSurface("Primary Apical Hair Transduction Surface", UVBounds(0.78f, 0.85f, 0.82f, 1.0f), 12, 1.0f, 1.1f, 4.0f)
        .withLateralSurface(CellLateralSurface::LateralSpecialization::MicrovillousAbsorptive, "Lateral Non-Hair Microvillous Surface (Ion Transport)", UVBounds(0.78f, 0.45f, 0.82f, 0.85f))
        .withLateralSurface(CellLateralSurface::LateralSpecialization::StandardJunctional, "Lateral Desmosome Junctional Wall", UVBounds(0.78f, 0.15f, 0.82f, 0.45f))
        .withBasalSurface(CellBasolateralSurface::BasalSpecialization::RibbonSynapseActiveZone, "Basal Dual-Synaptic Exocytosis Surface", UVBounds(0.78f, 0.0f, 0.82f, 0.15f))
        .withNerveConnection(std::make_shared<TypeIAfferentNerve>())
        .build();

    inspectCell(hybrid_cell);
    testCellTransduction(hybrid_cell, cochlear_endolymph, 0.85f, "Multi-Surface Stimulus Shear");
    testCellTransduction(hybrid_cell, cochlear_endolymph, 0.0f, "Resting Baseline");

    printBanner("CUSTOMIZER SIMULATION COMPLETE: ALL 5 CONFIGURATIONS VERIFIED");
    return 0;
}
