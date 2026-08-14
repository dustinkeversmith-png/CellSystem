#pragma once
#include "cell/cell.hpp"
#include "cell/builder/cell_builder.hpp"
#include "nerve/nerve_connection.hpp"
#include "fluid/fluid.hpp"
#include "geometry/uv_coords.hpp"
#include <vector>
#include <memory>
#include <iostream>

/**
 * @brief Crista Ampullaris: The saddle-shaped sensory crest located in each ampulla.
 * Holds Type-I (calyx) and Type-II (bouton) vestibular hair cells embedded into the cupula.
 */
class CristaAmpullaris {
private:
    std::string name_{"Crista Ampullaris"};
    UVBounds bounds_{0.0f, 0.0f, 1.0f, 1.0f};
    std::vector<Cell> hair_cells_{};

public:
    CristaAmpullaris() = default;
    explicit CristaAmpullaris(const std::string& name, size_t num_cells = 8)
        : name_(name) {
        initializeHairCells(num_cells);
    }

    void initializeHairCells(size_t num_cells = 8) {
        hair_cells_.clear();
        hair_cells_.reserve(num_cells);

        for (size_t i = 0; i < num_cells; ++i) {
            float u = (num_cells > 1) ? static_cast<float>(i) / static_cast<float>(num_cells - 1) : 0.5f;
            float v = 0.5f;

            // Half are Type-I (calyx), half are Type-II (bouton)
            bool is_type_i = (i % 2 == 0);

            Cell cell = CellBuilder()
                .named(name_ + " Hair Cell (" + std::to_string(i) + ")")
                .withPosition(u, v)
                .withApicalHairSurface("Apical Kinocilium & Stereocilia Bundle", UVBounds(u - 0.03f, 0.85f, u + 0.03f, 1.0f), 20, 1.2f, 1.1f, 4.5f)
                .withLateralSurface(CellLateralSurface::LateralSpecialization::StandardJunctional, "Lateral Junctional Membrane", UVBounds(u - 0.03f, 0.15f, u + 0.03f, 0.85f))
                .withBasalSurface(
                    is_type_i ? CellBasolateralSurface::BasalSpecialization::CalyxEnvelopedZone : CellBasolateralSurface::BasalSpecialization::RibbonSynapseActiveZone,
                    is_type_i ? "Basal Calyx Envelope" : "Basal Synaptic Ribbon Active Zone",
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
     * @brief Deflects all hair cells on the crista based on cupular shear displacement
     */
    void deflectHairCells(float normalized_shear, const Endolymph& endolymph) {
        for (auto& cell : hair_cells_) {
            cell.deflectStereocilia(normalized_shear);
            cell.stepTransduction(endolymph);
        }
    }

    void reset() {
        for (auto& cell : hair_cells_) {
            cell.reset();
        }
    }

    const std::string& getName() const { return name_; }
    std::vector<Cell>& getHairCells() { return hair_cells_; }
    const std::vector<Cell>& getHairCells() const { return hair_cells_; }
    size_t size() const { return hair_cells_.size(); }
};
