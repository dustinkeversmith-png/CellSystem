#pragma once
#include "duct_base.hpp"

/**
 * @brief Ductus Endolymphaticus (Endolymphatic Duct):
 * Originates from the utriculosaccular duct and terminates in the Endolymphatic Sac.
 * Mediates fluid drainage and resorption.
 */
class EndolymphaticDuct : public DuctBase {
public:
    EndolymphaticDuct() : DuctBase("Ductus Endolymphaticus", 8.0f, 0.12f) {}

    void drainExcessFluid(float excess_volume_mm3) {
        float drain_rate = excess_volume_mm3 * 0.2f;
        setFlow(drain_rate);
    }
};
