#pragma once
#include "duct_base.hpp"

/**
 * @brief Common Crus (Crus Commune / Canalis Communis):
 * Merges the non-ampullated posterior and anterior semicircular ducts into the Utricle.
 */
class CommonCrus : public DuctBase {
public:
    CommonCrus() : DuctBase("Common Crus (Crus Commune)", 4.0f, 0.35f) {}

    /**
     * @brief Concurrently receives return endolymph flow from anterior and posterior ducts
     */
    void mergeReturnFlow(float anterior_flow_mm_s, float posterior_flow_mm_s) {
        float combined_flow = (anterior_flow_mm_s + posterior_flow_mm_s) * 0.5f;
        setFlow(combined_flow);
    }
};
