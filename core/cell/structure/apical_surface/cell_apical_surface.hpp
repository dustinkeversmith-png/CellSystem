#pragma once
#include "cell/structure/cell_structural_component.hpp"
#include "cell/structure/apical_surface/steriocilia/steriocilia.hpp"
#include <unordered_map>
#include <string>
#include <memory>

struct CellApicalSurfaceConfig {
    UVBounds apical_bounds{0.0f, 0.8f, 1.0f, 1.0f};
};

/**
 * @brief Generic Ciliated / Sensory Apical Surface bearing stereocilia bundles or microvilli.
 * Manages attachments via the composite CellStructuralComponent map.
 */
class CellApicalSurface : public CellStructuralComponent {
public:
    using CellStructuralComponent::attach;

    CellApicalSurface(
        const std::string& name = "Ciliated Apical Surface",
        const UVBounds& bounds = UVBounds(0.0f, 0.8f, 1.0f, 1.0f),
        const std::string& role = "primary_apical"
    ) : CellStructuralComponent(name, bounds, role) {
        attributes_.setCategory("apical_surface");
        attributes_.addTag("mechanosensory");
    }

    /**
     * @brief Attach stereocilia patch to the surface map
     */
    void attach(const SteriociliaPatch& steriocilia_patch) {
        auto patch_ptr = std::make_shared<SteriociliaPatch>(steriocilia_patch);
        attach("steriocilia_patch", patch_ptr->getSurfaceName(), patch_ptr);
    }

    /**
     * @brief Generic attachment to surface
     */
    void attach_to_surface(const std::string& type, const std::string& name, std::shared_ptr<CellStructuralComponent> attachment) {
        attach(type, name, attachment);
    }

    const SteriociliaPatch* getPatch() const {
        auto patch_comp = getAttachment("steriocilia_patch", "Stereocilia Bundle Patch");
        if (!patch_comp) {
            auto patches = getAttachmentsOfType("steriocilia_patch");
            if (patches && !patches->empty()) {
                patch_comp = patches->begin()->second;
            }
        }
        return dynamic_cast<const SteriociliaPatch*>(patch_comp.get());
    }

    SteriociliaPatch* getPatch() {
        auto patch_comp = getAttachment("steriocilia_patch", "Stereocilia Bundle Patch");
        if (!patch_comp) {
            auto patches = getAttachmentsOfType("steriocilia_patch");
            if (patches && !patches->empty()) {
                patch_comp = patches->begin()->second;
            }
        }
        return dynamic_cast<SteriociliaPatch*>(patch_comp.get());
    }
};

/**
 * @brief Smooth Apical Surface (Cuticular plate without sensory hairs, e.g. Supporting Cells).
 */
class SmoothApicalSurface : public CellApicalSurface {
public:
    SmoothApicalSurface(
        const std::string& name = "Smooth Cuticular Plate",
        const UVBounds& bounds = UVBounds(0.0f, 0.8f, 1.0f, 1.0f)
    ) : CellApicalSurface(name, bounds, "secondary_apical") {
        attributes_.addTag("smooth_cuticular");
    }
};
