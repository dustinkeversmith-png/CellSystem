#pragma once
#include "organ/basilar_membrane.hpp"
#include "organ/tectorial_membrane.hpp"
#include "fluid/fluid.hpp"
#include "ganglion/spiral_ganglion.hpp"
#include <iostream>

/**
 * @brief Organ of Corti: The auditory sensory patch of the inner ear.
 * Integrates the Basilar Membrane, Hair Cells, Tectorial Membrane, and Synaptic Gap interfaces.
 */
class OrganOfCorti {
private:
    BasilarMembrane basilar_membrane_{};
    TectorialMembrane tectorial_membrane_{};
    
    Endolymph endolymph_{80.0f}; // Scala media endolymph (+80 mV)
    Perilymph perilymph_{};      // Scala tympani & vestibuli perilymph (0 mV)

public:
    OrganOfCorti() = default;

    /**
     * @brief Initialize the Organ of Corti with a specified number of tonotopic channels
     */
    void initialize(size_t channel_count = 10) {
        basilar_membrane_.initializeHairCells(channel_count, 3);
    }

    void reset() {
        for (auto& ihc : basilar_membrane_.getInnerHairCells()) {
            ihc.reset();
        }
        for (auto& ohc : basilar_membrane_.getOuterHairCells()) {
            ohc.reset();
        }
    }

    /**
     * @brief Simulates acoustic stimulus stimulation across the sensory patch
     */
    void processAcousticStimulus(float frequency_hz, float amplitude_db) {
        
        // 1. Perilymph wave
        perilymph_.propagateAcousticWave(frequency_hz, amplitude_db);
        float normalized_amp = std::clamp(amplitude_db / 100.0f, 0.0f, 1.0f);

        // 2. Basilar membrane bounce
        basilar_membrane_.Bounce(frequency_hz, normalized_amp);

        const auto& displacements = basilar_membrane_.getDisplacementProfile();
        auto& ihcs = basilar_membrane_.getInnerHairCells();
        auto& ohcs = basilar_membrane_.getOuterHairCells();

        // 3 & 4 & 5. Inner Hair Cells transduction
        for (size_t i = 0; i < ihcs.size(); ++i) {
            float disp = displacements[i];
            float shear = tectorial_membrane_.computeShearDisplacement(disp);
            ihcs[i].deflectStereocilia(shear);
            ihcs[i].stepTransduction(endolymph_);
        }

        // Outer Hair Cells transduction
        size_t n_ihc = ihcs.size();
        for (size_t i = 0; i < ohcs.size(); ++i) {
            size_t col = i % n_ihc;
            float disp = displacements[col];
            float shear = tectorial_membrane_.computeShearDisplacement(disp);
            ohcs[i].deflectStereocilia(shear);
            ohcs[i].stepTransduction(endolymph_);
        }
    }

    BasilarMembrane& getBasilarMembrane() { return basilar_membrane_; }
    const BasilarMembrane& getBasilarMembrane() const { return basilar_membrane_; }
    TectorialMembrane& getTectorialMembrane() { return tectorial_membrane_; }
    const TectorialMembrane& getTectorialMembrane() const { return tectorial_membrane_; }
    const Endolymph& getEndolymph() const { return endolymph_; }
    const Perilymph& getPerilymph() const { return perilymph_; }
};
