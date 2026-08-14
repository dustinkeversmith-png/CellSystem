#pragma once
#include "duct_base.hpp"
#include <cmath>

/**
 * @brief Membranous semicircular duct positioned in 3D space with a plane normal vector.
 * Translates 3D head angular acceleration into inertial endolymph flow.
 */
class SemicircularDuct : public DuctBase {
public:
    enum class DuctOrientation {
        Anterior_Superior, // Pitch axis (sagittal/vertical plane)
        Posterior,         // Roll axis (coronal/vertical plane)
        Lateral_Horizontal // Yaw axis (horizontal plane)
    };

private:
    DuctOrientation orientation_{DuctOrientation::Lateral_Horizontal};
    Vector3 plane_normal_{0.0f, 0.0f, 1.0f}; // Unit normal vector perpendicular to the canal loop plane
    float major_radius_mm_{3.2f};             // Radius of the semicircular arc (~3.2 mm)
    float hydrodynamic_damping_{0.15f};

public:
    SemicircularDuct() : DuctBase("Lateral Semicircular Duct", 18.0f, 0.20f) {
        setOrientation(DuctOrientation::Lateral_Horizontal);
    }

    explicit SemicircularDuct(DuctOrientation orientation)
        : DuctBase("Semicircular Duct", 18.0f, 0.20f) {
        setOrientation(orientation);
    }

    void setOrientation(DuctOrientation orientation) {
        orientation_ = orientation;
        switch (orientation) {
            case DuctOrientation::Lateral_Horizontal:
                name_ = "Lateral (Horizontal) Semicircular Duct";
                plane_normal_ = Vector3(0.0f, 0.0f, 1.0f); // Responds to Yaw (Z-axis rotation)
                break;
            case DuctOrientation::Anterior_Superior:
                name_ = "Anterior (Superior) Semicircular Duct";
                plane_normal_ = Vector3(0.0f, 1.0f, 0.0f); // Responds to Pitch (Y-axis rotation)
                break;
            case DuctOrientation::Posterior:
                name_ = "Posterior Semicircular Duct";
                plane_normal_ = Vector3(1.0f, 0.0f, 0.0f); // Responds to Roll (X-axis rotation)
                break;
        }
    }

    /**
     * @brief Computes inertial endolymph flow induced by 3D angular acceleration (rad/s^2)
     * Inertial pressure: delta_P = 2 * rho * ArcArea * (alpha dot n)
     * Flow velocity: v = delta_P * r^2 / (8 * mu * L)
     */
    float computeInertialFlow(const Vector3& angular_acceleration_rad_s2) {
        // Project angular acceleration onto canal plane normal
        float alpha_effective = angular_acceleration_rad_s2.dot(plane_normal_);

        // Dynamic fluid displacement (mm/s)
        float loop_area_mm2 = 3.14159265f * major_radius_mm_ * major_radius_mm_;
        float flow_velocity = alpha_effective * (loop_area_mm2 / (2.0f * length_mm_)) * 0.12f;

        setFlow(flow_velocity);
        return flow_velocity;
    }

    DuctOrientation getOrientation() const { return orientation_; }
    const Vector3& getPlaneNormal() const { return plane_normal_; }
    float getMajorRadius() const { return major_radius_mm_; }
};
