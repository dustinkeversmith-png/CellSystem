#pragma once
#include <string>
#include <algorithm>
#include <cmath>
#include <iostream>
#include "chemistry/molecule/molecule.hpp"

/**
 * @brief Protein macromolecule representing enzymes, structural filaments, and molecular motors.
 * Models Michaelis-Menten catalytic kinetics, phosphorylation state, and cellular targeting.
 */
struct Protein {
    std::string name{"Generic Protein"};
    std::string gene_symbol{"GENE1"};
    int amino_acid_count{400};
    float molecular_weight_kda{45.0f};  // kDa (kiloDaltons)
    float catalytic_rate_kcat_s{100.0f};// Turnovers per second (s^-1)
    float michaelis_constant_km_uM{50.0f};// Substrate affinity Km (uM)
    float activity_fraction{1.0f};      // Normalized activity [0.0, 1.0]
    bool is_phosphorylated{false};
    std::string localization{"Cytosol"};// "Mitochondria", "ApicalSurface", "BasolateralZone", "LateralWall", "Nucleus"

    Protein() = default;
    Protein(const std::string& prot_name, const std::string& gene, int aa_len, float kda, float kcat, float km, const std::string& loc = "Cytosol")
        : name(prot_name), gene_symbol(gene), amino_acid_count(aa_len), molecular_weight_kda(kda),
          catalytic_rate_kcat_s(kcat), michaelis_constant_km_uM(km), localization(loc) {}

    /**
     * @brief Computes enzymatic velocity via Michaelis-Menten equation:
     * v = (k_cat * [E] * [S]) / (Km + [S])
     */
    float computeReactionRate_uM_s(float enzyme_concentration_uM, float substrate_concentration_uM) const {
        if (substrate_concentration_uM <= 0.001f || enzyme_concentration_uM <= 0.001f) return 0.0f;
        float v_max = catalytic_rate_kcat_s * enzyme_concentration_uM * activity_fraction;
        return (v_max * substrate_concentration_uM) / (michaelis_constant_km_uM + substrate_concentration_uM);
    }

    void setPhosphorylated(bool state) {
        is_phosphorylated = state;
        activity_fraction = state ? 1.2f : 1.0f; // Phosphorylation modulates activity
    }

    // Factory functions for core cellular and sensory machinery
    static Protein ATPSynthase() {
        return Protein("ATP Synthase (Complex V)", "ATP5F1A", 550, 550.0f, 400.0f, 30.0f, "Mitochondria_Crista");
    }

    static Protein NADHDehydrogenase() {
        return Protein("NADH Dehydrogenase (Complex I)", "NDUFS1", 700, 1000.0f, 200.0f, 25.0f, "Mitochondria_Crista");
    }

    static Protein CytochromeCOxidase() {
        return Protein("Cytochrome c Oxidase (Complex IV)", "COX1", 510, 200.0f, 350.0f, 15.0f, "Mitochondria_Crista");
    }

    static Protein Prestin() {
        return Protein("Prestin Electromotile Motor", "SLC26A5", 744, 81.4f, 50000.0f, 80.0f, "LateralWall");
    }

    static Protein Otoferlin() {
        return Protein("Otoferlin Calcium Sensor", "OTOF", 1997, 227.0f, 1200.0f, 5.0f, "BasolateralZone");
    }

    static Protein ActinFilament() {
        return Protein("Beta/Gamma Actin Filament", "ACTB", 375, 42.0f, 0.0f, 0.0f, "ApicalSurface_Stereocilia");
    }

    static Protein RNAPolymeraseII() {
        return Protein("RNA Polymerase II", "POLR2A", 1970, 220.0f, 50.0f, 10.0f, "Nucleus");
    }

    static Protein Atoh1_Factor() {
        return Protein("Atoh1 Proneural Transcription Factor", "ATOH1", 354, 38.0f, 10.0f, 2.0f, "Nucleus");
    }
};