#pragma once
#include "duct_base.hpp"

/**
 * @brief Ductus Reuniens (Canalis Reuniens of Hensen):
 * Slender micro-conduit connecting the lower saccule to the cochlear duct (scala media).
 * Allows endolymph exchange between the vestibular system and auditory organ.
 */
class DuctusReuniens : public DuctBase {
public:
    DuctusReuniens() : DuctBase("Ductus Reuniens", 1.2f, 0.08f) {}

    /**
     * @brief Regulates fluid continuity between Saccule and Cochlear Duct
     */
    void equilibratePressure(float saccule_pressure, float cochlear_pressure) {
        float delta_P = saccule_pressure - cochlear_pressure;
        float flow = delta_P * 0.05f;
        setFlow(flow);
    }
};
