#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <memory>

#include "ganglion/neurons/motor_neuron.hpp"
#include "cell/structure/basolateral_base/synaptic_gap/synaptic_gap.hpp"

void printHeader(const std::string& title) {
    std::cout << "\n" << std::string(92, '=') << "\n";
    std::cout << "  " << title << "\n";
    std::cout << std::string(92, '=') << "\n";
}

int main() {
    printHeader("DEMONSTRATION: MULTIPOLAR SPINAL ALPHA MOTOR NEURON");

    std::cout << "Description:\n";
    std::cout << "  Demonstrates an alpha motor neuron in the ventral spinal horn integrating excitatory (AMPA)\n";
    std::cout << "  and inhibitory (GABA_A) inputs across multiple dendritic branches, firing down an A-alpha\n";
    std::cout << "  axon, and transmitting Acetylcholine (ACh) to muscle motor endplates.\n\n";

    MotorNeuron motor_neuron("Spinal Alpha Motor Neuron", UVPoint(0.5f, 0.5f));
    SynapticGap neuromuscular_junction;

    std::cout << "1. Structural Architecture:\n";
    std::cout << "  - Neuron Class: " << motor_neuron.getNeuronClassName() << "\n";
    std::cout << "  - Dendritic Arbor: " << motor_neuron.getPeripheralCount() << " multipolar branches\n";
    std::cout << "  - Axon: " << motor_neuron.getAxon()->getName() << " (Conduction Velocity = "
              << motor_neuron.getAxon()->getConductionVelocity() << " m/s, Length = "
              << motor_neuron.getAxon()->getLength() << " mm)\n";

    std::cout << "\n2. Test A: Integrated Excitatory Drive (Descending Corticospinal Volley):\n";
    // Excite branches 0, 1, and 2 with glutamate
    motor_neuron.receiveSynapticInput(0, 300.0f);
    motor_neuron.receiveSynapticInput(1, 300.0f);
    motor_neuron.receiveSynapticInput(2, 300.0f);

    bool fired = motor_neuron.stepNeuron();
    motor_neuron.communicate(neuromuscular_junction, 1200.0f); // Release ACh at NMJ

    std::cout << "  - Axon Hillock Integrated Potential: " << motor_neuron.getAxonHillockPotential() << " mV\n";
    std::cout << "  - Motor Axon Spike: " << (fired ? ">> ACTION POTENTIAL FIRED!" : "Subthreshold") << "\n";
    std::cout << "  - Neuromuscular Junction ACh Released: " << neuromuscular_junction.getGlutamateConcentration_uM() << " uM (ACh)\n";

    std::cout << "\n3. Test B: Renshaw Cell Recurrent Inhibition (GABA Input on Branch 3):\n";
    motor_neuron.reset();
    neuromuscular_junction.clear();

    // High inhibitory input suppresses firing
    motor_neuron.receiveSynapticInput(3, 500.0f); // High GABA_A inhibition
    bool inhibited_fired = motor_neuron.stepNeuron();

    std::cout << "  - Axon Hillock Hyperpolarized Potential: " << motor_neuron.getAxonHillockPotential() << " mV\n";
    std::cout << "  - Motor Output: " << (inhibited_fired ? ">> FIRED" : "INHIBITED / SUBTHRESHOLD (Muscle relaxes)") << "\n";

    printHeader("MOTOR NEURON DEMONSTRATION COMPLETE");
    return 0;
}
