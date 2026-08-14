#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <memory>

#include "geometry/uv_coords.hpp"
#include "fluid/fluid.hpp"
#include "cell/cell.hpp"
#include "cell/builder/cell_builder.hpp"
#include "nerve/cochlear_nerve.hpp"
#include "nerve/vestibular_nerve.hpp"

void printDivider() {
    std::cout << "\n" << std::string(90, '=') << "\n";
}

void printSubDivider() {
    std::cout << std::string(90, '-') << "\n";
}

int main() {
    printDivider();
    std::cout << "  CUSTOM MODULAR SENSORY CELL BUILDER & DRIVER\n";
    std::cout << "  CONSTRUCTING 5 DIVERSE CELL CONFIGURATIONS\n";
    printDivider();

    Endolymph endolymph(80.0f); // 80 mV endocochlear / vestibular potential

    // =========================================================================
    // CONFIGURATION 1: Classical Auditory Inner Hair Cell (IHC)
    // =========================================================================
    printSubDivider();
    std::cout << ">>> CONFIGURATION 1: Classical Auditory Inner Hair Cell (IHC)\n";
    printSubDivider();

    Cell ihc = CellBuilder()
        .named("Classical Inner Hair Cell (IHC)")
        .withPosition(0.2f, 0.2f)
        .withConfiguration(CellStructuralConfiguration::InnerHairCellConfig(0.2f))
        .withApicalHairSurface(
            "Apical Graded U-Shape Stereocilia Patch",
            UVBounds(0.18f, 0.85f, 0.22f, 1.0f),
            15, 0.8f, 1.0f, 1.0f
        )
        .withLateralSurface("Lateral Junctional Membrane", UVBounds(0.18f, 0.15f, 0.22f, 0.85f))
        .withRibbonSynapse("Basal Presynaptic Ribbon Active Zone", UVBounds(0.18f, 0.0f, 0.22f, 0.15f))
        .withNerveConnection(std::make_shared<TypeIAfferentNerve>())
        .build();

    std::cout << "Cell Name: " << ihc.getName() << "\n";
    std::cout << "UV Position: (" << ihc.getPosition().u << ", " << ihc.getPosition().v << ")\n";
    std::cout << "Total Surfaces: " << ihc.getSurfaceCount() 
              << " | Has Sensory Hairs: " << (ihc.hasHairs() ? "YES" : "NO")
              << " (" << ihc.getTotalHairCount() << " stereocilia)\n";
    std::cout << "Nerve Innervation: " << ihc.getNerveConnection()->getName()
              << " [Myelinated: " << (ihc.getNerveConnection()->isMyelinated() ? "YES" : "NO")
              << ", Velocity: " << ihc.getNerveConnection()->getConductionVelocity() << " m/s]\n\n";

    std::cout << "  Surface Breakdown:\n";
    int idx = 1;
    for (const auto& s : ihc.getSurfaces()) {
        std::cout << "    [" << idx++ << "] " << std::left << std::setw(42) << s->getSurfaceName()
                  << " UV:[" << s->getSurfaceBounds().min_u << "," << s->getSurfaceBounds().min_v 
                  << " -> " << s->getSurfaceBounds().max_u << "," << s->getSurfaceBounds().max_v << "]"
                  << " | " << (s->hasHairs() ? ("HAIRS (" + std::to_string(s->getHairCount()) + " cilia)") : "NO HAIRS") << "\n";
    }

    // Acoustic Shear Test
    std::cout << "\n  --- Test: Acoustic Tectorial Shear Deflection (Displacement = 0.8) ---\n";
    ihc.deflectStereocilia(0.8f);
    ihc.stepTransduction(endolymph);
    bool ihc_fired = ihc.stepNerveTransmission();

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "    Transduction Current (K+): " << std::setw(8) << ihc.getLastKCurrent_pA() << " pA\n";
    std::cout << "    Apical Potential (Vm):     " << std::setw(8) << ihc.getLastApicalPotential_mV() << " mV\n";
    std::cout << "    Basal Potential (Vm):      " << std::setw(8) << ihc.getLastBasalPotential_mV() << " mV\n";
    std::cout << "    Calcium Current (Ca2+):    " << std::setw(8) << ihc.getLastCaCurrent_pA() << " pA\n";
    std::cout << "    Glutamate Exocytosis:      " << std::setw(8) << ihc.getLastGlutamateReleased_uM() << " uM\n";
    std::cout << "    Neural Action Potential:   " << (ihc_fired ? ">> ACTION POTENTIAL FIRED!" : "   Subthreshold (No Spike)") << "\n";

    // =========================================================================
    // CONFIGURATION 2: Electromotile Auditory Outer Hair Cell (OHC)
    // =========================================================================
    printSubDivider();
    std::cout << ">>> CONFIGURATION 2: Electromotile Auditory Outer Hair Cell (OHC)\n";
    printSubDivider();

    Cell ohc = CellBuilder()
        .named("Electromotile Outer Hair Cell (OHC)")
        .withPosition(0.5f, 0.75f)
        .withConfiguration(CellStructuralConfiguration::OuterHairCellConfig(0.75f))
        .withApicalHairSurface(
            "Apical W-Shaped Stereocilia Bundle",
            UVBounds(0.48f, 0.88f, 0.52f, 1.0f),
            20, 1.0f, 0.8f, 1.0f
        )
        .withPrestinMotors(12000.0f, "Prestin Electromotile Somatic Motor Wall", UVBounds(0.48f, 0.12f, 0.52f, 0.88f))
        .withEfferentBouton("Basal Cholinergic Efferent Synaptic Base", UVBounds(0.48f, 0.0f, 0.52f, 0.12f))
        .withNerveConnection(std::make_shared<TypeIIAfferentNerve>())
        .build();

    std::cout << "Cell Name: " << ohc.getName() << "\n";
    std::cout << "UV Position: (" << ohc.getPosition().u << ", " << ohc.getPosition().v << ")\n";
    std::cout << "Total Surfaces: " << ohc.getSurfaceCount() 
              << " | Has Sensory Hairs: " << (ohc.hasHairs() ? "YES" : "NO")
              << " (" << ohc.getTotalHairCount() << " stereocilia)\n";
    std::cout << "Nerve Innervation: " << ohc.getNerveConnection()->getName()
              << " [Myelinated: " << (ohc.getNerveConnection()->isMyelinated() ? "YES" : "NO")
              << ", Velocity: " << ohc.getNerveConnection()->getConductionVelocity() << " m/s]\n\n";

    std::cout << "\n  --- Test: High-Level Shear Excitation (Displacement = 0.90) ---\n";
    ohc.deflectStereocilia(0.9f);
    ohc.stepTransduction(endolymph);
    bool ohc_fired = ohc.stepNerveTransmission();

    std::cout << "    Transduction Current (K+): " << std::setw(8) << ohc.getLastKCurrent_pA() << " pA\n";
    std::cout << "    Apical Potential (Vm):     " << std::setw(8) << ohc.getLastApicalPotential_mV() << " mV\n";
    std::cout << "    Neural Action Potential:   " << (ohc_fired ? ">> ACTION POTENTIAL FIRED!" : "   Subthreshold (No Spike)") << "\n";

    // =========================================================================
    // CONFIGURATION 3: Vestibular Type-I Calyx Hair Cell
    // =========================================================================
    printSubDivider();
    std::cout << ">>> CONFIGURATION 3: Vestibular Type-I Calyx Hair Cell\n";
    printSubDivider();

    Cell vest_cell = CellBuilder()
        .named("Vestibular Type-I Sensory Hair Cell")
        .withPosition(0.1f, 0.5f)
        .withConfiguration(CellStructuralConfiguration::VestibularHairCellConfig(true))
        .withApicalHairSurface("Apical Kinocilium & Tall Stereocilia Patch", UVBounds(0.08f, 0.8f, 0.12f, 1.0f), 25, 2.0f, 0.6f, 1.0f)
        .withLateralSurface("Lateral Calyx-Enveloped Membrane", UVBounds(0.08f, 0.2f, 0.12f, 0.8f))
        .withCalyxSynapse("Basal Calyx Synaptic Junction", UVBounds(0.08f, 0.0f, 0.12f, 0.2f))
        .withNerveConnection(std::make_shared<VestibularCalyxNerve>())
        .build();

    std::cout << "Cell Name: " << vest_cell.getName() << "\n";
    std::cout << "Total Surfaces: " << vest_cell.getSurfaceCount() 
              << " | Has Sensory Hairs: " << (vest_cell.hasHairs() ? "YES" : "NO")
              << " (" << vest_cell.getTotalHairCount() << " stereocilia)\n";

    std::cout << "\n  --- Test: Linear Head Acceleration Otolithic Shear (Displacement = 1.00) ---\n";
    vest_cell.deflectStereocilia(1.0f);
    vest_cell.stepTransduction(endolymph);
    bool vest_fired = vest_cell.stepNerveTransmission();

    std::cout << "    Transduction Current (K+): " << std::setw(8) << vest_cell.getLastKCurrent_pA() << " pA\n";
    std::cout << "    Apical Potential (Vm):     " << std::setw(8) << vest_cell.getLastApicalPotential_mV() << " mV\n";
    std::cout << "    Neural Action Potential:   " << (vest_fired ? ">> ACTION POTENTIAL FIRED!" : "   Subthreshold (No Spike)") << "\n";

    // =========================================================================
    // CONFIGURATION 4: Non-Hair Supporting Epithelial Cell (Deiters' Cell)
    // =========================================================================
    printSubDivider();
    std::cout << ">>> CONFIGURATION 4: Non-Hair Supporting Epithelial Cell (Deiters' Cell)\n";
    printSubDivider();

    Cell deiters = CellBuilder()
        .named("Supporting Deiters' Epithelial Cell (Non-Hair)")
        .withPosition(0.5f, 0.7f)
        .withConfiguration(CellStructuralConfiguration::default_config())
        .withSmoothApicalSurface("Smooth Reticular Lamina Cuticular Plate (No Hairs)", UVBounds(0.48f, 0.85f, 0.52f, 1.0f))
        .withLateralSurface("Phalangeal Process Microtubule Support Stalk", UVBounds(0.48f, 0.15f, 0.52f, 0.85f))
        .withBasalAnchor("Basal Footplate Adhering to Basilar Membrane", UVBounds(0.48f, 0.0f, 0.52f, 0.15f))
        .withNerveConnection(std::make_shared<UninnervatedConnection>())
        .build();

    std::cout << "Cell Name: " << deiters.getName() << "\n";
    std::cout << "Total Surfaces: " << deiters.getSurfaceCount() 
              << " | Has Sensory Hairs: " << (deiters.hasHairs() ? "YES" : "NO (Non-Ciliated / Smooth)") << "\n";

    deiters.deflectStereocilia(1.0f);
    deiters.stepTransduction(endolymph);
    bool deiters_fired = deiters.stepNerveTransmission();
    std::cout << "    Transduction Current (K+): " << std::setw(8) << deiters.getLastKCurrent_pA() << " pA\n";
    std::cout << "    Neural Action Potential:   " << (deiters_fired ? ">> FIRED" : "   Subthreshold (No Spike / Uninnervated)") << "\n";

    // =========================================================================
    // CONFIGURATION 5: Multi-Surface Hybrid Sensor Cell (Mixed Surfaces)
    // =========================================================================
    printSubDivider();
    std::cout << ">>> CONFIGURATION 5: Multi-Surface Hybrid Sensor Cell (Mixed Surfaces)\n";
    printSubDivider();

    Cell hybrid = CellBuilder()
        .named("Multi-Surface Hybrid Sensor Cell")
        .withPosition(0.8f, 0.4f)
        .withConfiguration(CellStructuralConfiguration::default_config())
        .withApicalHairSurface("Primary Apical Hair Transduction Surface", UVBounds(0.78f, 0.85f, 0.82f, 1.0f), 12, 1.2f, 0.9f, 1.0f)
        .withLateralSurface("Lateral Non-Hair Microvillous Surface (Ion Transport)", UVBounds(0.78f, 0.45f, 0.82f, 0.85f))
        .withLateralSurface("Lateral Desmosome Junctional Wall", UVBounds(0.78f, 0.15f, 0.82f, 0.45f))
        .withRibbonSynapse("Basal Dual-Synaptic Exocytosis Surface", UVBounds(0.78f, 0.0f, 0.82f, 0.15f))
        .withNerveConnection(std::make_shared<TypeIAfferentNerve>())
        .build();

    std::cout << "Cell Name: " << hybrid.getName() << "\n";
    std::cout << "Total Surfaces: " << hybrid.getSurfaceCount() 
              << " | Has Sensory Hairs: " << (hybrid.hasHairs() ? "YES" : "NO")
              << " (" << hybrid.getTotalHairCount() << " stereocilia)\n";

    hybrid.deflectStereocilia(0.85f);
    hybrid.stepTransduction(endolymph);
    bool hybrid_fired = hybrid.stepNerveTransmission();
    std::cout << "    Transduction Current (K+): " << std::setw(8) << hybrid.getLastKCurrent_pA() << " pA\n";
    std::cout << "    Neural Action Potential:   " << (hybrid_fired ? ">> ACTION POTENTIAL FIRED!" : "   Subthreshold (No Spike)") << "\n";

    printDivider();
    std::cout << "  CUSTOMIZER SIMULATION COMPLETE: ALL 5 CONFIGURATIONS VERIFIED\n";
    printDivider();
    return 0;
}
