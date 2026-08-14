#pragma once
#include "cell/structure/cell_structural_component.hpp"
#include "cell/structure/apical_surface/steriocilia/steriocilia.hpp"

/**
 * @brief Ciliated Apical Surface bearing stereocilia bundles with MET mechanotransduction channels.
 */
class CellApicalSurface : public CellStructuralComponent {
private:
    SteriociliaPatch steriocilia_patch_{};
    bool has_patch_{false};

public:
    CellApicalSurface() : CellStructuralComponent("Ciliated Apical Surface") {}
    explicit CellApicalSurface(const std::string& name, const UVBounds& bounds = UVBounds(0.0f, 0.8f, 1.0f, 1.0f))
        : CellStructuralComponent(name, bounds) {}

    void attach(const SteriociliaPatch& steriocilia_patch) override {
        steriocilia_patch_ = steriocilia_patch;
        has_patch_ = true;
    }

    bool hasHairs() const override { return has_patch_ && steriocilia_patch_.getCiliaCount() > 0; }
    size_t getHairCount() const override { return has_patch_ ? steriocilia_patch_.getCiliaCount() : 0; }

    void deflect(float displacement) override {
        if (has_patch_) {
            steriocilia_patch_.deflectBundle(displacement);
        }
    }

    void reset() override {
        if (has_patch_) {
            steriocilia_patch_.reset();
        }
    }

    float computeConductance_nS() const override {
        if (!has_patch_) return 0.0f;
        return steriocilia_patch_.computeTotalConductance_nS();
    }

    float computeTransductionCurrent_pA(float driving_force_mV) const override {
        if (!has_patch_) return 0.0f;
        return steriocilia_patch_.computeTotalInwardCurrent_pA(driving_force_mV);
    }

    const SteriociliaPatch& getPatch() const { return steriocilia_patch_; }
    SteriociliaPatch& getPatch() { return steriocilia_patch_; }
};