#pragma once
#include "ganglion/neurons/neuron_base.hpp"
#include "ganglion/neurons/peripherals/dendrite_branch.hpp"
#include "ganglion/neurons/peripherals/dendritic_spine.hpp"
#include "ganglion/neurons/receptors/ampa_receptor.hpp"
#include "ganglion/neurons/receptors/nmda_receptor.hpp"
#include "ganglion/neurons/receptors/gaba_a_receptor.hpp"
#include "ganglion/neurons/axon/myelinated_axon.hpp"

/**
 * @brief Betz Cell: Giant Pyramidal Motor Neuron of Layer Vb in the Primary Motor Cortex (Brodmann Area 4).
 * Largest cell bodies in the human CNS (~100 um), projecting giant heavily myelinated axons through the
 * corticospinal (pyramidal) tract directly to spinal motor neurons for voluntary movement.
 */
class BetzCell : public NeuronBase {
public:
    BetzCell(const std::string& name = "Giant Layer Vb Betz Cell", const UVPoint& pos = UVPoint(0.0f, 0.0f))
        : NeuronBase(name, pos) {
        // Massive apical dendritic trunk extending through Layer I with hundreds of spines
        auto giant_apical = std::make_shared<DendriteBranch>("Giant Layer I Apical Trunk", 800.0f, 8.0f);
        for (int i = 0; i < 10; ++i) {
            auto spine = std::make_shared<DendriticSpine>(DendriticSpine::SpineType::Mushroom, "Betz Apical Spine " + std::to_string(i + 1));
            spine->addReceptor(std::make_shared<AMPAReceptor>(8.0f));
            spine->addReceptor(std::make_shared<NMDAReceptor>(8.0f));
            giant_apical->addSpine(spine);
        }
        addPeripheral(giant_apical);

        // 5 Basal dendritic trees
        for (int b = 0; b < 5; ++b) {
            auto basal = std::make_shared<DendriteBranch>("Giant Basal Branch " + std::to_string(b + 1), 300.0f, 4.5f);
            basal->addReceptor(std::make_shared<AMPAReceptor>(6.0f));
            basal->addReceptor(std::make_shared<GABAAReceptor>(8.0f));
            addPeripheral(basal);
        }

        // Giant Corticospinal Myelinated Axon (conduction velocity > 75 m/s)
        setAxon(std::make_shared<MyelinatedAxon>(75.0f, 900.0f, 20.0f));
    }
};
