#pragma once
#include "cell/structure/cell_structural_component.hpp"
#include "geometry/uv_coords.hpp"
#include "math/uv_math.hpp"
#include <vector>
#include <memory>
#include <cmath>
#include <algorithm>
#include <string>

/**
 * @brief Individual stereocilium structural component with localized UV positioning,
 * mechanotransduction (MET) channel, tip link mechanics, and internal actin microfilament density.
 */
class Steriocilia : public CellStructuralComponent {
private:
    UVPoint relative_position_{0.5f, 0.5f}; // UV coordinate on the apical cuticular plate
    float height_um_{2.5f};                 // Height of the stereocilium (1-8 um)
    float radius_um_{0.1f};                 // Diameter ~200 nm
    float stiffness_N_per_m_{0.002f};       // Bundle mechanical stiffness
    float actin_density_{1.0f};             // Cytoskeletal F-actin microfilament core density

    // MET Channel Mechanics
    float tip_link_tension_pN_{0.0f};
    float open_probability_{0.15f};         // Resting open probability (~10-15%)
    float max_met_conductance_nS_{0.25f};   // ~250 pS single-channel conductance
    float displacement_um_{0.0f};           // Current mechanical deflection

public:
    Steriocilia() : CellStructuralComponent("Stereocilium", UVBounds(0.0f, 0.0f, 1.0f, 1.0f), ComponentRole::Attachment) {
        attributes_.setCategory("steriocilia");
    }

    Steriocilia(const UVPoint& pos, float height, float stiffness = 0.002f, float actin_density = 1.0f)
        : CellStructuralComponent("Stereocilium", UVBounds(pos.u - 0.02f, pos.v - 0.02f, pos.u + 0.02f, pos.v + 0.02f), ComponentRole::Attachment),
          relative_position_(pos), height_um_(height), stiffness_N_per_m_(stiffness), actin_density_(actin_density) {
        attributes_.setCategory("steriocilia");
    }

    bool hasHairs() const override { return true; }
    size_t getHairCount() const override { return 1; }

    /**
     * @brief Deflect the stereocilium using the continuous UV-Z spatial displacement field
     */
    void deflect(const UVZFunction& uvz_func) override {
        // Evaluate displacement at the stereocilium's specific (u, v) and tip height z
        float norm_z = std::clamp(height_um_ / 10.0f, 0.1f, 1.0f);
        displacement_um_ = uvz_func.evaluate(relative_position_.u, relative_position_.v, norm_z);

        // Mechanotransduction activation curve (Boltzmann two-state model)
        // P_open = 1 / (1 + exp(-(x - x_0) / dx))
        float x_effective = displacement_um_ * std::sqrt(actin_density_); // Actin density reinforces stiffness & force transmission
        float delta_x = (x_effective - 0.04f) / 0.025f;
        open_probability_ = 1.0f / (1.0f + std::exp(-delta_x));
        open_probability_ = std::clamp(open_probability_, 0.0f, 1.0f);

        tip_link_tension_pN_ = stiffness_N_per_m_ * displacement_um_ * 1e6f;
    }

    float computeConductance_nS() const override {
        return max_met_conductance_nS_ * open_probability_;
    }

    float computeTransductionCurrent_pA(float driving_force_mV) const override {
        // I_MET = g_MET * (V_m - E_MET)
        return computeConductance_nS() * driving_force_mV;
    }

    void reset() override {
        displacement_um_ = 0.0f;
        open_probability_ = 0.15f;
        tip_link_tension_pN_ = 0.0f;
    }

    const UVPoint& getRelativePosition() const { return relative_position_; }
    float getHeight() const { return height_um_; }
    float getActinDensity() const { return actin_density_; }
    void setActinDensity(float density) { actin_density_ = std::max(0.1f, density); }
    float getDisplacement() const { return displacement_um_; }
    float getOpenProbability() const { return open_probability_; }
    float getTipLinkTension() const { return tip_link_tension_pN_; }
};

/**
 * @brief Composite stereocilia patch / hair bundle holding a staircase array of stereocilia.
 */
class SteriociliaPatch : public CellStructuralComponent {
private:
    float min_height_um_{1.5f};
    float max_height_um_{5.5f};
    float actin_density_{1.0f};

public:
    SteriociliaPatch() : CellStructuralComponent("Stereocilia Bundle Patch", UVBounds(0.0f, 0.0f, 1.0f, 1.0f), ComponentRole::Attachment) {
        attributes_.setCategory("steriocilia_patch");
    }

    explicit SteriociliaPatch(
        size_t num_cilia,
        float min_h = 1.5f,
        float max_h = 5.5f,
        float stiffness = 0.002f,
        float actin_density = 1.0f,
        const std::string& name = "Stereocilia Bundle Patch"
    ) : CellStructuralComponent(name, UVBounds(0.0f, 0.0f, 1.0f, 1.0f), ComponentRole::Attachment),
        min_height_um_(min_h), max_height_um_(max_h), actin_density_(actin_density) {
        
        attributes_.setCategory("steriocilia_patch");

        // Generate staircase organization across UV space
        for (size_t i = 0; i < num_cilia; ++i) {
            float frac = (num_cilia > 1) ? static_cast<float>(i) / static_cast<float>(num_cilia - 1) : 0.5f;
            float u = 0.15f + 0.70f * frac;
            float v = 0.20f + 0.60f * frac;
            float h = min_h + (max_h - min_h) * frac;
            auto cilia = std::make_shared<Steriocilia>(UVPoint(u, v), h, stiffness, actin_density);
            attach("steriocilia", "cilia_" + std::to_string(i), cilia);
        }
    }

    bool hasHairs() const override {
        return getHairCount() > 0;
    }

    size_t getHairCount() const override {
        auto cilia_map = getAttachmentsOfType("steriocilia");
        return cilia_map ? cilia_map->size() : 0;
    }

    size_t getCiliaCount() const {
        return getHairCount();
    }

    float computeTotalConductance_nS() const {
        return computeConductance_nS();
    }

    float computeTotalInwardCurrent_pA(float driving_force_mV) const {
        return computeTransductionCurrent_pA(driving_force_mV);
    }

    void setActinDensity(float density) {
        actin_density_ = density;
        auto cilia_map = getAttachmentsOfType("steriocilia");
        if (cilia_map) {
            for (auto& [name, comp] : *cilia_map) {
                auto cilia = std::dynamic_pointer_cast<Steriocilia>(comp);
                if (cilia) cilia->setActinDensity(density);
            }
        }
    }

    float getActinDensity() const { return actin_density_; }
};