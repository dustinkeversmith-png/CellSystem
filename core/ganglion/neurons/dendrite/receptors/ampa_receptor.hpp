#pragma once
#include <cmath>
#include <algorithm>

/**
 * @brief Postsynaptic AMPA-type glutamate receptor on the spiral ganglion dendrite.
 * Rapidly binds glutamate from the synaptic cleft, admitting Na+ to depolarize the dendrite terminal.
 */
class AMPAReceptor {
private:
    float ec50_uM_{80.0f};           // Half-maximal effective concentration of glutamate (~80 uM)
    float hill_coefficient_{2.0f};   // Cooperativity
    float max_conductance_nS_{4.0f}; // Cluster of postsynaptic AMPA channels (~4.0 nS max)
    float bound_fraction_{0.0f};

public:
    AMPAReceptor() = default;

    /**
     * @brief Bind glutamate and compute open channel fraction via Hill equation
     */
    void updateGlutamate(float glutamate_uM) {
        if (glutamate_uM <= 0.001f) {
            bound_fraction_ = 0.0f;
            return;
        }
        float num = std::pow(glutamate_uM, hill_coefficient_);
        float denom = num + std::pow(ec50_uM_, hill_coefficient_);
        bound_fraction_ = std::clamp(num / denom, 0.0f, 1.0f);
    }

    void reset() {
        bound_fraction_ = 0.0f;
    }

    float getConductance_nS() const {
        return max_conductance_nS_ * bound_fraction_;
    }

    float getBoundFraction() const { return bound_fraction_; }
};
