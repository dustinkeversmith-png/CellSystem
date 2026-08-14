#pragma once
#include "ganglion/neurons/dendrite/dendrite.hpp"
#include "nerve/axon/axon.hpp"
#include "geometry/uv_coords.hpp"
#include <string>

/**
 * @brief Bipolar sensory neuron residing in the Spiral Ganglion.
 * Possesses a peripheral dendritic process contacting the hair cell and a central axonal process forming the auditory nerve.
 */
class BipolarNeuron {
public:
    enum class NeuronType {
        TypeI_Myelinated,   // 90-95% of auditory neurons; each contacts 1 IHC; heavy myelination
        TypeII_Unmyelinated // 5-10% of neurons; contacts multiple OHCs; thin, unmyelinated
    };

private:
    UVPoint position_{0.0f, 0.0f}; // UV coordinate in the ganglion tonotopic map
    NeuronType type_{NeuronType::TypeI_Myelinated};
    Dendrite dendrite_{};
    Axon axon_{};
    float soma_potential_mV_{-65.0f};

public:
    BipolarNeuron() : axon_(true, 25.0f) {}
    explicit BipolarNeuron(const UVPoint& pos, NeuronType type = NeuronType::TypeI_Myelinated)
        : position_(pos), type_(type), axon_(type == NeuronType::TypeI_Myelinated, type == NeuronType::TypeI_Myelinated ? 25.0f : 1.5f) {}

    void setPosition(float u, float v) {
        position_ = UVPoint(u, v);
    }

    /**
     * @brief Process neural communication step from hair cell synaptic gap to axonal spike
     */
    bool step(SynapticGap& presynaptic_gap) {
        // 1. Dendrite samples neurotransmitter and generates EPSP
        dendrite_.sampleSynapse(presynaptic_gap);
        soma_potential_mV_ = dendrite_.getPotential();

        // 2. Axon evaluates spike threshold and fires action potential if suprathreshold
        return axon_.evaluateActionPotential(soma_potential_mV_);
    }

    void reset() {
        dendrite_.reset();
        axon_.reset();
        soma_potential_mV_ = -65.0f;
    }

    const UVPoint& getPosition() const { return position_; }
    NeuronType getType() const { return type_; }
    Dendrite& getDendrite() { return dendrite_; }
    const Dendrite& getDendrite() const { return dendrite_; }
    Axon& getAxon() { return axon_; }
    const Axon& getAxon() const { return axon_; }
    float getSomaPotential() const { return soma_potential_mV_; }
};
