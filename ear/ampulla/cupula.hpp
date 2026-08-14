#pragma once
#include <cmath>
#include <algorithm>
#include "geometry/uv_coords.hpp"

/**
 * @brief Cupula: Gelatinous diaphragm spanning the ampullary lumen over the crista ampullaris.
 * Displaces in a swinging-door or diaphragmatic manner in response to endolymph flow.
 */
class Cupula {
private:
    float angular_deflection_deg_{0.0f}; // Deflection angle in degrees
    float max_deflection_deg_{30.0f};     // Saturation deflection limit
    float elastic_stiffness_{2.5f};      // Viscoelastic restoration constant
    float hydrodynamic_coupling_{8.0f};  // Converts mm/s flow velocity to angular deflection

public:
    Cupula() = default;

    /**
     * @brief Computes cupular deflection resulting from endolymph flow velocity (mm/s)
     */
    float updateFlow(float endolymph_flow_velocity_mm_s) {
        // Deflection angle is proportional to flow velocity and hydrodynamic drag
        float raw_deflection = endolymph_flow_velocity_mm_s * hydrodynamic_coupling_;
        angular_deflection_deg_ = std::clamp(raw_deflection, -max_deflection_deg_, max_deflection_deg_);
        return angular_deflection_deg_;
    }

    /**
     * @brief Returns normalized shear displacement [0.0, 1.0] applied to underlying stereocilia
     */
    float getNormalizedShearDisplacement() const {
        return std::clamp(std::abs(angular_deflection_deg_) / max_deflection_deg_, 0.0f, 1.0f);
    }

    void reset() {
        angular_deflection_deg_ = 0.0f;
    }

    float getDeflectionAngleDeg() const { return angular_deflection_deg_; }
    bool isExcited() const { return angular_deflection_deg_ > 0.5f; }
    bool isInhibited() const { return angular_deflection_deg_ < -0.5f; }
};
