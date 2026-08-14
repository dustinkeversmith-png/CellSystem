#pragma once
#include "cell/structure/cell_structural_component.hpp"
#include <cmath>
#include <algorithm>

/**
 * @brief Lateral surface of a cell (can model electromotility, phalangeal support, or intercellular junctions).
 */
class CellLateralSurface : public CellStructuralComponent {
public:
    enum class LateralSpecialization {
        StandardJunctional,      // Intercellular tight junctions & gap junctions
        PhalangealSupportStalk,  // Rigid microtubule stalk supporting neighboring hair cell reticular lamina
        ElectromotilePrestinWall,// Dense array of prestin motor proteins driving somatic electromotility
        MicrovillousAbsorptive   // Dense microvilli for fluid/ion homeostasis
    };

private:
    LateralSpecialization specialization_{LateralSpecialization::StandardJunctional};
    float prestin_motor_density_{0.0f}; // Motor proteins per um^2 (up to ~30,000 in OHCs)
    float mechanical_strain_nm_{0.0f};  // Mechanical length change from voltage

public:
    CellLateralSurface()
        : CellStructuralComponent("Standard Lateral Surface", UVBounds(0.0f, 0.2f, 1.0f, 0.8f)) {}

    explicit CellLateralSurface(
        LateralSpecialization spec, 
        const std::string& name = "Specialized Lateral Surface",
        const UVBounds& bounds = UVBounds(0.0f, 0.2f, 1.0f, 0.8f)
    ) : CellStructuralComponent(name, bounds), specialization_(spec) {
        if (spec == LateralSpecialization::ElectromotilePrestinWall) {
            prestin_motor_density_ = 10000.0f;
        }
    }

    bool hasHairs() const override { return false; }
    size_t getHairCount() const override { return 0; }

    /**
     * @brief Evaluates electromotile contraction/expansion driven by membrane potential
     */
    void updateElectromotility(float membrane_potential_mV) {
        if (specialization_ == LateralSpecialization::ElectromotilePrestinWall) {
            // Hyperpolarization elongates cell, depolarization contracts cell (~20 nm / mV)
            mechanical_strain_nm_ = (membrane_potential_mV - (-70.0f)) * 0.5f;
        }
    }

    void reset() override {
        mechanical_strain_nm_ = 0.0f;
    }

    LateralSpecialization getSpecialization() const { return specialization_; }
    float getMechanicalStrain_nm() const { return mechanical_strain_nm_; }
    float getPrestinDensity() const { return prestin_motor_density_; }
};
