#pragma once
#include "ganglion/neurons/peripherals/peripheral_base.hpp"
#include "ganglion/neurons/receptors/ampa_receptor.hpp"
#include "cell/structure/attachements/synaptic_gap/synaptic_gap.hpp"
#include <algorithm>
#include <memory>

/**
 * @brief Peripheral Process (Dendrite) of neurons.
 * Inherits from PeripheralProcessBase and interfaces with presynaptic SynapticGap clefts.
 */
class Dendrite : public PeripheralProcessBase {
private:
    std::shared_ptr<AMPAReceptor> ampa_receptor_{std::make_shared<AMPAReceptor>(4.0f)};
    float leak_conductance_nS_{0.5f};    // Resting leak conductance
    float ampa_reversal_mV_{0.0f};       // AMPA channel reversal potential (~0 mV)

public:
    Dendrite(const std::string& name = "Primary Dendritic Process", float length = 100.0f, float diameter = 2.0f)
        : PeripheralProcessBase(name, length, diameter) {
        addReceptor(ampa_receptor_);
    }

    /**
     * @brief Sample neurotransmitter from connected presynaptic synaptic gap
     */
    void sampleSynapse(SynapticGap& gap) {
        float glutamate_uM = gap.getGlutamateConcentration_uM();
        receiveSynapse(glutamate_uM);
        gap.stepDecay();
    }

    void receiveSynapse(float agonist_concentration_uM) override {
        ampa_receptor_->updateAgonist(agonist_concentration_uM, internal_potential_mV_);
        integrateSynapticPotential();
    }

    void integrateSynapticPotential() override {
        float g_ampa = ampa_receptor_->getConductance_nS();
        float num = (g_ampa * ampa_reversal_mV_) + (leak_conductance_nS_ * resting_potential_mV_);
        float denom = g_ampa + leak_conductance_nS_;
        internal_potential_mV_ = num / std::max(0.01f, denom);
    }

    void reset() override {
        PeripheralProcessBase::reset();
        internal_potential_mV_ = resting_potential_mV_;
        if (ampa_receptor_) ampa_receptor_->reset();
    }

    float getPotential() const { return internal_potential_mV_; }
    float getRestingPotential() const { return resting_potential_mV_; }
    const AMPAReceptor& getAMPAReceptor() const { return *ampa_receptor_; }
    std::shared_ptr<AMPAReceptor> getAMPAReceptorPtr() const { return ampa_receptor_; }
};
