#pragma once
#include "cell/structure/cell_structural_component.hpp"
#include "cell/structure/lateral_surface/prestin_motor_attachment.hpp"
#include <cmath>
#include <algorithm>
#include <string>
#include <memory>

/**
 * @brief Generic Lateral Surface of a cell.
 * Automatically delegates electromotility, junctional adhesion, and support functions
 * to its attached structural components (e.g. PrestinMotorAttachment).
 */
class CellLateralSurface : public CellStructuralComponent {
public:
    CellLateralSurface(
        const std::string& name = "Standard Lateral Surface",
        const UVBounds& bounds = UVBounds(0.0f, 0.2f, 1.0f, 0.8f),
        const std::string& role = "lateral_junctional"
    ) : CellStructuralComponent(name, bounds, role) {
        attributes_.setCategory("lateral_surface");
    }

    /**
     * @brief Attach a prestin motor array to confer electromotility
     */
    void withElectromotileMotors(float density = 10000.0f) {
        attributes_.setRole("lateral_electromotile");
        attributes_.addTag("prestin");
        attach("prestin_motor", "prestin_array", std::make_shared<PrestinMotorAttachment>(density));
    }

    float getPrestinDensity() const {
        auto p = getAttachment("prestin_motor", "prestin_array");
        if (!p) {
            auto group = getAttachmentsOfType("prestin_motor");
            if (group && !group->empty()) p = group->begin()->second;
        }
        auto prestin = std::dynamic_pointer_cast<PrestinMotorAttachment>(p);
        return prestin ? prestin->getMotorDensity() : 0.0f;
    }

    void setPrestinDensity(float density) {
        auto p = getAttachment("prestin_motor", "prestin_array");
        if (p) {
            auto prestin = std::dynamic_pointer_cast<PrestinMotorAttachment>(p);
            if (prestin) prestin->setMotorDensity(density);
        } else if (density > 0.0f) {
            withElectromotileMotors(density);
        }
    }
};
