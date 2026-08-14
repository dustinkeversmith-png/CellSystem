#pragma once
#include <string>
#include <unordered_map>
#include <vector>
#include <iostream>
#include "chemistry/element/element.hpp"

/**
 * @brief Chemical Molecule composed of elements, tracking molecular weight, Gibbs energy, and concentration.
 */
struct Molecule {
    std::string name{"Generic Molecule"};
    std::string formula{"H2O"};
    float molar_mass_g_mol{18.015f};
    float gibbs_free_energy_kj_mol{0.0f}; // Standard free energy / hydrolysis potential
    float concentration_uM{0.0f};          // Micromolar concentration
    int net_charge{0};

    Molecule() = default;
    Molecule(const std::string& mol_name, const std::string& mol_formula, float mass, float gibbs, float conc_uM = 0.0f, int charge = 0)
        : name(mol_name), formula(mol_formula), molar_mass_g_mol(mass),
          gibbs_free_energy_kj_mol(gibbs), concentration_uM(conc_uM), net_charge(charge) {}

    // Factory functions for core metabolites and neurotransmitters
    static Molecule Water(float conc_uM = 55500000.0f) {
        return Molecule("Water", "H2O", 18.015f, -237.1f, conc_uM, 0);
    }

    static Molecule Oxygen(float conc_uM = 200.0f) {
        return Molecule("Oxygen", "O2", 31.998f, 0.0f, conc_uM, 0);
    }

    static Molecule CarbonDioxide(float conc_uM = 1200.0f) {
        return Molecule("Carbon Dioxide", "CO2", 44.01f, -394.4f, conc_uM, 0);
    }

    static Molecule Glucose(float conc_uM = 5000.0f) { // 5.0 mM physiological glucose
        return Molecule("Glucose", "C6H12O6", 180.156f, -2870.0f, conc_uM, 0);
    }

    static Molecule Pyruvate(float conc_uM = 100.0f) {
        return Molecule("Pyruvate", "C3H4O3", 88.06f, -472.3f, conc_uM, -1);
    }

    static Molecule ATP(float conc_uM = 3000.0f) { // ~3.0 mM cellular ATP pool
        return Molecule("Adenosine Triphosphate (ATP)", "C10H16N5O13P3", 507.18f, -30.5f, conc_uM, -4);
    }

    static Molecule ADP(float conc_uM = 300.0f) { // ~0.3 mM ADP
        return Molecule("Adenosine Diphosphate (ADP)", "C10H15N5O10P2", 427.20f, 0.0f, conc_uM, -3);
    }

    static Molecule AMP(float conc_uM = 30.0f) {
        return Molecule("Adenosine Monophosphate (AMP)", "C10H14N5O7P", 347.22f, 0.0f, conc_uM, -2);
    }

    static Molecule Phosphate(float conc_uM = 1000.0f) {
        return Molecule("Inorganic Phosphate (Pi)", "HPO4", 95.98f, 0.0f, conc_uM, -2);
    }

    static Molecule NADH(float conc_uM = 100.0f) {
        return Molecule("NADH (Reduced Nicotinamide)", "C21H27N7O14P2", 663.43f, -220.0f, conc_uM, -2);
    }

    static Molecule NAD_plus(float conc_uM = 500.0f) {
        return Molecule("NAD+ (Oxidized Nicotinamide)", "C21H26N7O14P2", 662.42f, 0.0f, conc_uM, -1);
    }

    static Molecule FADH2(float conc_uM = 50.0f) {
        return Molecule("FADH2 (Reduced Flavoprotein)", "C27H33N9O15P2", 785.55f, -160.0f, conc_uM, 0);
    }

    static Molecule FAD(float conc_uM = 200.0f) {
        return Molecule("FAD (Oxidized Flavoprotein)", "C27H31N9O15P2", 783.53f, 0.0f, conc_uM, 0);
    }

    static Molecule Glutamate(float conc_uM = 10.0f) {
        return Molecule("L-Glutamate (Neurotransmitter)", "C5H9NO4", 147.13f, -12.0f, conc_uM, -1);
    }

    static Molecule Acetylcholine(float conc_uM = 5.0f) {
        return Molecule("Acetylcholine", "C7H16NO2", 146.21f, -15.0f, conc_uM, 1);
    }
};