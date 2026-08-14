#pragma once
#include "ganglion/neurons/dendrite/receptors/ampa_receptor.hpp"
#include "cell/structure/basolateral_base/synaptic_gap/synaptic_gap.hpp"
#include <algorithm>

/**
 * @brief Peripheral process (Dendrite) of the bipolar spiral ganglion neuron.
 * Forms the unmyelinated dendritic terminal contacting the hair cell synaptic ribbon active zone.
 */
class Dendrite {
private:
    AMPAReceptor ampa_receptor_{};
    float resting_potential_mV_{-65.0f}; // Resting potential
    float membrane_potential_mV_{-65.0f};
    float leak_conductance_nS_{0.5f};    // Resting leak conductance
    float ampa_reversal_mV_{0.0f};       // AMPA channel reversal potential (~0 mV)

public:
    Dendrite() = default;

    /**
     * @brief Sample neurotransmitter from connected presynaptic synaptic gap
     */
    void sampleSynapse(SynapticGap& gap) {
        float glutamate_uM = gap.getGlutamateConcentration_uM();
        ampa_receptor_.updateGlutamate(glutamate_uM);

        float g_ampa = ampa_receptor_.getConductance_nS();
        
        // EPSP calculated via parallel conductances:
        // V = (g_ampa * E_ampa + g_leak * E_rest) / (g_ampa + g_leak)
        float num = (g_ampa * ampa_reversal_mV_) + (leak_conductance_nS_ * resting_potential_mV_);
        float denom = g_ampa + leak_conductance_nS_;
        membrane_potential_mV_ = num / std::max(0.01f, denom);

        // Step clearance in synaptic gap
        gap.stepDecay();
    }

    void reset() {
        membrane_potential_mV_ = resting_potential_mV_;
        ampa_receptor_.reset();
    }

    float getPotential() const { return membrane_potential_mV_; }
    float getRestingPotential() const { return resting_potential_mV_; }
    const AMPAReceptor& getAMPAReceptor() const { return ampa_receptor_; }
};
