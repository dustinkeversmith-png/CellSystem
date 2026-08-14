#pragma once
#include <vector>
#include "receptors/cell_membrane_receptor.hpp"

/**
 * @brief Plasma membrane bounding the hair cell body, maintaining ion gradients and capacitance.
 */
class CellMembrane {
private:
    float membrane_capacitance_pF_{10.0f};  // ~10 pF for typical hair cell
    float membrane_resistance_MOhm_{500.0f};// ~500 MOhm resting input resistance

    float resting_potential_mV_{-45.0f};    // Typical hair cell resting potential (-45 to -60 mV)
    float current_potential_mV_{-45.0f};
    
    std::vector<CellMembraneReceptor> receptors_{};

public:
    CellMembrane() = default;
    CellMembrane(float rest_mV, float cap_pF, float res_MOhm)
        : membrane_capacitance_pF_(cap_pF),
          membrane_resistance_MOhm_(res_MOhm),
          resting_potential_mV_(rest_mV),
          current_potential_mV_(rest_mV) {}

    void addReceptor(const CellMembraneReceptor& receptor) {
        receptors_.push_back(receptor);
    }

    void setPotential(float potential_mV) {
        current_potential_mV_ = potential_mV;
    }

    void resetPotential() {
        current_potential_mV_ = resting_potential_mV_;
    }

    float getPotential() const { return current_potential_mV_; }
    float getRestingPotential() const { return resting_potential_mV_; }
    float getCapacitance() const { return membrane_capacitance_pF_; }
    float getResistance() const { return membrane_resistance_MOhm_; }
    const std::vector<CellMembraneReceptor>& getReceptors() const { return receptors_; }
};