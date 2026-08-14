#pragma once
#include "peripheral_base.hpp"
#include "dendritic_spine.hpp"
#include <vector>
#include <memory>

/**
 * @brief Dendrite Branch (Apical Trunk, Oblique, Basal Dendrite, or Sensory Terminal "Tentacle"):
 * Represents a primary or secondary dendritic arborization branch holding dendritic spines.
 */
class DendriteBranch : public PeripheralProcessBase {
private:
    std::vector<std::shared_ptr<DendriticSpine>> spines_{};

public:
    DendriteBranch() : PeripheralProcessBase("Dendritic Branch", 150.0f, 3.0f) {}
    explicit DendriteBranch(const std::string& name, float length = 150.0f, float diameter = 3.0f)
        : PeripheralProcessBase(name, length, diameter) {}

    void addSpine(std::shared_ptr<DendriticSpine> spine) {
        if (spine) spines_.push_back(spine);
    }

    void receiveSynapse(float agonist_concentration_uM) override {
        for (auto& r : receptors_) {
            r->updateAgonist(agonist_concentration_uM, internal_potential_mV_);
        }
        for (auto& s : spines_) {
            s->receiveSynapse(agonist_concentration_uM);
        }
        integrateSynapticPotential();
    }

    /**
     * @brief Integrates local receptors on the shaft plus all attached spines
     */
    void integrateSynapticPotential() override {
        float g_total = 0.5f; // Baseline leak
        float current_num = 0.5f * resting_potential_mV_;

        for (const auto& r : receptors_) {
            float g = r->getConductance_nS();
            g_total += g;
            current_num += g * r->getReversalPotential();
        }

        for (const auto& s : spines_) {
            for (const auto& r : s->getReceptors()) {
                float g = r->getConductance_nS();
                g_total += g;
                current_num += g * r->getReversalPotential();
            }
        }

        internal_potential_mV_ = current_num / std::max(0.01f, g_total);
    }

    void reset() override {
        PeripheralProcessBase::reset();
        for (auto& s : spines_) {
            s->reset();
        }
    }

    const std::vector<std::shared_ptr<DendriticSpine>>& getSpines() const { return spines_; }
    size_t getSpineCount() const { return spines_.size(); }
};
