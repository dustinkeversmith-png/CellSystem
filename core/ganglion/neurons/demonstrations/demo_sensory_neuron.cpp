#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <memory>

#include "ganglion/neurons/sensory_neuron.hpp"
#include "cell/structure/basolateral_base/synaptic_gap/synaptic_gap.hpp"

void printHeader(const std::string& title) {
    std::cout << "\n" << std::string(92, '=') << "\n";
    std::cout << "  " << title << "\n";
    std::cout << std::string(92, '=') << "\n";
}

int main() {
    printHeader("DEMONSTRATION: BIPOLAR / PSEUDOUNIPOLAR SENSORY NEURON");

    std::cout << "Description:\n";
    std::cout << "  Demonstrates a bipolar sensory neuron (e.g. Spiral/Scarpa's Ganglion) receiving\n";
    std::cout << "  glutamate from a presynaptic hair cell ribbon synapse, generating dendritic EPSPs,\n";
    std::cout << "  and conducting all-or-none action potentials along a myelinated axon to the brainstem.\n\n";

    SensoryNeuron sensory_neuron("Type-I Auditory Sensory Neuron", UVPoint(0.25f, 0.50f));
    SynapticGap presynaptic_gap;

    std::cout << "1. Structural Architecture:\n";
    std::cout << "  - Neuron Class: " << sensory_neuron.getNeuronClassName() << "\n";
    std::cout << "  - Peripherals: " << sensory_neuron.getPeripheralCount() << " peripheral dendritic process (AMPA receptor)\n";
    std::cout << "  - Axon: " << sensory_neuron.getAxon()->getName() << " (Conduction Velocity = "
              << sensory_neuron.getAxon()->getConductionVelocity() << " m/s)\n";
    std::cout << "  - Resting Soma Potential: " << sensory_neuron.getAxonHillockPotential() << " mV\n";

    std::cout << "\n2. Presynaptic Excitation (Acoustic Waveform Exocytosis = 800 uM Glutamate):\n";
    presynaptic_gap.flood(800.0f);
    sensory_neuron.receiveSynapticInput(0, presynaptic_gap.getGlutamateConcentration_uM());

    bool fired = sensory_neuron.stepNeuron();

    std::cout << "  - Dendrite Terminal Potential: " << sensory_neuron.getPeripherals()[0]->getLocalPotential() << " mV\n";
    std::cout << "  - Soma / Axon Hillock Potential: " << sensory_neuron.getAxonHillockPotential() << " mV\n";
    std::cout << "  - Axonal Membrane Potential: " << sensory_neuron.getAxon()->getPotential() << " mV\n";
    std::cout << "  - Spike Output: " << (fired ? ">> ACTION POTENTIAL FIRED!" : "Subthreshold") << "\n";
    std::cout << "  - Total Spikes Fired: " << sensory_neuron.getAxon()->getTotalSpikes() << "\n";

    printHeader("SENSORY NEURON DEMONSTRATION COMPLETE");
    return 0;
}
