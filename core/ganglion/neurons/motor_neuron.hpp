#pragma once
#include "ganglion/neurons/neuron_base.hpp"
#include "ganglion/neurons/peripherals/dendrite_branch.hpp"
#include "ganglion/neurons/receptors/ampa_receptor.hpp"
#include "ganglion/neurons/receptors/gaba_a_receptor.hpp"
#include "ganglion/neurons/axon/myelinated_axon.hpp"

/**
 * @brief Alpha Motor Neuron: Large multipolar motor neuron residing in the spinal cord anterior horn.
 * Integrates thousands of excitatory (AMPA) and inhibitory (GABA_A) synaptic inputs and projects
 * long, heavily myelinated A-alpha axons (conduction velocity ~60-100 m/s) releasing Acetylcholine (ACh)
 * at the Neuromuscular Junction (NMJ).
 */
class MotorNeuron : public NeuronBase {
public:
    MotorNeuron(const std::string& name = "Spinal Alpha Motor Neuron", const UVPoint& pos = UVPoint(0.0f, 0.0f))
        : NeuronBase(name, pos) {
        // 4 Extensive multipolar dendritic branches
        for (int i = 0; i < 4; ++i) {
            auto branch = std::make_shared<DendriteBranch>("Multipolar Dendrite " + std::to_string(i + 1), 250.0f, 4.0f);
            branch->addReceptor(std::make_shared<AMPAReceptor>(6.0f));
            branch->addReceptor(std::make_shared<GABAAReceptor>(5.0f));
            addPeripheral(branch);
        }

        // Long, fast A-alpha motor axon
        setAxon(std::make_shared<MyelinatedAxon>(65.0f, 800.0f, 15.0f)); // 65 m/s, long projection to skeletal muscle
    }
};
