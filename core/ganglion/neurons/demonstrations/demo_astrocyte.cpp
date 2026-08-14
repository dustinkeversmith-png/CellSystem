#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <memory>

#include "ganglion/neurons/astrocyte.hpp"
#include "ganglion/neurons/peripherals/glial_endfoot.hpp"

void printHeader(const std::string& title) {
    std::cout << "\n" << std::string(92, '=') << "\n";
    std::cout << "  " << title << "\n";
    std::cout << std::string(92, '=') << "\n";
}

int main() {
    printHeader("DEMONSTRATION: ASTROCYTE MACROGLIA (TRIPARTITE SYNAPSE & BBB END-FEET)");

    std::cout << "Description:\n";
    std::cout << "  Demonstrates a star-shaped protoplasmic astrocyte with perivascular end-feet contacting\n";
    std::cout << "  cerebral blood capillaries (Blood-Brain Barrier) and perisynaptic processes ensheathing\n";
    std::cout << "  neuronal synapses for extracellular K+ spatial buffering, glutamate clearance, and Ca2+ signaling.\n\n";

    Astrocyte astrocyte("Protoplasmic Cortical Astrocyte", UVPoint(0.5f, 0.5f));

    std::cout << "1. Structural Architecture:\n";
    std::cout << "  - Glial Class: " << astrocyte.getNeuronClassName() << "\n";
    std::cout << "  - Radiating Processes: " << astrocyte.getPeripheralCount() << " glial tentacles & end-feet\n";
    std::cout << "  - Axon: None (Non-spiking homeostatic macroglial cell)\n";

    std::cout << "\n2. High-Frequency Neuronal Firing -> Extracellular Potassium Elevation ([K+]o = 8.5 mM):\n";
    astrocyte.bufferExtracellularPotassium(8.5f);

    std::cout << "  - Baseline Extracellular [K+]o: 3.0 mM\n";
    std::cout << "  - Elevated [K+]o during Seizure/Spike Burst: 8.5 mM\n";
    std::cout << "  - Astrocyte Spatial K+ Buffered: " << astrocyte.getTotalPotassiumBuffered() << " mM\n";
    std::cout << "  - Result: Protects neighboring neurons from excitotoxic depolarization!\n";

    std::cout << "\n3. Tripartite Synaptic Glutamate Clearance & Calcium Wave Signaling:\n";
    auto endfoot = std::dynamic_pointer_cast<GlialEndfoot>(astrocyte.getPeripherals()[0]);
    if (endfoot) {
        endfoot->uptakeGlutamate(500.0f);
        std::cout << "  - Synaptic Cleft Glutamate Cleared via GLT-1: " << endfoot->getGlutamateCleared() << " uM\n";
    }

    astrocyte.propagateCalciumWave(15.0f);
    std::cout << "  - Intracellular Calcium Wave Amplitude: " << astrocyte.getCalciumWave() << " uM Ca2+\n";
    std::cout << "  - Triggers release of gliotransmitters (D-serine, ATP) to modulate synaptic plasticity!\n";

    printHeader("ASTROCYTE DEMONSTRATION COMPLETE");
    return 0;
}
