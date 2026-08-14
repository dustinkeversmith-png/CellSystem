#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <memory>

#include "geometry/vector3.hpp"
#include "geometry/uv_coords.hpp"
#include "fluid/fluid.hpp"
#include "organ/membranous_labyrinth.hpp"

void printHeader(const std::string& title) {
    std::cout << "\n" << std::string(92, '=') << "\n";
    std::cout << "  " << title << "\n";
    std::cout << std::string(92, '=') << "\n";
}

void printSubHeader(const std::string& title) {
    std::cout << "\n--- " << title << " ---\n";
}

void runKinematicExperiment(
    MembranousLabyrinth& labyrinth,
    const Vector3& angular_accel,
    const Vector3& linear_accel,
    const std::string& experiment_name,
    const std::string& description
) {
    labyrinth.reset();
    printSubHeader(experiment_name + "\n    [" + description + "]");

    // Process kinematic step
    labyrinth.processHeadKinematics(angular_accel, linear_accel);

    auto& lat_canal = labyrinth.getLateralCanal();
    auto& ant_canal = labyrinth.getAnteriorCanal();
    auto& post_canal = labyrinth.getPosteriorCanal();

    auto& lat_amp = labyrinth.getLateralAmpulla();
    auto& ant_amp = labyrinth.getAnteriorAmpulla();
    auto& post_amp = labyrinth.getPosteriorAmpulla();

    auto& utricle = labyrinth.getUtricle();
    auto& saccule = labyrinth.getSaccule();
    auto& ganglion = labyrinth.getVestibularGanglion();
    auto& nerve = labyrinth.getVestibularNerve();

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "  [1. Semicircular Ducts & Ampullae]:\n";
    std::cout << "    - Lateral Duct:   Flow = " << std::setw(6) << lat_canal.getSemicircularDuct()->getFlowVelocity() << " mm/s | Cupula = " << std::setw(6) << lat_amp.getCupula().getDeflectionAngleDeg() << " deg | Hair Vm = " << std::setw(6) << lat_amp.getCrista().getHairCells()[0].getLastApicalPotential_mV() << " mV\n";
    std::cout << "    - Anterior Duct:  Flow = " << std::setw(6) << ant_canal.getSemicircularDuct()->getFlowVelocity() << " mm/s | Cupula = " << std::setw(6) << ant_amp.getCupula().getDeflectionAngleDeg() << " deg | Hair Vm = " << std::setw(6) << ant_amp.getCrista().getHairCells()[0].getLastApicalPotential_mV() << " mV\n";
    std::cout << "    - Posterior Duct: Flow = " << std::setw(6) << post_canal.getSemicircularDuct()->getFlowVelocity() << " mm/s | Cupula = " << std::setw(6) << post_amp.getCupula().getDeflectionAngleDeg() << " deg | Hair Vm = " << std::setw(6) << post_amp.getCrista().getHairCells()[0].getLastApicalPotential_mV() << " mV\n";
    std::cout << "    - Common Crus Return Flow: " << labyrinth.getCommonCrus().getFlowVelocity() << " mm/s\n";

    std::cout << "\n  [2. Otolith Organs (Utricle & Saccule)]:\n";
    std::cout << "    - Macula Utriculi (Horiz): Crystal Shear = " << std::setw(6) << utricle.getMacula().getOtolithMembrane().getDisplacementMagnitude_um() << " um | Hair Vm = " << std::setw(6) << utricle.getMacula().getHairCells()[0].getLastApicalPotential_mV() << " mV\n";
    std::cout << "    - Macula Sacculi (Vert):   Crystal Shear = " << std::setw(6) << saccule.getMacula().getOtolithMembrane().getDisplacementMagnitude_um() << " um | Hair Vm = " << std::setw(6) << saccule.getMacula().getHairCells()[0].getLastApicalPotential_mV() << " mV\n";

    std::cout << "\n  [3. Scarpa's Ganglion & Vestibular Nerve]:\n";
    std::cout << "    - Superior Division Spikes: " << std::setw(3) << ganglion.getSuperiorSpikes() << " (Ant + Lat Ampullae + Utricle)\n";
    std::cout << "    - Inferior Division Spikes: " << std::setw(3) << ganglion.getInferiorSpikes() << " (Post Ampulla + Saccule)\n";
    std::cout << "    - Compound Action Potential (CAP): " << nerve.getCurrentCAP() << " uV\n";
}

int main() {
    printHeader("MODULAR MEMBRANOUS LABYRINTH & DUCT FLOW SIMULATION\n  SEMICIRCULAR CANALS, AMPULLAE, UTRICLE, SACCULE, SCARPA'S GANGLION");

    std::cout << "Initializing complete topological labyrinth architecture...\n";
    std::cout << "  - 3 Semicircular Ducts: Lateral (Yaw), Anterior (Pitch), Posterior (Roll)\n";
    std::cout << "  - 3 Bony Canals enclosing Perilymph space (0 mV)\n";
    std::cout << "  - 3 Ampullae with Gelatinous Cupulae & Crista Ampullaris (Type-I & Type-II Hair Cells)\n";
    std::cout << "  - Common Crus (Crus Commune) merging non-ampullated anterior + posterior return flow\n";
    std::cout << "  - Utricle (Macula Utriculi) with dense Otoconia crystals (horizontal acceleration)\n";
    std::cout << "  - Saccule (Macula Sacculi) with Otoconia crystals (vertical acceleration / gravity)\n";
    std::cout << "  - Ductus Reuniens (connecting saccule to cochlea) & Endolymphatic Sac (fluid homeostasis)\n";
    std::cout << "  - Vestibular Ganglion of Scarpa (Superior & Inferior divisions) & Vestibular Nerve\n";

    MembranousLabyrinth labyrinth;

    printHeader("RUNNING 3D VESTIBULAR FLUID FLOW & ACCELERATION EXPERIMENTS");

    // =========================================================================
    // EXPERIMENT 1: Pure Yaw Head Rotation (Turning head Left/Right)
    // =========================================================================
    runKinematicExperiment(
        labyrinth,
        Vector3(0.0f, 0.0f, 50.0f), // Angular accel about Z (yaw) = 50 rad/s^2
        Vector3(0.0f, 0.0f, 0.0f),  // No linear acceleration
        "EXPERIMENT 1: Pure Yaw Angular Rotation (Horizontal Plane)",
        "Stimulates Lateral Semicircular Duct; Anterior and Posterior Ducts remain quiet"
    );

    // =========================================================================
    // EXPERIMENT 2: Pure Pitch Head Rotation (Nodding head Up/Down)
    // =========================================================================
    runKinematicExperiment(
        labyrinth,
        Vector3(0.0f, 45.0f, 0.0f), // Angular accel about Y (pitch) = 45 rad/s^2
        Vector3(0.0f, 0.0f, 0.0f),
        "EXPERIMENT 2: Pure Pitch Angular Rotation (Sagittal Plane)",
        "Stimulates Anterior (Superior) Semicircular Duct & Anterior Ampulla"
    );

    // =========================================================================
    // EXPERIMENT 3: Pure Roll Head Rotation (Tilting head Ear to Shoulder)
    // =========================================================================
    runKinematicExperiment(
        labyrinth,
        Vector3(40.0f, 0.0f, 0.0f), // Angular accel about X (roll) = 40 rad/s^2
        Vector3(0.0f, 0.0f, 0.0f),
        "EXPERIMENT 3: Pure Roll Angular Rotation (Coronal Plane)",
        "Stimulates Posterior Semicircular Duct & Posterior Ampulla; Activates Inferior Division"
    );

    // =========================================================================
    // EXPERIMENT 4: Forward Linear Acceleration (Car Accelerating Forward)
    // =========================================================================
    runKinematicExperiment(
        labyrinth,
        Vector3(0.0f, 0.0f, 0.0f),  // No rotation
        Vector3(0.0f, 6.0f, 0.0f),  // Linear acceleration forward (Y = +6 m/s^2)
        "EXPERIMENT 4: Forward Linear Acceleration (Surge)",
        "Shifts Otoconia crystals on Macula Utriculi; Ducts remain quiet"
    );

    // =========================================================================
    // EXPERIMENT 5: Vertical Gravitational Jump / Elevator Drop
    // =========================================================================
    runKinematicExperiment(
        labyrinth,
        Vector3(0.0f, 0.0f, 0.0f),  // No rotation
        Vector3(0.0f, 0.0f, -5.0f), // Downward acceleration (Z = -5 m/s^2)
        "EXPERIMENT 5: Vertical Linear Acceleration (Heave / Elevator)",
        "Shifts Otoconia crystals on Macula Sacculi; Activates Inferior Division"
    );

    // =========================================================================
    // EXPERIMENT 6: Combined Multiaxial Aerobatic Maneuver
    // =========================================================================
    runKinematicExperiment(
        labyrinth,
        Vector3(30.0f, 35.0f, 40.0f), // 3D angular acceleration (pitch, roll, yaw)
        Vector3(4.0f, 5.0f, -3.0f),   // 3D linear acceleration
        "EXPERIMENT 6: Combined 3D Multiaxial Aerobatic Maneuver",
        "Simultaneous activation of all 3 semicircular ducts, 3 ampullae, common crus, utricle, and saccule"
    );

    printHeader("LABYRINTH SIMULATION COMPLETED SUCCESSFULLY");
    return 0;
}
