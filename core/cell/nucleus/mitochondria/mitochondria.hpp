#pragma once
#include <string>
#include <unordered_map>
#include <vector>
#include <cmath>
#include <algorithm>
#include <iostream>
#include "chemistry/molecule/molecule.hpp"
#include "chemistry/protein/protein.hpp"

/**
 * @brief Inner Mitochondrial Space & Matrix maintaining electrochemical proton gradient (Delta Psi_m).
 */
struct MembraneSpace {
    float proton_gradient_delta_pH{0.8f};    // pH difference across inner membrane (~0.5 to 1.0)
    float membrane_potential_mV{-160.0f};     // Inner membrane electrical potential (-150 to -180 mV)
    float surface_area_um2{12.5f};            // High cristae surface area
    float proton_concentration_norm{1.0f};   // Normalized proton reservoir

    /**
     * @brief Computes total Proton Motive Force (PMF) in mV:
     * PMF = Delta_Psi - (2.303 * RT / F) * Delta_pH ≈ Delta_Psi - 60 * Delta_pH ≈ -210 mV
     */
    float computeProtonMotiveForce_mV() const {
        return membrane_potential_mV - (60.0f * proton_gradient_delta_pH);
    }

    void pumpProtons(float proton_flux) {
        proton_concentration_norm += proton_flux * 0.05f;
        // Pumping charges the negative matrix and builds proton gradient
        membrane_potential_mV = std::clamp(-160.0f - (proton_concentration_norm - 1.0f) * 20.0f, -220.0f, -80.0f);
        proton_gradient_delta_pH = std::clamp(0.8f + (proton_concentration_norm - 1.0f) * 0.2f, 0.2f, 1.4f);
    }

    void dischargeProtonsForATP(float protons_consumed) {
        proton_concentration_norm = std::max(0.1f, proton_concentration_norm - protons_consumed * 0.04f);
        membrane_potential_mV = std::clamp(-160.0f - (proton_concentration_norm - 1.0f) * 20.0f, -220.0f, -80.0f);
        proton_gradient_delta_pH = std::clamp(0.8f + (proton_concentration_norm - 1.0f) * 0.2f, 0.2f, 1.4f);
    }

    void reset() {
        proton_gradient_delta_pH = 0.8f;
        membrane_potential_mV = -160.0f;
        proton_concentration_norm = 1.0f;
    }
};

/**
 * @brief Mitochondrial Crista containing studded respiratory chain enzyme complexes (I–V).
 */
struct Crista {
    std::unordered_map<std::string, Protein> studded_proteins{};
    float surface_area_um2{10.0f};

    Crista() {
        studded_proteins["Complex_I"]   = Protein::NADHDehydrogenase();
        studded_proteins["Complex_IV"]  = Protein::CytochromeCOxidase();
        studded_proteins["Complex_V"]   = Protein::ATPSynthase();
    }

    /**
     * @brief Electron Transport Chain (ETC): Oxidizes reducing equivalents (NADH, FADH2)
     * transferring electrons through Complexes I-IV to reduce O2 into H2O, pumping protons into IMS.
     * @param nadh_moles NADH reducing equivalents (e.g. 10 NADH per glucose)
     * @param fadh2_moles FADH2 reducing equivalents (e.g. 2 FADH2 per glucose)
     * @param oxygen_uM Available oxygen concentration
     * @return Proton pumping potential flux
     */
    float electron_transport_chain(float nadh_moles, float fadh2_moles, float oxygen_uM) {
        if (oxygen_uM <= 5.0f) {
            // Hypoxia / Anoxia limits electron transport
            float hypoxia_factor = oxygen_uM / 5.0f;
            nadh_moles *= hypoxia_factor;
            fadh2_moles *= hypoxia_factor;
        }

        // Complex I pumps 4 H+ per NADH, Complex III pumps 4 H+, Complex IV pumps 2 H+ (Total 10 H+ per NADH)
        // Complex II + III + IV pump 6 H+ per FADH2
        float total_proton_flux = (nadh_moles * 10.0f) + (fadh2_moles * 6.0f);
        return total_proton_flux;
    }

    /**
     * @brief Complex V (FoF1 ATP Synthase): Uses the electrochemical proton motive force
     * to synthesize ATP from ADP + Pi (~3.3 protons per ATP).
     * @param ims Inner membrane space with proton gradient
     * @param adp_available Available ADP substrate
     * @return Generated ATP molecules
     */
    float atp_synthesis(MembraneSpace& ims, float adp_available) {
        float pmf = std::abs(ims.computeProtonMotiveForce_mV());
        if (pmf < 100.0f || adp_available <= 0.0f) return 0.0f;

        // Efficiency factor: ~28-30 ATP generated per glucose oxidation
        // Oxidation of 10 NADH (10 * 2.5 = 25 ATP) + 2 FADH2 (2 * 1.5 = 3 ATP) + Substrate phosphorylation (2 ATP) = 30 ATP
        float efficiency = std::clamp((pmf - 100.0f) / 100.0f, 0.0f, 1.0f);
        float atp_generated = std::min(adp_available, 28.0f * efficiency);

        ims.dischargeProtonsForATP(atp_generated * 0.1f);
        return atp_generated;
    }
};

/**
 * @brief Mitochondria: Cellular powerhouse governing cellular respiration, ATP generation,
 * calcium buffering, ROS signaling, and apoptosis regulation.
 */
class Mitochondria {
private:
    std::string name_{"Mitochondrion"};
    float size_um_{1.2f};
    float health_fraction_{1.0f};       // [0.0, 1.0] (declines under oxidative stress / calcium overload)
    float calcium_buffered_uM_{0.0f};   // Ca2+ sequestered in matrix
    float ros_level_{0.05f};            // Reactive Oxygen Species level
    MembraneSpace inner_membrane_space_{};
    Crista crista_{};

    // Tracking
    float total_atp_produced_uM_{0.0f};
    float current_atp_production_rate_uM_s_{0.0f};

public:
    Mitochondria() = default;
    explicit Mitochondria(const std::string& name, float size = 1.2f)
        : name_(name), size_um_(size) {}

    /**
     * @brief Complete Cellular Respiration cycle:
     * 1. Glycolysis & Krebs Cycle: Glucose -> 10 NADH + 2 FADH2 + 2 ATP (substrate level)
     * 2. Electron Transport Chain: Oxidizes NADH/FADH2 -> Pumps protons into Inner Membrane Space
     * 3. ATP Synthase: Uses Proton Motive Force to synthesize ~28 ATP per glucose molecule.
     * @param glucose_intake_uM Available glucose
     * @param oxygen_uM Available oxygen (O2)
     * @return Generated ATP concentration (uM)
     */
    float respirate(float glucose_intake_uM, float oxygen_uM = 200.0f) {
        if (glucose_intake_uM <= 0.001f || health_fraction_ <= 0.05f) {
            current_atp_production_rate_uM_s_ = 0.0f;
            return 0.0f;
        }

        // 1 Glucose yields: 10 NADH equivalents and 2 FADH2 equivalents
        float glucose_used = std::min(glucose_intake_uM, 50.0f * health_fraction_);
        float nadh_produced = glucose_used * 10.0f;
        float fadh2_produced = glucose_used * 2.0f;

        // 1. Electron Transport Chain
        float proton_flux = crista_.electron_transport_chain(nadh_produced, fadh2_produced, oxygen_uM);
        inner_membrane_space_.pumpProtons(proton_flux * 0.02f);

        // 2. Oxidative Phosphorylation via ATP Synthase
        float atp_from_oxphos = crista_.atp_synthesis(inner_membrane_space_, glucose_used * 28.0f);
        float substrate_level_atp = glucose_used * 2.0f; // Glycolysis + Krebs substrate ATP

        float total_atp = (atp_from_oxphos + substrate_level_atp) * health_fraction_;
        current_atp_production_rate_uM_s_ = total_atp;
        total_atp_produced_uM_ += total_atp;

        // Basal ROS generation
        ros_level_ = std::clamp(ros_level_ + 0.01f * (total_atp / 500.0f), 0.01f, 1.0f);

        return total_atp;
    }

    /**
     * @brief Buffer cytosolic calcium (Ca2+) to protect cell from excitotoxicity
     */
    void bufferCalcium(float cytosolic_ca_uM) {
        if (cytosolic_ca_uM > 1.0f) {
            float uptake = (cytosolic_ca_uM - 1.0f) * 0.3f;
            calcium_buffered_uM_ += uptake;
            if (calcium_buffered_uM_ > 200.0f) {
                // Calcium overload reduces health
                health_fraction_ = std::max(0.2f, health_fraction_ - 0.05f);
            }
        }
    }

    void reset() {
        inner_membrane_space_.reset();
        health_fraction_ = 1.0f;
        calcium_buffered_uM_ = 0.0f;
        ros_level_ = 0.05f;
        total_atp_produced_uM_ = 0.0f;
        current_atp_production_rate_uM_s_ = 0.0f;
    }

    const std::string& getName() const { return name_; }
    float getHealth() const { return health_fraction_; }
    float getProtonMotiveForce() const { return inner_membrane_space_.computeProtonMotiveForce_mV(); }
    float getMembranePotential() const { return inner_membrane_space_.membrane_potential_mV; }
    float getCurrentATPProductionRate() const { return current_atp_production_rate_uM_s_; }
    float getTotalATPProduced() const { return total_atp_produced_uM_; }
    float getBufferedCalcium() const { return calcium_buffered_uM_; }
    float getROSLevel() const { return ros_level_; }
    MembraneSpace& getMembraneSpace() { return inner_membrane_space_; }
    Crista& getCrista() { return crista_; }
};
