#pragma once
#include "receptor_base.hpp"

/**
 * @brief GABA_A ionotropic receptor mediating fast inhibitory postsynaptic potentials (IPSPs) via Cl- influx.
 */
class GABAAReceptor : public ReceptorBase {
private:
    float ec50_uM_{15.0f};

public:
    GABAAReceptor(float max_g = 6.0f)
        : ReceptorBase("GABA-A Inhibitory Receptor", max_g, -70.0f) {} // E_rev = -70 mV for Chloride

    void updateAgonist(float gaba_uM, float membrane_potential_mV = -65.0f) override {
        if (gaba_uM <= 0.001f) {
            bound_fraction_ = 0.0f;
            return;
        }
        bound_fraction_ = std::clamp(gaba_uM / (ec50_uM_ + gaba_uM), 0.0f, 1.0f);
    }
};

using GABA_A_Receptor = GABAAReceptor;
