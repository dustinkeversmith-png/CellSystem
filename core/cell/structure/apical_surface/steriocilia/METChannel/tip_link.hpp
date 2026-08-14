#pragma once
#include <algorithm>

/**
 * @brief Tip link protein filament connecting the tops of adjacent stereocilia.
 * Transmits mechanical tension directly to gating springs of MET channels.
 */
class TipLink {
private:
    float rest_length_{1.0f};          // Relative resting length
    float current_tension_{0.0f};      // Normalized tension [0.0, 1.0]
    float spring_constant_{5.0f};      // Stiffness of the gating spring
    bool intact_{true};

public:
    TipLink() = default;
    explicit TipLink(float spring_k) : spring_constant_(spring_k) {}

    void stretch(float delta_displacement) {
        if (!intact_) {
            current_tension_ = 0.0f;
            return;
        }
        // Tension increases with positive (excitatory) displacement
        if (delta_displacement > 0.0f) {
            current_tension_ = std::clamp(delta_displacement * spring_constant_, 0.0f, 1.0f);
        } else {
            // Inhibitory deflection slackens the tip link
            current_tension_ = 0.0f;
        }
    }

    void reset() {
        current_tension_ = 0.0f;
    }

    float getTension() const { return current_tension_; }
    bool isIntact() const { return intact_; }
    void setIntact(bool state) { intact_ = state; }
};