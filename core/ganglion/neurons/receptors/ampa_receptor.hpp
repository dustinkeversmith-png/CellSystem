#pragma once
#include "receptor_base.hpp"

/**
 * @brief AMPA-type ionotropic glutamate receptor mediating fast excitatory postsynaptic potentials (EPSPs).
 */
class AMPAReceptor : public ReceptorBase {
private:
    float ec50_uM_{80.0f};
    float hill_coefficient_{2.0f};

public:
    AMPAReceptor(float max_g = 5.0f)
        : ReceptorBase("AMPA Glutamate Receptor", max_g, 0.0f) {}

    void updateAgonist(float glutamate_uM, float membrane_potential_mV = -65.0f) override {
        if (glutamate_uM <= 0.001f) {
            bound_fraction_ = 0.0f;
            return;
        }
        float num = std::pow(glutamate_uM, hill_coefficient_);
        float denom = num + std::pow(ec50_uM_, hill_coefficient_);
        bound_fraction_ = std::clamp(num / denom, 0.0f, 1.0f);
    }
};
