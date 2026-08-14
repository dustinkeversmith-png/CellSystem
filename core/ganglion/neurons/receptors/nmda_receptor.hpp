#pragma once
#include "receptor_base.hpp"

/**
 * @brief NMDA-type ionotropic glutamate receptor acting as a synaptic coincidence detector.
 * Blocked by extracellular Mg2+ at resting potentials; unblocks upon depolarization and admits Ca2+.
 */
class NMDAReceptor : public ReceptorBase {
private:
    float ec50_uM_{20.0f};
    float mg_concentration_mM_{1.2f}; // Physiological extracellular Mg2+
    float mg_unblock_fraction_{0.0f};

public:
    NMDAReceptor(float max_g = 6.0f)
        : ReceptorBase("NMDA Glutamate Coincidence Receptor", max_g, 0.0f) {}

    void updateAgonist(float glutamate_uM, float membrane_potential_mV = -65.0f) override {
        if (glutamate_uM <= 0.001f) {
            bound_fraction_ = 0.0f;
            mg_unblock_fraction_ = 0.0f;
            return;
        }

        // 1. Glutamate binding
        float ligand_binding = glutamate_uM / (ec50_uM_ + glutamate_uM);

        // 2. Voltage-dependent Mg2+ block: B(V) = 1 / (1 + ([Mg2+] / 3.57) * exp(-0.062 * V))
        float exponent = std::exp(-0.062f * membrane_potential_mV);
        float mg_block = 1.0f / (1.0f + (mg_concentration_mM_ / 3.57f) * exponent);
        mg_unblock_fraction_ = mg_block;

        bound_fraction_ = std::clamp(ligand_binding * mg_block, 0.0f, 1.0f);
    }

    float getMgUnblockFraction() const { return mg_unblock_fraction_; }
};
