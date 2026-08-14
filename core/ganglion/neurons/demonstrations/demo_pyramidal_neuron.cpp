#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <memory>

#include "ganglion/neurons/pyramidal_neuron.hpp"
#include "ganglion/neurons/axon/axon_chain.hpp"

void printHeader(const std::string& title) {
    std::cout << "\n" << std::string(92, '=') << "\n";
    std::cout << "  " << title << "\n";
    std::cout << std::string(92, '=') << "\n";
}

int main() {
    printHeader("DEMONSTRATION: CORTICAL PYRAMIDAL NEURON WITH DENDRITIC SPINES");

    std::cout << "Description:\n";
    std::cout << "  Demonstrates a cerebral cortical pyramidal neuron with a distinct apical dendritic trunk,\n";
    std::cout << "  basal dendritic skirt, mushroom dendritic spines (with AMPA & NMDA coincidence detectors),\n";
    std::cout << "  and a branching axon with recurrent collaterals.\n\n";

    PyramidalNeuron pyramidal_neuron("Neocortical Layer II/III Pyramidal Neuron", UVPoint(0.3f, 0.4f));

    std::cout << "1. Structural Morphology:\n";
    std::cout << "  - Soma Shape: Triangular Pyramidal Body\n";
    std::cout << "  - Peripheral Processes: " << pyramidal_neuron.getPeripheralCount() << " dendritic trees (1 Apical Trunk + 3 Basal Dendrites)\n";

    auto apical = std::dynamic_pointer_cast<DendriteBranch>(pyramidal_neuron.getPeripherals()[0]);
    if (apical) {
        std::cout << "  - Apical Dendrite Length: " << apical->getLength() << " um | Spine Count: " << apical->getSpineCount() << " mushroom spines\n";
    }

    auto axon_chain = std::dynamic_pointer_cast<AxonChain>(pyramidal_neuron.getAxon());
    if (axon_chain) {
        std::cout << "  - Axon Chain Collaterals: " << axon_chain->getCollateralCount() << " branching collaterals\n";
    }

    std::cout << "\n2. Synaptic Integration Across Apical & Basal Arbor:\n";
    // Excite apical dendrite spines (Glutamate = 400 uM)
    pyramidal_neuron.receiveSynapticInput(0, 400.0f);
    // Excite basal dendrite 1
    pyramidal_neuron.receiveSynapticInput(1, 200.0f);

    bool fired = pyramidal_neuron.stepNeuron();

    std::cout << "  - Apical Branch Local Potential: " << pyramidal_neuron.getPeripherals()[0]->getLocalPotential() << " mV\n";
    std::cout << "  - Basal Branch Local Potential:  " << pyramidal_neuron.getPeripherals()[1]->getLocalPotential() << " mV\n";
    std::cout << "  - Integrated Axon Hillock Potential: " << pyramidal_neuron.getAxonHillockPotential() << " mV\n";
    std::cout << "  - Spiking Output: " << (fired ? ">> ACTION POTENTIAL FIRED!" : "Subthreshold") << "\n";

    if (axon_chain && fired) {
        std::cout << "  - Axon Collateral 1 Output: " << (axon_chain->getCollaterals()[0].released_this_step ? "Delivered to Target Nucleus" : "Quiet") << "\n";
        std::cout << "  - Axon Collateral 2 Output: " << (axon_chain->getCollaterals()[1].released_this_step ? "Recurrent Feedback to Local Interneuron" : "Quiet") << "\n";
    }

    printHeader("PYRAMIDAL NEURON DEMONSTRATION COMPLETE");
    return 0;
}
