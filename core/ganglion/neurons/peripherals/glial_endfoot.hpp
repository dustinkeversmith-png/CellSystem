#pragma once
#include "peripheral_base.hpp"
#include <string>

/**
 * @brief Astrocyte Perivascular End-Foot contacting blood-brain barrier (BBB) capillaries
 * and ensheathing tripartite synapses to buffer potassium [K+]o and take up glutamate (GLT-1).
 */
class GlialEndfoot : public PeripheralProcessBase {
private:
    std::string target_structure_{"Cerebral Capillary"};
    float potassium_buffered_mM_{0.0f};
    float glutamate_cleared_uM_{0.0f};
    bool contacting_blood_vessel_{true};

public:
    GlialEndfoot() : PeripheralProcessBase("Astrocyte Perivascular End-Foot", 80.0f, 4.0f) {}
    explicit GlialEndfoot(const std::string& name, bool is_vessel = true)
        : PeripheralProcessBase(name, 80.0f, 4.0f), contacting_blood_vessel_(is_vessel) {}

    GlialEndfoot(const std::string& name, const std::string& target, float length_um = 80.0f, float diameter_um = 4.0f)
        : PeripheralProcessBase(name, length_um, diameter_um), target_structure_(target), contacting_blood_vessel_(true) {}

    /**
     * @brief Spatial K+ buffering: Astrocytes uptake high extracellular K+ during neuronal firing
     */
    void bufferExtracellularPotassium(float extracellular_k_mM) {
        if (extracellular_k_mM > 3.0f) { // Normal baseline [K+]o ~ 3 mM
            float excess = extracellular_k_mM - 3.0f;
            potassium_buffered_mM_ += excess * 0.8f;
        }
    }

    /**
     * @brief Clear glutamate from the tripartite synaptic cleft via EAAT2 / GLT-1 transporters
     */
    void uptakeGlutamate(float cleft_glutamate_uM) {
        glutamate_cleared_uM_ += cleft_glutamate_uM * 0.9f;
    }

    void reset() override {
        PeripheralProcessBase::reset();
        potassium_buffered_mM_ = 0.0f;
        glutamate_cleared_uM_ = 0.0f;
    }

    float getPotassiumBuffered() const { return potassium_buffered_mM_; }
    float getGlutamateCleared() const { return glutamate_cleared_uM_; }
    bool isContactingBloodVessel() const { return contacting_blood_vessel_; }
    const std::string& getTargetStructure() const { return target_structure_; }
};
