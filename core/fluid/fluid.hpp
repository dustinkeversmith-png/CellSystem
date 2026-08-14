#pragma once
#include <string>
#include <cmath>
#include <iostream>
#include "../geometry/uv_coords.hpp"

/**
 * @brief Ionic composition of the labyrinthine fluids (in mM)
 */
struct IonProfile {
    float potassium_mM{154.0f}; // K+
    float sodium_mM{0.91f};     // Na+
    float calcium_mM{0.02f};    // Ca2+
    float chloride_mM{130.0f};  // Cl-

    static IonProfile EndolymphProfile() {
        // High K+, Low Na+ (secreted by stria vascularis)
        IonProfile p;
        p.potassium_mM = 154.0f;
        p.sodium_mM = 0.91f;
        p.calcium_mM = 0.02f;
        p.chloride_mM = 130.0f;
        return p;
    }

    static IonProfile PerilymphProfile() {
        // High Na+, Low K+ (typical extracellular / CSF-like)
        IonProfile p;
        p.potassium_mM = 5.0f;
        p.sodium_mM = 140.0f;
        p.calcium_mM = 1.2f;
        p.chloride_mM = 120.0f;
        return p;
    }
};

/**
 * @brief Base fluid class with electrochemical and mechanical properties
 */
class Fluid {
protected:
    std::string name_{"Generic Fluid"};
    IonProfile ions_{};
    float electrical_potential_mV_{0.0f}; // Relative to standard ground (perilymph = 0mV)
    float current_flow_velocity_{0.0f};   // mm/s
    float pressure_amplitude_{0.0f};      // Pa

public:
    Fluid() = default;
    Fluid(const std::string& name, const IonProfile& ions, float potential_mV)
        : name_(name), ions_(ions), electrical_potential_mV_(potential_mV) {}
    virtual ~Fluid() = default;

    const std::string& getName() const { return name_; }
    const IonProfile& getIons() const { return ions_; }
    float getElectricalPotential() const { return electrical_potential_mV_; }
    float getFlowVelocity() const { return current_flow_velocity_; }
    float getPressureAmplitude() const { return pressure_amplitude_; }

    void setFlow(float velocity, float pressure) {
        current_flow_velocity_ = velocity;
        pressure_amplitude_ = pressure;
    }

    /**
     * @brief Computes the Nernst equilibrium potential (in mV) for an ion species
     * E = (RT / zF) * ln([Ion]_out / [Ion]_in) at 37 C (approx 26.7 * ln(ratio))
     */
    float computeNernstPotential(float inside_concentration, float outside_concentration, int valence = 1) const {
        if (inside_concentration <= 0.0f || outside_concentration <= 0.0f) return 0.0f;
        return (61.5f / static_cast<float>(valence)) * std::log10(outside_concentration / inside_concentration);
    }
};

/**
 * @brief Endolymph fluid specialized for cochlear duct & semicircular canals.
 * High endocochlear potential (~+80 mV to +100 mV).
 */
class Endolymph : public Fluid {
public:
    Endolymph() : Fluid("Endolymph", IonProfile::EndolymphProfile(), 80.0f) {}
    explicit Endolymph(float endocochlear_potential_mV)
        : Fluid("Endolymph", IonProfile::EndolymphProfile(), endocochlear_potential_mV) {}

    /**
     * @brief Effective driving force for K+ into hair cells
     * Hair cell resting potential is typically -45 mV, Endolymph is +80 mV
     * Net driving force is (+80 mV) - (-45 mV) = ~+125 mV driving K+ inward!
     */
    float computeDrivingForceK(float hair_cell_membrane_potential_mV) const {
        return electrical_potential_mV_ - hair_cell_membrane_potential_mV;
    }
};

/**
 * @brief Perilymph fluid filling the scala vestibuli and scala tympani.
 * Neutral electrical potential (~0 mV).
 */
class Perilymph : public Fluid {
public:
    Perilymph() : Fluid("Perilymph", IonProfile::PerilymphProfile(), 0.0f) {}

    /**
     * @brief Simulates acoustic ripple passing through perilymph from middle ear bones
     */
    void propagateAcousticWave(float frequency_hz, float amplitude_db) {
        float pascals = 0.00002f * std::pow(10.0f, amplitude_db / 20.0f);
        setFlow(pascals * 0.1f, pascals);
    }
};