#pragma once
#include "ganglion/neurons/neuron_base.hpp"
#include "ganglion/neurons/peripherals/dendrite_branch.hpp"
#include "ganglion/neurons/peripherals/dendritic_spine.hpp"
#include "ganglion/neurons/receptors/ampa_receptor.hpp"
#include "ganglion/neurons/receptors/nmda_receptor.hpp"
#include "ganglion/neurons/receptors/gaba_a_receptor.hpp"
#include "ganglion/neurons/axon/axon_chain.hpp"

/**
 * @brief Pyramidal Neuron: Primary excitatory neuron of the cerebral cortex and hippocampus.
 * Characterized by a triangular soma, a tall apical dendrite with multiple oblique branches and dense spines,
 * basal dendritic skirt, and a branching axon with recurrent collaterals.
 */
class PyramidalNeuron : public NeuronBase {
public:
    PyramidalNeuron(const std::string& name = "Cortical Pyramidal Neuron", const UVPoint& pos = UVPoint(0.0f, 0.0f))
        : NeuronBase(name, pos) {
        // 1. Prominent Apical Dendrite Trunk with mushroom spines
        auto apical_dendrite = std::make_shared<DendriteBranch>("Apical Dendritic Trunk", 400.0f, 5.0f);
        for (int s = 0; s < 6; ++s) {
            auto spine = std::make_shared<DendriticSpine>(DendriticSpine::SpineType::Mushroom, "Apical Spine " + std::to_string(s + 1));
            spine->addReceptor(std::make_shared<AMPAReceptor>(4.0f));
            spine->addReceptor(std::make_shared<NMDAReceptor>(5.0f));
            apical_dendrite->addSpine(spine);
        }
        addPeripheral(apical_dendrite);

        // 2. Basal Dendrites
        for (int b = 0; b < 3; ++b) {
            auto basal = std::make_shared<DendriteBranch>("Basal Dendrite " + std::to_string(b + 1), 180.0f, 2.5f);
            basal->addReceptor(std::make_shared<AMPAReceptor>(4.0f));
            basal->addReceptor(std::make_shared<GABAAReceptor>(4.0f));
            addPeripheral(basal);
        }

        // Branching Axon with recurrent collaterals
        setAxon(std::make_shared<AxonChain>(30.0f));
    }
};
