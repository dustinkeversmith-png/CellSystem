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
    printHeader("DEMONSTRATION: BIPOLAR / PSEUDOUNIPOLAR SENSORY NEURON");

    std::cout << "Description:\n";
    std::cout << "  Demonstrates a bipolar sensory neuron (e.g. Spiral/Scarpa's Ganglion) built via NeuronBuilder,\n";
    std::cout << "  receiving glutamate from a presynaptic hair cell ribbon synapse, generating dendritic EPSPs,\n";
    std::cout << "  and conducting all-or-none action potentials along a myelinated axon to the brainstem.\n\n";

    // Build sensory neuron using fluent NeuronBuilder
    std::shared_ptr<NeuronBase> sensory_neuron = NeuronBuilder()
        .named("Type-I Auditory Sensory Neuron")
        .withType("SensoryNeuron")
        .withRole("primary_afferent")
        .withPosition(0.25f, 0.50f)
        .withSensoryDendrite("Peripheral Dendritic Terminal", 80.0f, 1.5f, 5.0f)
        .withMyelinatedAxon(25.0f, 30.0f, 3.0f)
        .buildShared();

    SynapticGap presynaptic_gap;

    std::cout << "1. Structural Architecture:\n";
    std::cout << "  - Neuron Name: " << sensory_neuron->getName() << "\n";
    std::cout << "  - Neuron Type: " << sensory_neuron->getNeuronType() << " | Role: " << sensory_neuron->getNeuronRole() << "\n";
    std::cout << "  - Peripherals: " << sensory_neuron->getPeripheralCount() << " peripheral dendritic process (AMPA receptor)\n";
    std::cout << "  - Axon: " << sensory_neuron->getAxon()->getName() << " (Conduction Velocity = "
              << sensory_neuron->getAxon()->getConductionVelocity() << " m/s)\n";
    std::cout << "  - Resting Soma Potential: " << sensory_neuron->getAxonHillockPotential() << " mV\n";

    std::cout << "\n2. Presynaptic Excitation (Acoustic Waveform Exocytosis = 800 uM Glutamate):\n";
    presynaptic_gap.flood(800.0f);
    sensory_neuron->receiveSynapticInput(0, presynaptic_gap.getGlutamateConcentration_uM());

    bool fired = sensory_neuron->stepNeuron();

    std::cout << "  - Dendrite Terminal Potential: " << sensory_neuron->getPeripherals()[0]->getLocalPotential() << " mV\n";
    std::cout << "  - Soma / Axon Hillock Potential: " << sensory_neuron->getAxonHillockPotential() << " mV\n";
    std::cout << "  - Axonal Membrane Potential: " << sensory_neuron->getAxon()->getPotential() << " mV\n";
    std::cout << "  - Spike Output: " << (fired ? ">> ACTION POTENTIAL FIRED!" : "Subthreshold") << "\n";
    std::cout << "  - Total Spikes Fired: " << sensory_neuron->getAxon()->getTotalSpikes() << "\n";

    printHeader("SENSORY NEURON DEMONSTRATION COMPLETE");
    return 0;
}
