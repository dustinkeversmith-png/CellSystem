#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <memory>

#include "ganglion/neurons/builder/neuron_builder.hpp"

void printHeader(const std::string& title) {
    std::cout << "\n" << std::string(92, '=') << "\n";
    std::cout << "  " << title << "\n";
    std::cout << std::string(92, '=') << "\n";
}

int main() {
    printHeader("DEMONSTRATION: ASTROCYTE MACROGLIA (TRIPARTITE SYNAPSE & BBB END-FEET)");

    std::cout << "Description:\n";
    std::cout << "  Demonstrates a star-shaped protoplasmic astrocyte built via NeuronBuilder\n";
    std::cout << "  with perivascular end-feet contacting cerebral blood capillaries (Blood-Brain Barrier)\n";
    std::cout << "  and perisynaptic processes ensheathing neuronal synapses for extracellular K+ spatial buffering,\n";
    std::cout << "  glutamate clearance, and Ca2+ signaling.\n\n";

    // Build Protoplasmic Astrocyte with 5 radiating glial end-feet / processes and no axon
    std::shared_ptr<NeuronBase> astrocyte = NeuronBuilder()
        .named("Protoplasmic Cortical Astrocyte")
        .withType("Astrocyte")
        .withRole("homeostatic_macroglia")
        .withPosition(0.50f, 0.50f)
        .withGlialEndfoot("Cerebral Blood Capillary (BBB)", 60.0f, 6.0f)
        .withGlialEndfoot("Tripartite Synapse Cleft A", 45.0f, 3.5f)
        .withGlialEndfoot("Tripartite Synapse Cleft B", 45.0f, 3.5f)
        .withGlialEndfoot("Perisynaptic Envelope", 50.0f, 4.0f)
        .withGlialEndfoot("Pial Surface Glial Limitans", 80.0f, 7.0f)
        .withoutAxon()
        .buildShared();

    std::cout << "1. Structural Architecture:\n";
    std::cout << "  - Glial Name: " << astrocyte->getName() << "\n";
    std::cout << "  - Glial Type: " << astrocyte->getNeuronType() << " | Role: " << astrocyte->getNeuronRole() << "\n";
    std::cout << "  - Radiating Processes: " << astrocyte->getPeripheralCount() << " glial tentacles & end-feet\n";
    std::cout << "  - Axon: " << (astrocyte->getAxon() ? astrocyte->getAxon()->getName() : "None (Non-spiking homeostatic macroglial cell)") << "\n";

    std::cout << "\n2. High-Frequency Neuronal Firing -> Extracellular Potassium Elevation ([K+]o = 8.5 mM):\n";
    float baseline_ko = 3.0f;
    float elevated_ko = 8.5f;
    float buffered = astrocyte->bufferExtracellularPotassium(elevated_ko);

    std::cout << "  - Baseline Extracellular [K+]o: " << baseline_ko << " mM\n";
    std::cout << "  - Elevated [K+]o during Seizure/Spike Burst: " << elevated_ko << " mM\n";
    std::cout << "  - Astrocyte Spatial K+ Buffered: " << buffered << " mM\n";
    std::cout << "  - Result: Protects neighboring neurons from excitotoxic depolarization!\n";

    std::cout << "\n3. Tripartite Synaptic Glutamate Clearance & Calcium Wave Signaling:\n";
    float cleared_glu = astrocyte->clearSynapticGlutamate(450.0f);

    std::cout << "  - Synaptic Cleft Glutamate Cleared via GLT-1: " << cleared_glu << " uM\n";
    std::cout << "  - Intracellular Calcium Wave Amplitude: " << astrocyte->getIntracellularCalcium() << " uM Ca2+\n";
    std::cout << "  - Triggers release of gliotransmitters (D-serine, ATP) to modulate synaptic plasticity!\n";

    printHeader("ASTROCYTE DEMONSTRATION COMPLETE");
    return 0;
}
