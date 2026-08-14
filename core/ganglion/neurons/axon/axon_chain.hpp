#pragma once
#include "axon_base.hpp"
#include <vector>
#include <memory>

/**
 * @brief Branching Axon Chain with recurrent collaterals and terminal boutons.
 */
class AxonChain : public AxonBase {
public:
    struct CollateralBranch {
        std::string target_name{"Postsynaptic Target"};
        float branch_length_mm{2.0f};
        float synaptic_vesicle_pool{1000.0f}; // Neurotransmitter vesicles available
        bool released_this_step{false};
    };

private:
    std::vector<CollateralBranch> collaterals_{};

public:
    AxonChain(float velocity = 25.0f) : AxonBase("Branching Axon Chain", velocity, 20.0f, 3.0f) {
        collaterals_.emplace_back(CollateralBranch{"Primary Target Nucleus", 5.0f});
        collaterals_.emplace_back(CollateralBranch{"Recurrent Inhibitory Interneuron", 1.5f});
    }

    void addCollateral(const std::string& target, float length_mm = 2.0f) {
        collaterals_.emplace_back(CollateralBranch{target, length_mm});
    }

    bool evaluateActionPotential(float soma_potential_mV) override {
        bool fired = AxonBase::evaluateActionPotential(soma_potential_mV);
        for (auto& col : collaterals_) {
            col.released_this_step = fired;
        }
        return fired;
    }

    void reset() override {
        AxonBase::reset();
        for (auto& col : collaterals_) {
            col.released_this_step = false;
        }
    }

    const std::vector<CollateralBranch>& getCollaterals() const { return collaterals_; }
    size_t getCollateralCount() const { return collaterals_.size(); }
};
