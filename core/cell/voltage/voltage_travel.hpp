#pragma once
#include <cmath>
#include <algorithm>

/**
 * @brief Electrotonic voltage propagation and membrane potential integration
 * based on the hair cell parallel-conductance equivalent circuit.
 */
class VoltageTravel {
private:
    float space_constant_um_{800.0f};    // Space constant lambda (~800 um)
    float cell_length_um_{30.0f};        // Length of hair cell body (~30 um)
    float basal_k_conductance_nS_{7.0f}; // Basolateral K+ outward conductance (K_V, BK, KCNQ4)
    float basal_k_reversal_mV_{-75.0f};  // Reversal potential for basolateral K+ exit to perilymph
    float leak_conductance_nS_{0.5f};    // Leak conductance
    float leak_reversal_mV_{-60.0f};

public:
    VoltageTravel() = default;
    VoltageTravel(float cell_length, float space_const)
        : space_constant_um_(space_const), cell_length_um_(cell_length) {}

    /**
     * @brief Computes steady-state apical membrane potential from parallel conductances
     */
    float computeApicalPotential_mV(float met_conductance_nS, float endolymph_potential_mV) const {
        float num = (met_conductance_nS * endolymph_potential_mV) +
                    (basal_k_conductance_nS_ * basal_k_reversal_mV_) +
                    (leak_conductance_nS_ * leak_reversal_mV_);
        float denom = met_conductance_nS + basal_k_conductance_nS_ + leak_conductance_nS_;
        return num / std::max(0.01f, denom);
    }

    /**
     * @brief Propagates apical depolarization to basolateral synaptic base
     */
    float propagateToBasolateral(float apical_potential_mV, float resting_potential_mV) const {
        float delta = apical_potential_mV - resting_potential_mV;
        float attenuation = std::exp(-cell_length_um_ / space_constant_um_);
        return resting_potential_mV + delta * attenuation;
    }
};