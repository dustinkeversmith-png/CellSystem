#pragma once
#include "sac_base.hpp"
#include "macula.hpp"

/**
 * @brief Utricle (Utriculus):
 * Large vestibular sac situated in the posterosuperior part of the vestibule.
 * Receives all three semicircular ducts (via the 3 ampullae and common crus).
 * Houses the Macula Utriculi in the horizontal plane for sensing horizontal acceleration and static tilt.
 */
class Utricle : public SacBase {
private:
    Macula macula_{"Macula Utriculi", Vector3(0.0f, 0.0f, 1.0f), 8}; // Horizontal plane (normal = Z)

public:
    Utricle() : SacBase("Utricle (Utriculus)", 14.0f) {}

    /**
     * @brief Process horizontal linear acceleration and head tilt
     */
    void processMotion(const Vector3& linear_acceleration_mps2, const Vector3& gravity_mps2 = Vector3(0.0f, 0.0f, -9.81f)) {
        macula_.processAcceleration(linear_acceleration_mps2, endolymph_, gravity_mps2);
    }

    void reset() {
        macula_.reset();
    }

    Macula& getMacula() { return macula_; }
    const Macula& getMacula() const { return macula_; }
};
