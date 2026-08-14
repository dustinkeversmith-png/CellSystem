#pragma once
#include <cmath>
#include <algorithm>

/**
 * @brief Voltage-gated L-type calcium channels (CaV1.3) at the hair cell basolateral active zone.
 * Characterized by low activation threshold (-50 mV) and rapid kinetics.
 */
class VoltageGatedChannels {
public:
    float voltage_threshold_mV{-48.0f};  // Activation threshold
    float activation_midpoint_mV{-30.0f}; // V_1/2
    float slope_factor_mV{5.0f};          // Activation slope k
    float max_ca_current_pA{120.0f};      // Peak inward Ca2+ current
    float current_ca_current_pA{0.0f};
    float open_probability{0.0f};

    VoltageGatedChannels() = default;
    VoltageGatedChannels(float threshold_mV, float midpoint_mV, float max_current)
        : voltage_threshold_mV(threshold_mV),
          activation_midpoint_mV(midpoint_mV),
          max_ca_current_pA(max_current) {}

    /**
     * @brief Update Ca2+ channel open probability based on basolateral membrane potential
     */
    void updateVoltage(float basolateral_potential_mV) {
        if (basolateral_potential_mV < voltage_threshold_mV) {
            open_probability = 0.0f;
            current_ca_current_pA = 0.0f;
        } else {
            // Boltzmann activation curve: m_inf = 1 / (1 + exp(-(V - V_1/2) / k))
            open_probability = 1.0f / (1.0f + std::exp(-(basolateral_potential_mV - activation_midpoint_mV) / slope_factor_mV));
            current_ca_current_pA = max_ca_current_pA * open_probability;
        }
    }

    void reset() {
        open_probability = 0.0f;
        current_ca_current_pA = 0.0f;
    }

    float getCalciumCurrent_pA() const { return current_ca_current_pA; }
    float getOpenProbability() const { return open_probability; }
};