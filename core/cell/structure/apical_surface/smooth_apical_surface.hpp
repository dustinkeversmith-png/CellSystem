#pragma once
#include "cell/structure/cell_structural_component.hpp"

/**
 * @brief Non-ciliated smooth apical surface (e.g. cuticular plate of supporting pillar/Deiters cells or nonsensory epithelium).
 */
class SmoothApicalSurface : public CellStructuralComponent {
private:
    float actin_plate_density_{1.5f}; // Dense rigid cytoskeletal actin plate
    bool has_tight_junctions_{true};

public:
    SmoothApicalSurface() : CellStructuralComponent("Smooth Cuticular Apical Surface (No Hairs)") {}
    explicit SmoothApicalSurface(const std::string& name, const UVBounds& bounds = UVBounds(0.0f, 0.8f, 1.0f, 1.0f))
        : CellStructuralComponent(name, bounds) {}

    bool hasHairs() const override { return false; }
    size_t getHairCount() const override { return 0; }
    void deflect(float displacement) override {
        // Smooth surfaces have no hairs to deflect
    }
    float computeConductance_nS() const override { return 0.0f; }
    float computeTransductionCurrent_pA(float driving_force_mV) const override { return 0.0f; }
    void reset() override {}

    float getActinDensity() const { return actin_plate_density_; }
};
