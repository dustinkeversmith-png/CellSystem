#pragma once
#include <cmath>
#include <algorithm>

/**
 * @brief Giant calyx synapse characteristic of vestibular Type-I hair cells.
 * Envelops the entire basolateral pole of the hair cell, facilitating non-quantal resistive coupling and rapid exocytosis.
 */
class CellCalyxSynapse {
private:
    float envelope_coverage_{0.85f}; // 85% of hair cell body covered by the calyx
    float cleft_resistance_MOhm_{50.0f}; // High extracellular cleft resistance for non-quantal transmission
    float released_glutamate_uM_{0.0f};

public:
    CellCalyxSynapse() = default;

    float triggerExocytosis(float calcium_current_pA) {
        if (calcium_current_pA < 15.0f) {
            released_glutamate_uM_ = 0.0f;
            return 0.0f;
        }
        float norm_ca = std::clamp((calcium_current_pA - 15.0f) / 100.0f, 0.0f, 1.0f);
        released_glutamate_uM_ = std::pow(norm_ca, 2.0f) * 1200.0f;
        return released_glutamate_uM_;
    }

    void reset() {
        released_glutamate_uM_ = 0.0f;
    }

    float getEnvelopeCoverage() const { return envelope_coverage_; }
    float getCleftResistance() const { return cleft_resistance_MOhm_; }
    float getLastReleasedGlutamate_uM() const { return released_glutamate_uM_; }
};
