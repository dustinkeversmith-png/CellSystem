#pragma once
#include "cell/structure/cell_structural_component.hpp"
#include <cmath>
#include <algorithm>

/**
 * @brief Voltage-gated L-type calcium channels (CaV1.3).
 * Attachable to any cell surface (apical, lateral, basolateral).
 */
class VoltageGatedChannels : public CellStructuralComponent {
public:
    float voltage_threshold_mV{-48.0f};  // Activation threshold
    float activation_midpoint_mV{-30.0f}; // V_1/2
    float slope_factor_mV{5.0f};          // Activation slope k
    float max_ca_current_pA{120.0f};      // Peak inward Ca2+ current
    float current_ca_current_pA{0.0f};
    float open_probability{0.0f};

    VoltageGatedChannels() : CellStructuralComponent("Voltage-Gated CaV1.3 Channels", UVBounds(0.0f, 0.0f, 1.0f, 1.0f), "attachment") {
        attributes_.setCategory("voltage_gated_channels");
    }

    VoltageGatedChannels(float threshold_mV, float midpoint_mV, float max_current, const std::string& name = "CaV1.3 Channels")
        : CellStructuralComponent(name, UVBounds(0.0f, 0.0f, 1.0f, 1.0f), "attachment"),
          voltage_threshold_mV(threshold_mV),
          activation_midpoint_mV(midpoint_mV),
          max_ca_current_pA(max_current) {
        attributes_.setCategory("voltage_gated_channels");
    }

    void updateVoltage(float membrane_potential_mV) override {
        if (membrane_potential_mV < voltage_threshold_mV) {
            open_probability = 0.0f;
            current_ca_current_pA = 0.0f;
        } else {
            open_probability = 1.0f / (1.0f + std::exp(-(membrane_potential_mV - activation_midpoint_mV) / slope_factor_mV));
            current_ca_current_pA = max_ca_current_pA * open_probability;
        }
    }

    void reset() override {
        open_probability = 0.0f;
        current_ca_current_pA = 0.0f;
    }

    float getCalciumCurrent_pA() const { return current_ca_current_pA; }
    float getOpenProbability() const { return open_probability; }
};