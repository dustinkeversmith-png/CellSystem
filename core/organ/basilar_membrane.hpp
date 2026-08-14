#pragma once
#include "cell/cell.hpp"
#include "cell/builder/cell_builder.hpp"
#include "nerve/nerve_connection.hpp"
#include "geometry/uv_coords.hpp"
#include <vector>
#include <cmath>
#include <iostream>

/**
 * @brief Basilar Membrane: The vibrating mechanical foundation of the Organ of Corti.
 * Exhibits tonotopic frequency tuning: stiff and narrow at the base (u=0, high freq),
 * flexible and wide at the apex (u=1, low freq).
 */
class BasilarMembrane {
private:
    UVBounds bounds_{0.0f, 0.0f, 1.0f, 1.0f};
    std::vector<Cell> inner_hair_cells_{};
    std::vector<Cell> outer_hair_cells_{};
    std::vector<float> displacement_profile_{}; // Local vertical displacement along u in [0, 1]

public:
    BasilarMembrane() = default;

    /**
     * @brief Computes characteristic tonotopic frequency (Hz) at normalized longitudinal coordinate u in [0, 1]
     * Greenwood function: f(u) = 165.4 * (10^(2.1 * (1 - u)) - 0.88)
     */
    static float getTonotopicFrequencyHz(float u) {
        u = std::clamp(u, 0.0f, 1.0f);
        return 165.4f * (std::pow(10.0f, 2.1f * (1.0f - u)) - 0.88f);
    }

    /**
     * @brief Initialize tonotopically distributed Inner and Outer Hair Cells across UV space using CellBuilder
     */
    void initializeHairCells(size_t num_ihc = 10, size_t num_ohc_rows = 3) {
        inner_hair_cells_.clear();
        outer_hair_cells_.clear();
        inner_hair_cells_.reserve(num_ihc);
        displacement_profile_.assign(num_ihc, 0.0f);

        // 1. Initialize Inner Hair Cells (single row at v = 0.2)
        for (size_t i = 0; i < num_ihc; ++i) {
            float u = (num_ihc > 1) ? static_cast<float>(i) / static_cast<float>(num_ihc - 1) : 0.5f;
            float v = 0.2f;

            CellStructuralConfiguration config = CellStructuralConfiguration::InnerHairCellConfig(u);
            
            Cell ihc = CellBuilder()
                .named("Inner Hair Cell (" + std::to_string(i) + ")")
                .withPosition(u, v)
                .withConfiguration(config)
                .withApicalHairSurface("Apical Graded Stereocilia Bundle", UVBounds(u - 0.02f, v - 0.05f, u + 0.02f, v + 0.05f), 15, 0.5f + 0.5f * u, 1.5f - 0.8f * u, 4.0f + 2.0f * (1.0f - u))
                .withLateralSurface(CellLateralSurface::LateralSpecialization::StandardJunctional, "Lateral Reticular Membrane", UVBounds(u - 0.02f, v - 0.04f, u + 0.02f, v + 0.04f))
                .withBasalSurface(CellBasolateralSurface::BasalSpecialization::RibbonSynapseActiveZone, "Basal Presynaptic Ribbon Active Zone", UVBounds(u - 0.02f, 0.0f, u + 0.02f, 0.15f))
                .withNerveConnection(std::make_shared<TypeIAfferentNerve>())
                .build();

            inner_hair_cells_.push_back(ihc);
        }

        // 2. Initialize Outer Hair Cells (3 rows at v = 0.6, 0.75, 0.9)
        float v_rows[3] = {0.6f, 0.75f, 0.9f};
        for (size_t row = 0; row < num_ohc_rows && row < 3; ++row) {
            float v = v_rows[row];
            for (size_t i = 0; i < num_ihc; ++i) {
                float u = (num_ihc > 1) ? static_cast<float>(i) / static_cast<float>(num_ihc - 1) : 0.5f;
                CellStructuralConfiguration config = CellStructuralConfiguration::OuterHairCellConfig(u);
                
                Cell ohc = CellBuilder()
                    .named("Outer Hair Cell (Row " + std::to_string(row + 1) + ", Col " + std::to_string(i) + ")")
                    .withPosition(u, v)
                    .withConfiguration(config)
                    .withApicalHairSurface("Apical W-Shaped Stereocilia Bundle", UVBounds(u - 0.02f, v - 0.04f, u + 0.02f, v + 0.04f), 20, 0.4f + 0.6f * u, 1.2f - 0.6f * u, 3.5f)
                    .withLateralSurface(CellLateralSurface::LateralSpecialization::ElectromotilePrestinWall, "Prestin Electromotile Somatic Motor Wall", UVBounds(u - 0.02f, v - 0.04f, u + 0.02f, v + 0.04f))
                    .withBasalSurface(CellBasolateralSurface::BasalSpecialization::EfferentBoutonTarget, "Basal Cholinergic Efferent Synaptic Base", UVBounds(u - 0.02f, 0.0f, u + 0.02f, 0.12f))
                    .withNerveConnection(std::make_shared<TypeIIAfferentNerve>())
                    .build();

                outer_hair_cells_.push_back(ohc);
            }
        }
    }

    /**
     * @brief Vibrates / bounces the basilar membrane under an acoustic stimulus frequency & amplitude
     * Evaluates travelling wave resonance envelope along the tonotopic axis u
     */
    void Bounce(float stimulus_frequency_hz, float amplitude_norm) {
        amplitude_norm = std::clamp(amplitude_norm, 0.0f, 1.0f);
        if (displacement_profile_.size() != inner_hair_cells_.size()) {
            displacement_profile_.assign(inner_hair_cells_.size(), 0.0f);
        }

        for (size_t i = 0; i < inner_hair_cells_.size(); ++i) {
            float u = inner_hair_cells_[i].getPosition().u;
            float char_freq = getTonotopicFrequencyHz(u);

            float octave_diff = std::abs(std::log2(std::max(1.0f, stimulus_frequency_hz) / std::max(1.0f, char_freq)));
            float resonance = std::exp(- (octave_diff * octave_diff) / (2.0f * 0.15f * 0.15f));

            displacement_profile_[i] = amplitude_norm * resonance;
        }
    }

    std::vector<Cell>& getInnerHairCells() { return inner_hair_cells_; }
    const std::vector<Cell>& getInnerHairCells() const { return inner_hair_cells_; }
    std::vector<Cell>& getOuterHairCells() { return outer_hair_cells_; }
    const std::vector<Cell>& getOuterHairCells() const { return outer_hair_cells_; }
    const std::vector<float>& getDisplacementProfile() const { return displacement_profile_; }
};
