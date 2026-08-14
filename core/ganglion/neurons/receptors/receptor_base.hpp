#pragma once
#include <string>
#include <algorithm>
#include <cmath>
#include <iostream>

/**
 * @brief Abstract base class for modular postsynaptic neurotransmitter and neuromodulator receptors.
 */
class ReceptorBase {
protected:
    std::string name_{"Generic Receptor"};
    float max_conductance_nS_{4.0f};
    float reversal_potential_mV_{0.0f}; // 0 mV for non-selective cation (AMPA/NMDA/ACh), -70 mV for Cl- (GABA_A)
    float bound_fraction_{0.0f};        // Open probability / agonist binding fraction [0.0, 1.0]

public:
    ReceptorBase() = default;
    ReceptorBase(const std::string& name, float max_g, float e_rev)
        : name_(name), max_conductance_nS_(max_g), reversal_potential_mV_(e_rev) {}
    virtual ~ReceptorBase() = default;

    virtual void updateAgonist(float agonist_concentration_uM, float membrane_potential_mV = -65.0f) = 0;
    virtual void reset() { bound_fraction_ = 0.0f; }

    virtual float getConductance_nS() const {
        return max_conductance_nS_ * bound_fraction_;
    }

    virtual float computeCurrent_pA(float membrane_potential_mV) const {
        float g = getConductance_nS();
        float driving_force = membrane_potential_mV - reversal_potential_mV_;
        return g * driving_force; // Outward current positive, inward current negative
    }

    const std::string& getName() const { return name_; }
    float getReversalPotential() const { return reversal_potential_mV_; }
    float getBoundFraction() const { return bound_fraction_; }
    float getMaxConductance() const { return max_conductance_nS_; }
};
