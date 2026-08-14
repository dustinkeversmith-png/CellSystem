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

    CellApicalSurface()
        : CellStructuralComponent("Ciliated Apical Surface", UVBounds(0.0f, 0.8f, 1.0f, 1.0f), ComponentRole::PrimaryApical) {
        attributes_.setCategory("apical_surface");
        attributes_.addTag("mechanosensory");
    }

    explicit CellApicalSurface(
        const std::string& name,
        const UVBounds& bounds = UVBounds(0.0f, 0.8f, 1.0f, 1.0f),
        ComponentRole role = ComponentRole::PrimaryApical
    ) : CellStructuralComponent(name, bounds, role) {
        attributes_.setCategory("apical_surface");
    }


    /**
     * @brief Generic attachment to surface
     */
    void attach_to_surface(const std::string& type, const std::string& name, std::shared_ptr<CellStructuralComponent> attachment) {
        attach(type, name, attachment);
    }

    const CellStructuralComponent* getPatch(std::string type, std::string name) const {
        auto patch_comp = getAttachment(type, name);
        if (!patch_comp) {
            auto patches = getAttachmentsOfType(type);
            if (patches && !patches->empty()) {
                patch_comp = patches->begin()->second;
            }
        }

        
        return patch_comp.get();
    }
};
