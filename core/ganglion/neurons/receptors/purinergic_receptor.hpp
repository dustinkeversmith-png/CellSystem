#pragma once
#include "receptor_base.hpp"

/**
 * @brief Purinergic P2Y / P2X Receptor sensing extracellular ATP and ADP danger signals.
 * Expressed on microglia and astrocytes to trigger chemotaxis, activation, and gliotransmission.
 */
class PurinergicReceptor : public ReceptorBase {
private:
    float ec50_uM_{5.0f}; // High sensitivity to micromolar ATP leaks from injured tissue

public:
    PurinergicReceptor(float max_g = 5.0f)
        : ReceptorBase("Purinergic P2Y/P2X ATP Receptor", max_g, 0.0f) {}

    void updateAgonist(float atp_uM, float membrane_potential_mV = -65.0f) override {
        if (atp_uM <= 0.001f) {
            bound_fraction_ = 0.0f;
            return;
        }
        bound_fraction_ = std::clamp(atp_uM / (ec50_uM_ + atp_uM), 0.0f, 1.0f);
    }
};
