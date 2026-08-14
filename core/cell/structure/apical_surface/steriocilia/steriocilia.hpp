#pragma once
#include "cell/structure/apical_surface/steriocilia/METChannel/met_channel.hpp"
#include "geometry/uv_coords.hpp"
#include <vector>
#include <numeric>
#include <cmath>

/**
 * @brief Individual stereocilium with height, stiffness, and MET channel apparatus.
 */
class Steriocilia {
private:
    float height_{1.0f};          // Relative height [0.0, 1.0] (graded within hair bundle)
    float stiffness_{1.0f};       // Mechanical stiffness
    UVPoint position_{0.5f, 0.5f};// Local UV position on apical surface [0.0, 1.0]
    float current_deflection_{0.0f};
    TipLink tip_link_{};
    METChannel met_channel_{};

public:
    Steriocilia() = default;
    Steriocilia(float height, float stiffness, const UVPoint& pos)
        : height_(height), stiffness_(stiffness), position_(pos) {}

    void setHeight(float height) { height_ = height; }
    void setStiffness(float stiffness) { stiffness_ = stiffness; }
    void setPosition(float u, float v) { position_ = UVPoint(u, v); }

    void attach(const TipLink& tip_link) {
        tip_link_ = tip_link;
    }

    /**
     * @brief Deflect the stereocilium by a mechanical shear force or displacement
     */
    void deflect(float displacement) {
        if (displacement <= 0.001f) {
            current_deflection_ = 0.0f;
            tip_link_.reset();
            met_channel_.reset();
            return;
        }
        current_deflection_ = displacement / std::max(0.1f, stiffness_);
        tip_link_.stretch(current_deflection_);
        met_channel_.updateFromTipLink(tip_link_);
    }

    void reset() {
        current_deflection_ = 0.0f;
        tip_link_.reset();
        met_channel_.reset();
    }

    float getHeight() const { return height_; }
    float getStiffness() const { return stiffness_; }
    const UVPoint& getPosition() const { return position_; }
    float getDeflection() const { return current_deflection_; }
    const TipLink& getTipLink() const { return tip_link_; }
    const METChannel& getMETChannel() const { return met_channel_; }
    float getConductance_nS() const { return met_channel_.getConductance_nS(); }
};

/**
 * @brief Sensory bundle of stereocilia arranged on a hair cell's apical surface.
 */
class SteriociliaPatch {
private:
    std::vector<Steriocilia> cilia_bundle_{};
    float bundle_deflection_{0.0f};

public:
    SteriociliaPatch() = default;

    SteriociliaPatch(size_t num_cilia, float min_height = 0.8f, float max_height = 1.2f, float stiffness = 4.0f) {
        cilia_bundle_.reserve(num_cilia);
        for (size_t i = 0; i < num_cilia; ++i) {
            float frac = (num_cilia > 1) ? static_cast<float>(i) / static_cast<float>(num_cilia - 1) : 0.5f;
            float h = min_height + frac * (max_height - min_height);
            cilia_bundle_.emplace_back(h, stiffness, UVPoint(frac, 0.5f));
        }
    }

    void attach(const Steriocilia& cilia) {
        cilia_bundle_.push_back(cilia);
    }

    /**
     * @brief Shears/bends the entire stereocilia bundle (e.g. from tectorial membrane contact)
     */
    void deflectBundle(float displacement) {
        bundle_deflection_ = displacement;
        for (auto& cilia : cilia_bundle_) {
            cilia.deflect(displacement);
        }
    }

    void Bend() {
        deflectBundle(1.0f);
    }

    void reset() {
        bundle_deflection_ = 0.0f;
        for (auto& cilia : cilia_bundle_) {
            cilia.reset();
        }
    }

    float computeTotalConductance_nS() const {
        float total_g = 0.0f;
        for (const auto& cilia : cilia_bundle_) {
            total_g += cilia.getConductance_nS();
        }
        return total_g;
    }

    float computeTotalInwardCurrent_pA(float driving_force_mV) const {
        return computeTotalConductance_nS() * driving_force_mV;
    }

    float getAverageOpenProbability() const {
        if (cilia_bundle_.empty()) return 0.0f;
        float total_p = 0.0f;
        for (const auto& cilia : cilia_bundle_) {
            total_p += cilia.getMETChannel().getOpenProbability();
        }
        return total_p / static_cast<float>(cilia_bundle_.size());
    }

    size_t getCiliaCount() const { return cilia_bundle_.size(); }
    const std::vector<Steriocilia>& getBundle() const { return cilia_bundle_; }
    std::vector<Steriocilia>& getBundle() { return cilia_bundle_; }
    float getBundleDeflection() const { return bundle_deflection_; }
};