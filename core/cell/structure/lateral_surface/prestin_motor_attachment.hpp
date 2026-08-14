#pragma once
#include "cell/structure/cell_structural_component.hpp"
#include <cmath>
#include <algorithm>

/**
 * @brief Prestin Motor Protein Array (SLC26A5) attachment driving piezoelectric somatic electromotility.
 * Can be attached to ANY cellular surface (lateral, apical, or basal).
 */
class PrestinMotorAttachment : public CellStructuralComponent {
private:
    float motor_density_{10000.0f};    // Motors per um^2
    float mechanical_strain_nm_{0.0f}; // Mechanical length deformation

public:
    PrestinMotorAttachment(float density = 10000.0f, const std::string& name = "Prestin Motor Array")
        : CellStructuralComponent(name, UVBounds(0.0f, 0.0f, 1.0f, 1.0f), "lateral_electromotile"),
          motor_density_(density) {
        attributes_.setCategory("prestin_motor");
        attributes_.addTag("electromotile");
    }

    /**
     * @brief Evaluates electromotile contraction/elongation from membrane potential
     */
    void updateElectromotility(float membrane_potential_mV) override {
        // Hyperpolarization elongates cell, depolarization contracts cell (~0.5 nm / mV)
        mechanical_strain_nm_ = (membrane_potential_mV - (-70.0f)) * 0.5f * (motor_density_ / 10000.0f);
    }

    void reset() override {
        mechanical_strain_nm_ = 0.0f;
    }

    float getMechanicalStrain_nm() const { return mechanical_strain_nm_; }
    float getMotorDensity() const { return motor_density_; }
    void setMotorDensity(float density) { motor_density_ = density; }
};
