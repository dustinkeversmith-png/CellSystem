#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <memory>

#include "ganglion/neurons/builder/neuron_builder.hpp"
#include "cell/structure/attachements/synaptic_gap/synaptic_gap.hpp"

void printHeader(const std::string& title) {
    std::cout << "\n" << std::string(92, '=') << "\n";
    std::cout << "  " << title << "\n";
    std::cout << std::string(92, '=') << "\n";
}

int main() {
    printHeader("DEMONSTRATION: CORTICAL PYRAMIDAL NEURON WITH DENDRITIC SPINES");

    std::cout << "Description:\n";
    std::cout << "  Demonstrates a cerebral cortical pyramidal neuron built via NeuronBuilder\n";
    std::cout << "  with a distinct apical dendritic trunk, basal dendritic skirt, mushroom dendritic spines\n";
    std::cout << "  (with AMPA & NMDA coincidence detectors), and a branching axon with recurrent collaterals.\n\n";

    // Construct Pyramidal Neuron with apical trunk + 6 spines and 3 basal branches
    std::shared_ptr<NeuronBase> pyramidal_neuron = NeuronBuilder()
        .named("Neocortical Layer V Pyramidal Neuron")
        .withType("PyramidalNeuron")
        .withRole("projection_integrator")
        .withPosition(0.50f, 0.50f)
        .withDendriticBranch("Apical Dendritic Trunk", 400.0f, 3.5f, "AMPA")
        .withSpines(6, DendriticSpine::SpineType::Mushroom)
        .withDendriticBranch("Basal Dendrite 1", 150.0f, 2.0f, "AMPA")
        .withDendriticBranch("Basal Dendrite 2", 150.0f, 2.0f, "AMPA")
        .withDendriticBranch("Basal Dendrite 3", 150.0f, 2.0f, "AMPA")
        .withAxonChain(2, 30.0f, 40.0f)
        .buildShared();

    std::cout << "1. Structural Morphology:\n";
    std::cout << "  - Neuron Name: " << pyramidal_neuron->getName() << "\n";
    std::cout << "  - Neuron Type: " << pyramidal_neuron->getNeuronType() << " | Role: " << pyramidal_neuron->getNeuronRole() << "\n";
    std::cout << "  - Peripheral Processes: " << pyramidal_neuron->getPeripheralCount() << " dendritic trees (1 Apical Trunk + 3 Basal Dendrites)\n";
    
    auto apical_branch = std::dynamic_pointer_cast<DendriteBranch>(pyramidal_neuron->getPeripherals()[0]);
    std::cout << "  - Apical Dendrite Length: " << apical_branch->getLength() << " um | Spine Count: "
              << apical_branch->getSpineCount() << " mushroom spines\n";
    std::cout << "  - Axon Tree: " << pyramidal_neuron->getAxon()->getName() << "\n";

    std::cout << "\n2. Synaptic Integration Across Apical & Basal Arbor:\n";
    pyramidal_neuron->receiveSynapticInput(0, 500.0f); // Glutamate onto apical spines
    pyramidal_neuron->receiveSynapticInput(1, 400.0f); // Glutamate onto basal tree

    bool fired = pyramidal_neuron->stepNeuron();

    std::cout << "  - Apical Branch Local Potential: " << pyramidal_neuron->getPeripherals()[0]->getLocalPotential() << " mV\n";
    std::cout << "  - Basal Branch Local Potential:  " << pyramidal_neuron->getPeripherals()[1]->getLocalPotential() << " mV\n";
    std::cout << "  - Integrated Axon Hillock Potential: " << pyramidal_neuron->getAxonHillockPotential() << " mV\n";
    std::cout << "  - Spiking Output: " << (fired ? ">> ACTION POTENTIAL FIRED!" : "Subthreshold") << "\n";

    printHeader("PYRAMIDAL NEURON DEMONSTRATION COMPLETE");
    return 0;
}
