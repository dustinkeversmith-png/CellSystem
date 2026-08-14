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
    printHeader("DEMONSTRATION: RESIDENT MICROGLIA IMMUNE CELL & ACTIVATION");

    std::cout << "Description:\n";
    std::cout << "  Demonstrates a resident microglial immune cell built via NeuronBuilder\n";
    std::cout << "  with highly ramified surveillance tentacles. Models detection of extracellular ATP danger\n";
    std::cout << "  signals (DAMPs) via purinergic P2Y receptors, rapid chemotactic tentacle extension,\n";
    std::cout << "  and transformation from resting ramified to activated amoeboid phagocyte.\n\n";

    // Build Microglia with 6 ramified surveillance tentacles and no axon
    std::shared_ptr<NeuronBase> microglia = NeuronBuilder()
        .named("Brain Parenchyma Resident Microglia")
        .withType("Microglia")
        .withRole("immune_sentinel")
        .withPosition(0.50f, 0.50f)
        .withSurveillanceTentacles(6, 80.0f)
        .withoutAxon()
        .buildShared();

    std::cout << "1. Resting Surveillance State:\n";
    std::cout << "  - Cell Name: " << microglia->getName() << "\n";
    std::cout << "  - Cell Type: " << microglia->getNeuronType() << " | Role: " << microglia->getNeuronRole() << "\n";
    std::cout << "  - Surveillance Tentacles: " << microglia->getPeripheralCount() << " dynamic ramified processes\n";
    std::cout << "  - Activation State: " << microglia->getMicrogliaState() << "\n";
    std::cout << "  - Phagocytosed Debris: " << microglia->getPhagocytosedDebris() << " particles\n";

    std::cout << "\n2. Phase A: Minor Distant ATP Gradient (5 uM ATP Leak - Priming State):\n";
    microglia->activateMicroglia(5.0f);
    std::cout << "  - Activation State: " << microglia->getMicrogliaState() << "\n";
    std::cout << "  - Surveillance processes polarize towards the ATP concentration gradient.\n";

    std::cout << "\n3. Phase B: Acute Focal Brain Injury (50 uM ATP Burst + Cellular Debris):\n";
    microglia->activateMicroglia(50.0f);
    int cleared = microglia->phagocytoseDebris(25);

    std::cout << "  - Activation State: " << microglia->getMicrogliaState() << "\n";
    std::cout << "  - Morphological Transition: Tentacles retract into motile phagocytic lamellipodia!\n";
    std::cout << "  - Phagocytosed Debris Cleared: " << cleared << " debris units engulfed\n";
    std::cout << "  - Result: Microglia clears neurotoxic debris and releases neuroprotective cytokines!\n";

    printHeader("MICROGLIA DEMONSTRATION COMPLETE");
    return 0;
}
