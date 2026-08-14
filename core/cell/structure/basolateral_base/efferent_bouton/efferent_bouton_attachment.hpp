#pragma once
#include "cell/structure/cell_structural_component.hpp"
#include <cmath>
#include <algorithm>

/**
 * @brief Olivocochlear Efferent Bouton Synaptic Attachment.
 * Delivers acetylcholine (ACh) to alpha9/alpha10 nAChRs coupled to SK2 K+ channels,
 * hyperpolarizing hair cells for central auditory gain control.
 */
class EfferentBoutonAttachment : public CellStructuralComponent {
private:
    float ach_sensitivity_{1.5f};
    float hyperpolarization_conductance_nS_{4.0f};
    float last_hyperpolarization_mV_{0.0f};

public:
    EfferentBoutonAttachment(const std::string& name = "Efferent Synaptic Bouton")
        : CellStructuralComponent(name, UVBounds(0.0f, 0.0f, 1.0f, 1.0f), "secondary_synaptic") {
        attributes_.setCategory("efferent_bouton");
        attributes_.addTag("cholinergic_inhibitory");
    }

    void receiveEfferentDrive(float efferent_ach_uM) {
        last_hyperpolarization_mV_ = -10.0f * (efferent_ach_uM / (20.0f + efferent_ach_uM));
    }

    void reset() override {
        last_hyperpolarization_mV_ = 0.0f;
    }

    float getHyperpolarization() const { return last_hyperpolarization_mV_; }
};
