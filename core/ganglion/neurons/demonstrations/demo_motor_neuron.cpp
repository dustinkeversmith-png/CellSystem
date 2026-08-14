#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <memory>

#include "ganglion/neurons/builder/neuron_builder.hpp"
#include "ganglion/neurons/receptors/gaba_a_receptor.hpp"
#include "cell/structure/attachements/synaptic_gap/synaptic_gap.hpp"

void printHeader(const std::string& title) {
    std::cout << "\n" << std::string(92, '=') << "\n";
    std::cout << "  " << title << "\n";
    std::cout << std::string(92, '=') << "\n";
}

int main() {
    printHeader("DEMONSTRATION: MULTIPOLAR SPINAL ALPHA MOTOR NEURON");

    std::cout << "Description:\n";
    std::cout << "  Demonstrates an alpha motor neuron built via NeuronBuilder in the ventral spinal horn\n";
    std::cout << "  integrating excitatory (AMPA) and inhibitory (GABA_A) inputs across multiple dendritic branches,\n";
    std::cout << "  firing down an A-alpha axon, and transmitting Acetylcholine (ACh) to muscle motor endplates.\n\n";

    // Assemble Alpha Motor Neuron with 4 multipolar dendritic branches and A-alpha axon
    NeuronBuilder builder;
    builder.named("Spinal Alpha Motor Neuron")
           .withType("MotorNeuron")
           .withRole("motor_efferent")
           .withPosition(0.50f, 0.20f)
           .withMyelinatedAxon(65.0f, 800.0f, 15.0f);

    for (int i = 0; i < 4; ++i) {
        builder.withDendriticBranch("Multipolar Branch " + std::to_string(i + 1), 250.0f, 4.0f, "AMPA");
    }

    std::shared_ptr<NeuronBase> motor_neuron = builder.buildShared();

    // Add GABA inhibitory receptor to Branch 3 (Renshaw recurrent loop)
    motor_neuron->getPeripherals()[2]->addReceptor(std::make_shared<GABAAReceptor>(5.0f));

    SynapticGap nmj_cleft;

    std::cout << "1. Structural Architecture:\n";
    std::cout << "  - Neuron Name: " << motor_neuron->getName() << "\n";
    std::cout << "  - Neuron Type: " << motor_neuron->getNeuronType() << " | Role: " << motor_neuron->getNeuronRole() << "\n";
    std::cout << "  - Dendritic Arbor: " << motor_neuron->getPeripheralCount() << " multipolar branches\n";
    std::cout << "  - Axon: " << motor_neuron->getAxon()->getName() << " (Conduction Velocity = "
              << motor_neuron->getAxon()->getConductionVelocity() << " m/s, Length = "
              << motor_neuron->getAxon()->getLength() << " mm)\n";

    std::cout << "\n2. Test A: Integrated Excitatory Drive (Descending Corticospinal Volley):\n";
    motor_neuron->receiveSynapticInput(0, 600.0f);
    motor_neuron->receiveSynapticInput(1, 700.0f);

    bool fired_a = motor_neuron->stepNeuron();
    motor_neuron->communicate(nmj_cleft, 1200.0f);

    std::cout << "  - Axon Hillock Integrated Potential: " << motor_neuron->getAxonHillockPotential() << " mV\n";
    std::cout << "  - Motor Axon Spike: " << (fired_a ? ">> ACTION POTENTIAL FIRED!" : "Subthreshold") << "\n";
    std::cout << "  - Neuromuscular Junction ACh Released: " << nmj_cleft.getGlutamateConcentration_uM() << " uM (ACh)\n";

    std::cout << "\n3. Test B: Renshaw Cell Recurrent Inhibition (GABA Input on Branch 3):\n";
    motor_neuron->reset();
    nmj_cleft.reset();

    motor_neuron->receiveSynapticInput(0, 300.0f);
    motor_neuron->receiveSynapticInput(2, 800.0f);

    bool fired_b = motor_neuron->stepNeuron();

    std::cout << "  - Axon Hillock Hyperpolarized Potential: " << motor_neuron->getAxonHillockPotential() << " mV\n";
    std::cout << "  - Motor Output: " << (fired_b ? ">> FIRED" : "INHIBITED / SUBTHRESHOLD (Muscle relaxes)") << "\n";

    printHeader("MOTOR NEURON DEMONSTRATION COMPLETE");
    return 0;
}
