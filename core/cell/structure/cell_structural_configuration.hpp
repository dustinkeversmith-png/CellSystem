#pragma once
#include "geometry/uv_coords.hpp"
#include <string>

/**
 * @brief Structural configuration parameters for cell construction
 */
struct CellStructuralConfiguration {
    std::string cell_type{"InnerHairCell"};
    float height{1.0f};
    float diameter{1.0f};
    float cuticular_plate_stiffness{1.0f};
    int cilia_count{60};
    
    UVBounds apical_bounds{0.0f, 0.0f, 1.0f, 1.0f};
    UVBounds basolateral_bounds{0.0f, 0.0f, 1.0f, 1.0f};

    static CellStructuralConfiguration InnerHairCellConfig(float tonotopic_u = 0.5f) {
        CellStructuralConfiguration cfg;
        cfg.cell_type = "InnerHairCell";
        cfg.height = 0.8f + 0.4f * tonotopic_u;
        cfg.diameter = 0.9f;
        cfg.cilia_count = 50;
        cfg.cuticular_plate_stiffness = 1.2f - 0.4f * tonotopic_u;
        return cfg;
    }

    static CellStructuralConfiguration OuterHairCellConfig(float tonotopic_u = 0.5f) {
        CellStructuralConfiguration cfg;
        cfg.cell_type = "OuterHairCell";
        cfg.height = 0.5f + 0.6f * tonotopic_u;
        cfg.diameter = 0.7f;
        cfg.cilia_count = 100;
        cfg.cuticular_plate_stiffness = 1.0f - 0.3f * tonotopic_u;
        return cfg;
    }
};
