#pragma once
#include "sac_base.hpp"

/**
 * @brief Saccus Endolymphaticus (Endolymphatic Sac):
 * Blind pouch located within the dura mater of the posterior cranial fossa.
 * Regulates endolymph volume and hydrostatic pressure, performs immune defense and phagocytic clearance.
 */
class EndolymphaticSac : public SacBase {
private:
    float accumulated_debris_particles_{0.0f};
    float phagocytic_clearance_rate_{0.90f};

public:
    EndolymphaticSac() : SacBase("Endolymphatic Sac (Saccus Endolymphaticus)", 5.0f) {}

    void performPhagocytosis(float debris_influx) {
        accumulated_debris_particles_ += debris_influx;
        accumulated_debris_particles_ *= (1.0f - phagocytic_clearance_rate_);
    }

    float getDebrisLevel() const { return accumulated_debris_particles_; }
};
