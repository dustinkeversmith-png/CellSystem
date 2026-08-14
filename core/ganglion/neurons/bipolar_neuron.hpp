#pragma once
#include "ganglion/neurons/neuron_base.hpp"
#include "ganglion/neurons/dendrite/dendrite.hpp"
#include "ganglion/neurons/axon/myelinated_axon.hpp"
#include "ganglion/neurons/axon/unmyelinated_axon.hpp"
#include "geometry/uv_coords.hpp"
#include <string>
#include <memory>

/**
 * @brief Bipolar sensory neuron residing in the Spiral and Vestibular Ganglions.
 * Inherits directly from NeuronBase.
 * Possesses a peripheral dendritic process contacting the hair cell and a central axonal process.
 */
class BipolarNeuron : public NeuronBase {
private:
    std::shared_ptr<Dendrite> dendrite_process_{std::make_shared<Dendrite>("Bipolar Dendritic Process", 80.0f, 1.5f)};

public:
    BipolarNeuron() : NeuronBase("Bipolar Sensory Neuron", UVPoint(0.0f, 0.0f)) {
        neuron_type_ = "BipolarNeuron";
        neuron_role_ = "sensory_afferent";
        addPeripheral(dendrite_process_);
        setAxon(std::make_shared<MyelinatedAxon>(25.0f, 15.0f, 4.0f));
    }

    explicit BipolarNeuron(const UVPoint& pos, bool myelinated = true)
        : NeuronBase(myelinated ? "Type-I Myelinated Bipolar Neuron" : "Type-II Unmyelinated Bipolar Neuron", pos) {
        neuron_type_ = "BipolarNeuron";
        neuron_role_ = "sensory_afferent";
        addPeripheral(dendrite_process_);
        if (myelinated) {
            setAxon(std::make_shared<MyelinatedAxon>(25.0f, 15.0f, 4.0f));
        } else {
            setAxon(std::make_shared<UnmyelinatedAxon>(1.5f, 10.0f, 1.0f));
        }
    }

    /**
     * @brief Process neural communication step from hair cell synaptic gap to axonal spike
     */
    bool step(SynapticGap& presynaptic_gap) {
        // 1. Dendrite samples neurotransmitter from synaptic gap
        dendrite_process_->sampleSynapse(presynaptic_gap);

        // 2. Evaluate somatic integration and action potential firing
        return stepNeuron();
    }

    Dendrite& getDendrite() { return *dendrite_process_; }
    const Dendrite& getDendrite() const { return *dendrite_process_; }
    std::shared_ptr<Dendrite> getDendritePtr() const { return dendrite_process_; }
    float getSomaPotential() const { return axon_hillock_potential_mV_; }
};
