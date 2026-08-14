#pragma once
#include "axon_base.hpp"
#include <vector>
#include <memory>
#include <string>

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
    AxonChain(float velocity = 25.0f) : AxonBase("Branching Axon Chain", true, velocity, 20.0f, 3.0f) {
        collaterals_.emplace_back(CollateralBranch{"Primary Target Nucleus", 5.0f});
        collaterals_.emplace_back(CollateralBranch{"Recurrent Inhibitory Interneuron", 1.5f});
    }

    AxonChain(const std::string& name, size_t collateral_count = 2, float velocity = 25.0f, float length_mm = 20.0f)
        : AxonBase(name, true, velocity, length_mm, 3.0f) {
        for (size_t i = 0; i < collateral_count; ++i) {
            collaterals_.emplace_back(CollateralBranch{"Collateral Target " + std::to_string(i + 1), 3.0f});
        }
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
