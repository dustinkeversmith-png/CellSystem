#pragma once
#include "cell/structure/cell_structural_component.hpp"
#include <cmath>
#include <algorithm>

/**
 * @brief Synaptic ribbon active zone specialized for high-rate neurotransmitter release.
 * Can be attached to any cell surface.
 */
class CellRibbonSynapse : public CellStructuralComponent {
private:
    int readily_releasable_pool_{120};   // Docked vesicles at the base of the ribbon
    int recycling_pool_{400};             // Tethered vesicles on the ribbon body
    float ca_threshold_pA_{10.0f};       // Threshold Ca2+ current to trigger exocytosis
    float ca_sensitivity_exponent_{2.5f}; // Otoferlin cooperative Ca2+ sensor
    float last_released_glutamate_uM_{0.0f};

public:
    CellRibbonSynapse() : CellStructuralComponent("Synaptic Ribbon Active Zone", UVBounds(0.0f, 0.0f, 1.0f, 1.0f), "attachment") {
        attributes_.setCategory("ribbon_synapse");
    }

    explicit CellRibbonSynapse(const std::string& name)
        : CellStructuralComponent(name, UVBounds(0.0f, 0.0f, 1.0f, 1.0f), "attachment") {
        attributes_.setCategory("ribbon_synapse");
    }

    float triggerExocytosis(float calcium_current_pA) override {
        if (calcium_current_pA <= ca_threshold_pA_) {
            last_released_glutamate_uM_ = 0.0f;
            return 0.0f;
        }

        float norm_ca = std::clamp((calcium_current_pA - ca_threshold_pA_) / (120.0f - ca_threshold_pA_), 0.0f, 1.0f);
        float release_rate = std::pow(norm_ca, ca_sensitivity_exponent_);
        
        int vesicles_to_release = static_cast<int>(std::round(release_rate * 25.0f));
        vesicles_to_release = std::min(vesicles_to_release, readily_releasable_pool_);

        last_released_glutamate_uM_ = static_cast<float>(vesicles_to_release) * 40.0f;
        
        readily_releasable_pool_ -= vesicles_to_release;
        int replenish = std::min(vesicles_to_release, recycling_pool_);
        readily_releasable_pool_ += replenish;

        return last_released_glutamate_uM_;
    }

    void reset() override {
        last_released_glutamate_uM_ = 0.0f;
        readily_releasable_pool_ = 120;
    }

    float getLastReleasedGlutamate_uM() const { return last_released_glutamate_uM_; }
    int getReadilyReleasablePool() const { return readily_releasable_pool_; }
};