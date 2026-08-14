#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <memory>

#include "ganglion/neurons/betz_cell.hpp"

void printHeader(const std::string& title) {
    std::cout << "\n" << std::string(92, '=') << "\n";
    std::cout << "  " << title << "\n";
    std::cout << std::string(92, '=') << "\n";
}

int main() {
    printHeader("DEMONSTRATION: GIANT BETZ PYRAMIDAL CELL (LAYER Vb MOTOR CORTEX)");

    std::cout << "Description:\n";
    std::cout << "  Demonstrates a giant Betz cell from Layer Vb of the primary motor cortex (M1).\n";
    std::cout << "  Features the largest soma in the human CNS (~100 um), massive apical and basal dendritic arbors,\n";
    std::cout << "  and an ultra-fast giant myelinated corticospinal axon (>75 m/s) driving voluntary motor execution.\n\n";

    BetzCell betz_cell("Primary Motor Cortex Layer Vb Betz Cell", UVPoint(0.1f, 0.8f));

    std::cout << "1. Giant Structural Metrics:\n";
    std::cout << "  - Cell Body Diameter: 90-100 um (Largest in mammalian CNS)\n";
    std::cout << "  - Dendritic Trees: " << betz_cell.getPeripheralCount() << " massive arborizations (1 Giant Apical + 5 Basal Trees)\n";

    auto apical = std::dynamic_pointer_cast<DendriteBranch>(betz_cell.getPeripherals()[0]);
    if (apical) {
        std::cout << "  - Giant Apical Trunk: Length = " << apical->getLength() << " um | Spine Count = " << apical->getSpineCount() << " mushroom spines\n";
    }

    std::cout << "  - Corticospinal Axon: " << betz_cell.getAxon()->getName()
              << " (Conduction Velocity = " << betz_cell.getAxon()->getConductionVelocity() << " m/s, Length = "
              << betz_cell.getAxon()->getLength() << " mm)\n";

    std::cout << "\n2. Voluntary Movement Command (High-Amplitude Cortical Drive = 1000 uM Glutamate):\n";
    // Excite apical trunk spines and basal trees
    betz_cell.receiveSynapticInput(0, 1000.0f);
    betz_cell.receiveSynapticInput(1, 500.0f);
    betz_cell.receiveSynapticInput(2, 500.0f);

    bool fired = betz_cell.stepNeuron();

    std::cout << "  - Giant Soma / Axon Hillock Potential: " << betz_cell.getAxonHillockPotential() << " mV\n";
    std::cout << "  - Corticospinal Tract Spike: " << (fired ? ">> RAPID CORTICOSPINAL ACTION POTENTIAL FIRED!" : "Subthreshold") << "\n";
    std::cout << "  - Axonal Membrane Spike Peak: " << betz_cell.getAxon()->getPotential() << " mV\n";
    std::cout << "  - Time to reach lumbar spinal cord (1 meter): ~13.3 milliseconds (Ultra-fast reaction time!)\n";

    printHeader("BETZ CELL DEMONSTRATION COMPLETE");
    return 0;
}
