#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <memory>

#include "ganglion/neurons/microglia.hpp"

void printHeader(const std::string& title) {
    std::cout << "\n" << std::string(92, '=') << "\n";
    std::cout << "  " << title << "\n";
    std::cout << std::string(92, '=') << "\n";
}

int main() {
    printHeader("DEMONSTRATION: RESIDENT MICROGLIA IMMUNE CELL & ACTIVATION");

    std::cout << "Description:\n";
    std::cout << "  Demonstrates a resident microglial immune cell with highly ramified surveillance tentacles.\n";
    std::cout << "  Models detection of extracellular ATP danger signals (DAMPs) via purinergic P2Y receptors,\n";
    std::cout << "  rapid chemotactic tentacle extension, and transformation from resting ramified to activated amoeboid phagocyte.\n\n";

    Microglia microglia("Brain Parenchyma Resident Microglia", UVPoint(0.5f, 0.5f));

    std::cout << "1. Resting Surveillance State:\n";
    std::cout << "  - Cell Type: " << microglia.getNeuronClassName() << "\n";
    std::cout << "  - Surveillance Tentacles: " << microglia.getPeripheralCount() << " dynamic ramified processes\n";
    std::cout << "  - Activation State: " << (microglia.getState() == Microglia::ActivationState::Ramified_Surveillance ? "RAMIFIED (Resting Surveillance)" : "ACTIVATED") << "\n";
    std::cout << "  - Phagocytosed Debris: " << microglia.getPhagocytosedDebris() << " particles\n";

    std::cout << "\n2. Phase A: Minor Distant ATP Gradient (5 uM ATP Leak - Priming State):\n";
    microglia.senseInjuryAndActivate(5.0f);
    std::cout << "  - Activation State: " << (microglia.getState() == Microglia::ActivationState::Primed_Reactive ? "PRIMED / REACTIVE" : "RAMIFIED") << "\n";
    std::cout << "  - Surveillance processes polarize towards the ATP concentration gradient.\n";

    std::cout << "\n3. Phase B: Acute Focal Brain Injury (50 uM ATP Burst + Cellular Debris):\n";
    microglia.senseInjuryAndActivate(50.0f);

    std::cout << "  - Activation State: " << (microglia.getState() == Microglia::ActivationState::Amoeboid_Phagocytic ? "AMOEBOID / PHAGOCYTIC (Fully Activated)" : "PRIMED") << "\n";
    std::cout << "  - Morphological Transition: Tentacles retract into motile phagocytic lamellipodia!\n";
    std::cout << "  - Phagocytosed Debris Cleared: " << microglia.getPhagocytosedDebris() << " debris units engulfed\n";
    std::cout << "  - Result: Microglia clears neurotoxic debris and releases neuroprotective cytokines!\n";

    printHeader("MICROGLIA DEMONSTRATION COMPLETE");
    return 0;
}
