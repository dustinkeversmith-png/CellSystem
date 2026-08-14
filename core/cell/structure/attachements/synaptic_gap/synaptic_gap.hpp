#pragma once
#include "cell/structure/cell_structural_component.hpp"
#include <algorithm>
#include <cmath>

/**
 * @brief Synaptic Gap / Cleft between a cell surface active zone and a postsynaptic neurite terminal.
 * Attachable to any cell surface.
 */
class SynapticGap : public CellStructuralComponent {
private:
    float cleft_width_nm_{20.0f};           // Synaptic cleft width (~20 nm)
    float glutamate_concentration_uM_{0.0f};// Instantaneous glutamate concentration (micromolar)
    float clearance_rate_{0.85f};           // Glial / neuronal transporter (EAAT) uptake rate per step
    float diffusion_loss_{0.10f};

public:
    SynapticGap() : CellStructuralComponent("Synaptic Cleft Gap", UVBounds(0.0f, 0.0f, 1.0f, 1.0f), "attachment") {
        attributes_.setCategory("synaptic_gap");
    }

    explicit SynapticGap(const std::string& name)
        : CellStructuralComponent(name, UVBounds(0.0f, 0.0f, 1.0f, 1.0f), "attachment") {
        attributes_.setCategory("synaptic_gap");
    }

    void flood(float released_glutamate_uM) {
        glutamate_concentration_uM_ += released_glutamate_uM;
    }

    void stepDecay() {
        glutamate_concentration_uM_ *= (1.0f - (clearance_rate_ + diffusion_loss_));
        if (glutamate_concentration_uM_ < 0.001f) {
            glutamate_concentration_uM_ = 0.0f;
        }
    }

    void reset() override {
        clear();
    }

    void clear() {
        glutamate_concentration_uM_ = 0.0f;
    }

    float getGlutamateConcentration_uM() const {
        return glutamate_concentration_uM_;
    }
};