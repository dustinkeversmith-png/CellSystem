#pragma once
#include "sac_base.hpp"
#include "macula.hpp"

/**
 * @brief Saccule (Sacculus):
 * Smaller vestibular sac situated in the anteroinferior part of the vestibule.
 * Houses the Macula Sacculi in the vertical plane for sensing vertical acceleration (up/down) and gravity.
 * Connects to the cochlear duct via Ductus Reuniens.
 */
class Saccule : public SacBase {
private:
    Macula macula_{"Macula Sacculi", Vector3(1.0f, 0.0f, 0.0f), 8}; // Vertical plane (normal = X)

public:
    Saccule() : SacBase("Saccule (Sacculus)", 8.0f) {}

    /**
     * @brief Process vertical linear acceleration and gravity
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
