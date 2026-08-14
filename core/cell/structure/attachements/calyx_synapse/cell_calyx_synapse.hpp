#pragma once
#include "cell/structure/cell_structural_component.hpp"
#include <cmath>
#include <algorithm>

/**
 * @brief Giant Calyx Synapse enveloping Type-I vestibular hair cells.
 * Attachable to any cell surface.
 */
class CellCalyxSynapse : public CellStructuralComponent {
private:
    float envelope_coverage_fraction_{0.85f};
    int calyx_vesicle_pool_{300};
    float last_released_glutamate_uM_{0.0f};

public:
    CellCalyxSynapse() : CellStructuralComponent("Giant Calyx Synapse", UVBounds(0.0f, 0.0f, 1.0f, 1.0f), "attachment") {
        attributes_.setCategory("calyx_synapse");
    }

    explicit CellCalyxSynapse(const std::string& name)
        : CellStructuralComponent(name, UVBounds(0.0f, 0.0f, 1.0f, 1.0f), "attachment") {
        attributes_.setCategory("calyx_synapse");
    }

    float triggerExocytosis(float calcium_current_pA) override {
        if (calcium_current_pA <= 12.0f) {
            last_released_glutamate_uM_ = 0.0f;
            return 0.0f;
        }

        float norm_ca = std::clamp((calcium_current_pA - 12.0f) / 108.0f, 0.0f, 1.0f);
        float release_rate = std::pow(norm_ca, 2.2f);
        
        int vesicles_to_release = static_cast<int>(std::round(release_rate * 35.0f));
        vesicles_to_release = std::min(vesicles_to_release, calyx_vesicle_pool_);

        last_released_glutamate_uM_ = static_cast<float>(vesicles_to_release) * 45.0f;
        return last_released_glutamate_uM_;
    }

    void reset() override {
        last_released_glutamate_uM_ = 0.0f;
    }

    float getLastReleasedGlutamate_uM() const { return last_released_glutamate_uM_; }
    float getEnvelopeCoverage() const { return envelope_coverage_fraction_; }
};
