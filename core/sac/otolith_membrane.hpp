#pragma once
#include "geometry/vector3.hpp"
#include <algorithm>
#include <cmath>

/**
 * @brief Dense calcium carbonate (calcite) crystals (Otoconia, density ~2.7 g/cm^3)
 * embedded in a gelatinous fibrous matrix.
 */
class OtolithMembrane {
private:
    float otoconia_mass_mg_{0.05f};     // Aggregate mass of otoconial layer
    float gel_stiffness_{0.8f};         // Viscoelastic gel spring constant
    Vector3 crystal_displacement_um_{}; // Displacement vector in micrometers
    Vector3 plane_orientation_{0.0f, 0.0f, 1.0f}; // Surface normal (Z for Utricle [horizontal], X for Saccule [vertical])

public:
    OtolithMembrane() = default;
    explicit OtolithMembrane(const Vector3& plane_normal) : plane_orientation_(plane_normal) {}

    /**
     * @brief Computes otoconia crystal displacement under linear acceleration a (m/s^2) and gravity g (m/s^2)
     * Inertial force: F = m * (a - g)
     */
    Vector3 computeDisplacement(const Vector3& linear_acceleration_mps2, const Vector3& gravity_mps2 = Vector3(0.0f, 0.0f, -9.81f)) {
        Vector3 total_acc = linear_acceleration_mps2 - gravity_mps2;

        // Project acceleration along the shearing plane (subtract perpendicular component)
        float normal_component = total_acc.dot(plane_orientation_);
        Vector3 shear_acc = total_acc - (plane_orientation_ * normal_component);

        // Displacement: d = F / k
        crystal_displacement_um_ = shear_acc * (otoconia_mass_mg_ / gel_stiffness_) * 10.0f;
        return crystal_displacement_um_;
    }

    void reset() {
        crystal_displacement_um_ = Vector3(0.0f, 0.0f, 0.0f);
    }

    const Vector3& getDisplacement() const { return crystal_displacement_um_; }
    float getDisplacementMagnitude_um() const { return crystal_displacement_um_.length(); }
    float getNormalizedShear() const {
        return std::clamp(getDisplacementMagnitude_um() / 15.0f, 0.0f, 1.0f);
    }
};
