#pragma once
#include "geometry/uv_coords.hpp"
#include <algorithm>

/**
 * @brief Tectorial Membrane: Gelatinous acellular matrix overlying the hair cell stereocilia bundles.
 * Coupled to outer hair cell stereocilia tips; converts vertical basilar membrane displacement into radial shear.
 */
class TectorialMembrane {
private:
    UVBounds bounds_{0.0f, 0.0f, 1.0f, 1.0f};
    float resting_height_gap_{0.15f}; // Gap distance to reticular lamina
    float viscoelastic_coupling_{1.2f};

public:
    TectorialMembrane() = default;

    /**
     * @brief Computes radial stereocilia shear displacement given vertical basilar membrane displacement
     */
    float computeShearDisplacement(float basilar_displacement) const {
        if (basilar_displacement <= 0.001f) return 0.0f;
        return std::clamp(basilar_displacement * viscoelastic_coupling_, 0.0f, 1.0f);
    }
};
