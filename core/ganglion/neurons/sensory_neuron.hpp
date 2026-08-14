#pragma once
#include "ganglion/neurons/neuron_base.hpp"
#include "ganglion/neurons/peripherals/dendrite_branch.hpp"
#include "ganglion/neurons/receptors/ampa_receptor.hpp"
#include "ganglion/neurons/axon/myelinated_axon.hpp"

/**
 * @brief Sensory Neuron (Bipolar / Pseudounipolar):
 * Converts peripheral sensory signals (acoustic, vestibular, cutaneous) into action potential spike trains
 * conveyed along myelinated axons to the central nervous system.
 */
class SensoryNeuron : public NeuronBase {
public:
    SensoryNeuron(const std::string& name = "Bipolar Sensory Neuron", const UVPoint& pos = UVPoint(0.0f, 0.0f))
        : NeuronBase(name, pos) {
        // Peripheral dendritic process contacting sensory receptor
        auto peripheral_dendrite = std::make_shared<DendriteBranch>("Peripheral Dendritic Terminal", 80.0f, 1.5f);
        peripheral_dendrite->addReceptor(std::make_shared<AMPAReceptor>(5.0f));
        addPeripheral(peripheral_dendrite);

        // Central myelinated axon
        setAxon(std::make_shared<MyelinatedAxon>(25.0f, 30.0f, 3.0f));
    }
};
