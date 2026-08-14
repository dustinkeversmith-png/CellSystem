#pragma once
#include <string>
#include <vector>
#include <memory>
#include <iostream>
#include <algorithm>
#include "ganglion/neurons/receptors/receptor_base.hpp"
#include "cell/structure/basolateral_base/synaptic_gap/synaptic_gap.hpp"

/**
 * @brief Abstract base class for all neuronal and glial peripheral processes:
 * dendritic shafts, dendritic arbor branches, glial end-feet, and microglial surveillance tentacles.
 */
class PeripheralProcessBase {
protected:
    std::string name_{"Peripheral Process"};
    float length_um_{100.0f};           // Length of the branch in micrometers
    float diameter_um_{2.0f};           // Branch diameter
    float internal_potential_mV_{-65.0f};
    float resting_potential_mV_{-65.0f};
    float length_constant_lambda_um_{300.0f}; // Space constant lambda for electrotonic attenuation
    std::vector<std::shared_ptr<ReceptorBase>> receptors_{};

public:
    PeripheralProcessBase() = default;
    explicit PeripheralProcessBase(const std::string& name, float length = 100.0f, float diameter = 2.0f)
        : name_(name), length_um_(length), diameter_um_(diameter) {}
    virtual ~PeripheralProcessBase() = default;

    virtual void addReceptor(std::shared_ptr<ReceptorBase> receptor) {
        if (receptor) receptors_.push_back(receptor);
    }

    /**
     * @brief Sample neurotransmitter from an input synaptic cleft
     */
    virtual void receiveSynapse(float agonist_concentration_uM) {
        for (auto& r : receptors_) {
            r->updateAgonist(agonist_concentration_uM, internal_potential_mV_);
        }
        integrateSynapticPotential();
    }

    /**
     * @brief Sum all ionotropic currents across receptors to calculate local branch potential
     */
    virtual void integrateSynapticPotential() {
        float g_total = 0.5f; // Leak conductance (nS)
        float current_num = 0.5f * resting_potential_mV_;

        for (const auto& r : receptors_) {
            float g = r->getConductance_nS();
            g_total += g;
            current_num += g * r->getReversalPotential();
        }

        internal_potential_mV_ = current_num / std::max(0.01f, g_total);
    }

    /**
     * @brief Propagate electrotonic potential to the cell soma with distance attenuation:
     * Delta_V_soma = Delta_V_branch * exp(-x / lambda)
     */
    virtual float computePotentialAtSoma() const {
        float delta_v = internal_potential_mV_ - resting_potential_mV_;
        float attenuation = std::exp(-length_um_ / std::max(1.0f, length_constant_lambda_um_));
        return resting_potential_mV_ + (delta_v * attenuation);
    }

    virtual void reset() {
        internal_potential_mV_ = resting_potential_mV_;
        for (auto& r : receptors_) {
            r->reset();
        }
    }

    const std::string& getName() const { return name_; }
    float getLength() const { return length_um_; }
    float getDiameter() const { return diameter_um_; }
    float getLocalPotential() const { return internal_potential_mV_; }
    const std::vector<std::shared_ptr<ReceptorBase>>& getReceptors() const { return receptors_; }
};
