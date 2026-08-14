#pragma once
#include "geometry/uv_coords.hpp"
#include <string>

class SteriociliaPatch;

/**
 * @brief Abstract polymorphic base class for all cellular surfaces and structural components.
 * Enables cells to modularly possess multiple surfaces (apical, lateral, basal, phalangeal)
 * with or without sensory stereocilia / hairs, and with custom UV relative boundaries.
 */
class CellStructuralComponent {
protected:
    std::string surface_name_{"Generic Surface"};
    UVBounds surface_bounds_{0.0f, 0.0f, 1.0f, 1.0f};

public:
    CellStructuralComponent() = default;
    explicit CellStructuralComponent(const std::string& name, const UVBounds& bounds = UVBounds(0.0f, 0.0f, 1.0f, 1.0f))
        : surface_name_(name), surface_bounds_(bounds) {}
    virtual ~CellStructuralComponent() = default;

    virtual void setSurface(float min_u, float min_v, float max_u, float max_v) {
        surface_bounds_ = UVBounds(min_u, min_v, max_u, max_v);
    }

    const UVBounds& getSurfaceBounds() const { return surface_bounds_; }
    const std::string& getSurfaceName() const { return surface_name_; }

    virtual bool hasHairs() const { return false; }
    virtual size_t getHairCount() const { return 0; }
    virtual void deflect(float displacement) {}
    virtual float computeConductance_nS() const { return 0.0f; }
    virtual float computeTransductionCurrent_pA(float driving_force_mV) const { return 0.0f; }
    virtual void reset() {}
    virtual void attach(const SteriociliaPatch& steriocilia_patch) {}
};