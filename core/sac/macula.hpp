#pragma once
#include "cell/cell.hpp"
#include "cell/builder/cell_builder.hpp"
#include "nerve/nerve_connection.hpp"
#include "otolith_membrane.hpp"
#include "fluid/fluid.hpp"
#include "geometry/uv_coords.hpp"
#include <vector>
#include <memory>
#include <iostream>

/**
 * @brief Macula: Sensory patch of the otolith organs (Macula Utriculi & Macula Sacculi).
 * Hair cells project their stereocilia and kinocilia into the overlying otolithic membrane.
 */
class Macula {
private:
    std::string name_{"Macula"};
    UVBounds bounds_{0.0f, 0.0f, 1.0f, 1.0f};
    OtolithMembrane otolith_membrane_{};
    std::vector<Cell> hair_cells_{};

public:
    Macula() = default;
    Macula(const std::string& name, const Vector3& plane_normal, size_t cell_count = 8)
        : name_(name), otolith_membrane_(plane_normal) {
        initializeHairCells(cell_count);
    }

    void initializeHairCells(size_t cell_count = 8) {
        hair_cells_.clear();
        hair_cells_.reserve(cell_count);

        for (size_t i = 0; i < cell_count; ++i) {
            float u = (cell_count > 1) ? static_cast<float>(i) / static_cast<float>(cell_count - 1) : 0.5f;
            float v = 0.5f;
            bool is_type_i = (i % 2 == 0);

            Cell cell = CellBuilder()
                .named(name_ + " Hair Cell (" + std::to_string(i) + ")")
                .withPosition(u, v)
                .withApicalHairSurface("Apical Otolithic Hair Bundle", UVBounds(u - 0.03f, 0.85f, u + 0.03f, 1.0f), 18, 1.1f, 1.0f, 4.2f)
                .withLateralSurface(CellLateralSurface::LateralSpecialization::StandardJunctional, "Lateral Junctional Wall", UVBounds(u - 0.03f, 0.15f, u + 0.03f, 0.85f))
                .withBasalSurface(
                    is_type_i ? CellBasolateralSurface::BasalSpecialization::CalyxEnvelopedZone : CellBasolateralSurface::BasalSpecialization::RibbonSynapseActiveZone,
                    is_type_i ? "Basal Otolithic Calyx Envelope" : "Basal Otolithic Ribbon Zone",
                    UVBounds(u - 0.03f, 0.0f, u + 0.03f, 0.15f)
                )
                .withNerveConnection(
                    is_type_i ? std::static_pointer_cast<NerveConnection>(std::make_shared<VestibularCalyxNerve>())
                              : std::static_pointer_cast<NerveConnection>(std::make_shared<TypeIAfferentNerve>())
                )
                .build();

            hair_cells_.push_back(cell);
        }
    }

    /**
     * @brief Process linear acceleration and gravity through the otolith membrane and hair cells
     */
    void processAcceleration(const Vector3& acceleration_mps2, const Endolymph& endolymph, const Vector3& gravity_mps2 = Vector3(0.0f, 0.0f, -9.81f)) {
        otolith_membrane_.computeDisplacement(acceleration_mps2, gravity_mps2);
        float normalized_shear = otolith_membrane_.getNormalizedShear();

        for (auto& cell : hair_cells_) {
            cell.deflectStereocilia(normalized_shear);
            cell.stepTransduction(endolymph);
        }
    }

    void reset() {
        otolith_membrane_.reset();
        for (auto& cell : hair_cells_) {
            cell.reset();
        }
    }

    const std::string& getName() const { return name_; }
    OtolithMembrane& getOtolithMembrane() { return otolith_membrane_; }
    const OtolithMembrane& getOtolithMembrane() const { return otolith_membrane_; }
    std::vector<Cell>& getHairCells() { return hair_cells_; }
    const std::vector<Cell>& getHairCells() const { return hair_cells_; }
    size_t size() const { return hair_cells_.size(); }
};
