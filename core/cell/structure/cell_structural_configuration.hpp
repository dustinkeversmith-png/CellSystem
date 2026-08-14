#pragma once
#include "geometry/uv_coords.hpp"
#include <string>

/**
 * @brief Structural configuration template parameters for cell construction
 */
struct CellStructuralConfiguration {
    std::string cell_type{"InnerHairCell"};
    float height{30.0f};           // Resting cell height in micrometers
    float diameter{10.0f};         // Cell soma diameter in micrometers
    float restPotential{-65.0f};   // Baseline resting potential in mV
    float membraneCapacitance_pF{10.0f};
    int defaultHairCount{24};
    bool hasElectromotility{false};

    static CellStructuralConfiguration default_config() {
        CellStructuralConfiguration cfg;
        cfg.cell_type = "GenericCell";
        cfg.height = 30.0f;
        cfg.diameter = 10.0f;
        cfg.restPotential = -65.0f;
        cfg.membraneCapacitance_pF = 10.0f;
        cfg.defaultHairCount = 20;
        cfg.hasElectromotility = false;
        return cfg;
    }

    static CellStructuralConfiguration InnerHairCellConfig(float tonotopic_u = 0.5f) {
        CellStructuralConfiguration cfg;
        cfg.cell_type = "InnerHairCell";
        cfg.height = 35.0f + 15.0f * (1.0f - tonotopic_u); // Apical cells taller than basal
        cfg.diameter = 12.0f;
        cfg.restPotential = -70.0f;
        cfg.membraneCapacitance_pF = 9.5f;
        cfg.defaultHairCount = 24;
        cfg.hasElectromotility = false;
        return cfg;
    }

    static CellStructuralConfiguration OuterHairCellConfig(float tonotopic_u = 0.5f) {
        CellStructuralConfiguration cfg;
        cfg.cell_type = "OuterHairCell";
        cfg.height = 25.0f + 45.0f * (1.0f - tonotopic_u); // High gradient along tonotopic cochlear axis
        cfg.diameter = 9.0f;
        cfg.restPotential = -60.0f;
        cfg.membraneCapacitance_pF = 14.0f;
        cfg.defaultHairCount = 36;
        cfg.hasElectromotility = true;
        return cfg;
    }

    static CellStructuralConfiguration VestibularHairCellConfig(bool is_type_I = true) {
        CellStructuralConfiguration cfg;
        cfg.cell_type = is_type_I ? "VestibularTypeI" : "VestibularTypeII";
        cfg.height = is_type_I ? 30.0f : 28.0f;
        cfg.diameter = is_type_I ? 14.0f : 10.0f;
        cfg.restPotential = -60.0f;
        cfg.membraneCapacitance_pF = 12.0f;
        cfg.defaultHairCount = 40;
        cfg.hasElectromotility = false;
        return cfg;
    }
};
