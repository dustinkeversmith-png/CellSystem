#pragma once
#include "cell/structure/apical_surface/steriocilia/METChannel/tip_link.hpp"
#include <cmath>
#include <algorithm>

/**
 * @brief Mechano-Electrical Transduction (MET) ion channel located at stereocilia tips.
 * Rapidly gates open in response to tip-link tension, admitting K+ (and some Ca2+).
 */
class METChannel {
private:
    float resting_open_prob_{0.05f};   // ~5% resting open probability at rest
    float open_probability_{0.05f};
    float max_conductance_nS_{0.5f};   // Max conductance per stereocilium tip
    float current_conductance_nS_{0.025f};

public:
    METChannel() : current_conductance_nS_(max_conductance_nS_ * resting_open_prob_) {}
    explicit METChannel(float resting_prob, float max_g)
        : resting_open_prob_(resting_prob),
          open_probability_(resting_prob),
          max_conductance_nS_(max_g),
          current_conductance_nS_(max_g * resting_prob) {}

    /**
     * @brief Update gating state based on connected tip link tension
     */
    void updateFromTipLink(const TipLink& tip_link) {
        float tension = tip_link.getTension();
        if (tension <= 0.001f) {
            open_probability_ = resting_open_prob_;
        } else {
            // Boltzmann activation: P_open(T) = P_rest + (1 - P_rest) / (1 + exp(-(T - 0.25) / 0.10))
            float p_active = 1.0f / (1.0f + std::exp(-(tension - 0.25f) / 0.10f));
            open_probability_ = resting_open_prob_ + (1.0f - resting_open_prob_) * p_active;
        }
        open_probability_ = std::clamp(open_probability_, 0.0f, 1.0f);
        current_conductance_nS_ = max_conductance_nS_ * open_probability_;
    }

    void reset() {
        open_probability_ = resting_open_prob_;
        current_conductance_nS_ = max_conductance_nS_ * resting_open_prob_;
    }

    float getOpenProbability() const { return open_probability_; }
    float getConductance_nS() const { return current_conductance_nS_; }
};