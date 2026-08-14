#pragma once
#include <string>
#include <memory>
#include <cmath>
#include "geometry/uv_coords.hpp"
#include "geometry/vector3.hpp"
#include "fluid/fluid.hpp"

/**
 * @brief Abstract base class for all membranous ducts in the labyrinth.
 * Manages endolymph fluid volume, hydrodynamic dimensions, and flow rate.
 */
class DuctBase {
protected:
    std::string name_{"Generic Duct"};
    float length_mm_{15.0f};           // Duct length in millimeters (~15-20 mm for semicircular ducts)
    float radius_mm_{0.2f};            // Lumen radius in millimeters (~0.15-0.25 mm)
    float flow_velocity_mm_s_{0.0f};   // Instantaneous endolymph flow velocity
    float volume_flow_rate_mm3_s_{0.0f};// Volume flow rate Q = v * A
    Endolymph endolymph_{80.0f};       // High K+ endolymph (+80 mV)
    UVBounds duct_bounds_{0.0f, 0.0f, 1.0f, 1.0f};

public:
    DuctBase() = default;
    explicit DuctBase(const std::string& name, float length_mm = 15.0f, float radius_mm = 0.2f)
        : name_(name), length_mm_(length_mm), radius_mm_(radius_mm) {}
    virtual ~DuctBase() = default;

    const std::string& getName() const { return name_; }
    float getLength() const { return length_mm_; }
    float getRadius() const { return radius_mm_; }
    float getCrossSectionArea_mm2() const { return 3.14159265f * radius_mm_ * radius_mm_; }
    float getVolume_mm3() const { return getCrossSectionArea_mm2() * length_mm_; }

    float getFlowVelocity() const { return flow_velocity_mm_s_; }
    float getVolumeFlowRate() const { return volume_flow_rate_mm3_s_; }
    Endolymph& getEndolymph() { return endolymph_; }
    const Endolymph& getEndolymph() const { return endolymph_; }

    virtual void setFlow(float velocity_mm_s) {
        flow_velocity_mm_s_ = velocity_mm_s;
        volume_flow_rate_mm3_s_ = velocity_mm_s * getCrossSectionArea_mm2();
    }

    virtual void resetFlow() {
        flow_velocity_mm_s_ = 0.0f;
        volume_flow_rate_mm3_s_ = 0.0f;
    }
};
