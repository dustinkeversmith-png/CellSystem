#pragma once
#include "receptor_base.hpp"

/**
 * @brief Nicotinic Acetylcholine Receptor (nAChR) mediating fast cholinergic excitation at the neuromuscular junction.
 */
class NicotinicAChReceptor : public ReceptorBase {
private:
    float ec50_uM_{25.0f};

public:
    NicotinicAChReceptor(float max_g = 8.0f)
        : ReceptorBase("Nicotinic Acetylcholine Receptor (nAChR)", max_g, 0.0f) {}

    void updateAgonist(float ach_uM, float membrane_potential_mV = -65.0f) override {
        if (ach_uM <= 0.001f) {
            bound_fraction_ = 0.0f;
            return;
        }
        bound_fraction_ = std::clamp(ach_uM / (ec50_uM_ + ach_uM), 0.0f, 1.0f);
    }
};
