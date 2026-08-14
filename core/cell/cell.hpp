#pragma once
#include <vector>
#include <memory>
#include <string>
#include <iostream>
#include <algorithm>

#include "geometry/uv_coords.hpp"
#include "fluid/fluid.hpp"
#include "cell/structure/cell_structural_component.hpp"
#include "cell/structure/cell_structural_configuration.hpp"
#include "cell/structure/apical_surface/cell_apical_surface.hpp"
#include "cell/structure/apical_surface/smooth_apical_surface.hpp"
#include "cell/structure/lateral_surface/cell_lateral_surface.hpp"
#include "cell/structure/basolateral_base/cell_basolateral_surface.hpp"
#include "cell/membrane/cell_membrane.hpp"
#include "cell/nucleus/cell_nucleus.hpp"
#include "cell/voltage/voltage_travel.hpp"
#include "nerve/nerve_connection.hpp"
#include "chemistry/molecule/molecule.hpp"
#include "chemistry/protein/protein.hpp"

/**
 * @brief Modular Sensory and Epithelial Cell composed of polymorphic surfaces,
 * nuclear genetic machinery, ribosomal translation, and mitochondrial bioenergetics.
 */
class Cell {
private:
    std::string name_{"Modular Cell"};
    UVPoint position_{0.0f, 0.0f}; // Normalized position on the sensory organ [0.0, 1.0]
    CellStructuralConfiguration config_{};
    CellMembrane membrane_{};
    CellNucleus nucleus_{};
    VoltageTravel voltage_travel_{};

    // Cellular Bioenergetics & ATP Pool
    float cellular_atp_pool_uM_{3000.0f}; // 3.0 mM physiological ATP pool
    float atp_consumption_rate_uM_s_{0.0f};
    float glucose_level_uM_{5000.0f};     // 5.0 mM physiological glucose
    float oxygen_level_uM_{200.0f};       // 200 uM tissue oxygen

    // Polymorphic collection of cellular surfaces
    std::vector<std::shared_ptr<CellStructuralComponent>> surfaces_{};

    // Attached neural connection (Type-I, Type-II, Calyx, Efferent, Uninnervated)
    std::shared_ptr<NerveConnection> nerve_connection_{std::make_shared<UninnervatedConnection>()};

    // Primary basolateral active zone for synaptic coupling
    std::shared_ptr<CellBasolateralSurface> primary_basal_surface_{nullptr};

    // Diagnostics
    float last_k_current_pA_{0.0f};
    float last_apical_potential_mV_{-60.0f};
    float last_basal_potential_mV_{-60.0f};

public:
    Cell() {
        config_ = CellStructuralConfiguration::InnerHairCellConfig(0.5f);
        membrane_ = CellMembrane(-60.0f, 10.0f, 500.0f);
        primary_basal_surface_ = std::make_shared<CellBasolateralSurface>(
            CellBasolateralSurface::BasalSpecialization::RibbonSynapseActiveZone,
            "Primary Basal Synaptic Surface"
        );
        surfaces_.push_back(primary_basal_surface_);
    }

    explicit Cell(const std::string& name, const UVPoint& pos = UVPoint(0.0f, 0.0f))
        : name_(name), position_(pos) {
        membrane_ = CellMembrane(-60.0f, 10.0f, 500.0f);
    }

    void setName(const std::string& name) { name_ = name; }
    const std::string& getName() const { return name_; }

    void setPosition(float u, float v) { position_ = UVPoint(u, v); }
    const UVPoint& getPosition() const { return position_; }

    void setConfiguration(const CellStructuralConfiguration& config) {
        config_ = config;
        float rest = (config.cell_type == "OuterHairCell") ? -70.0f : -60.0f;
        membrane_.setPotential(rest);
    }
    const CellStructuralConfiguration& getConfig() const { return config_; }

    // Surface Management
    void addSurface(std::shared_ptr<CellStructuralComponent> surface) {
        if (!surface) return;
        surfaces_.push_back(surface);
        auto basal = std::dynamic_pointer_cast<CellBasolateralSurface>(surface);
        if (basal) {
            primary_basal_surface_ = basal;
        }
    }

    void attach(std::shared_ptr<CellStructuralComponent> surface) {
        addSurface(surface);
    }

    void attach(const CellApicalSurface& apical_surface) {
        addSurface(std::make_shared<CellApicalSurface>(apical_surface));
    }

    void attach(const SteriociliaPatch& patch) {
        auto apical = getPrimaryApicalSurface();
        if (apical) {
            apical->attach(patch);
        } else {
            auto new_apical = std::make_shared<CellApicalSurface>("Apical Hair Surface");
            new_apical->attach(patch);
            addSurface(new_apical);
        }
    }

    const std::vector<std::shared_ptr<CellStructuralComponent>>& getSurfaces() const { return surfaces_; }
    size_t getSurfaceCount() const { return surfaces_.size(); }

    bool hasHairs() const {
        for (const auto& s : surfaces_) {
            if (s && s->hasHairs()) return true;
        }
        return false;
    }

    size_t getTotalHairCount() const {
        size_t total = 0;
        for (const auto& s : surfaces_) {
            if (s) total += s->getHairCount();
        }
        return total;
    }

    std::shared_ptr<CellApicalSurface> getPrimaryApicalSurface() const {
        for (const auto& s : surfaces_) {
            auto apical = std::dynamic_pointer_cast<CellApicalSurface>(s);
            if (apical) return apical;
        }
        return nullptr;
    }

    std::shared_ptr<CellBasolateralSurface> getPrimaryBasalSurface() const {
        if (primary_basal_surface_) return primary_basal_surface_;
        for (const auto& s : surfaces_) {
            auto basal = std::dynamic_pointer_cast<CellBasolateralSurface>(s);
            if (basal) return basal;
        }
        return nullptr;
    }

    // Nerve Attachment
    void setNerveConnection(std::shared_ptr<NerveConnection> nerve) {
        nerve_connection_ = nerve ? nerve : std::make_shared<UninnervatedConnection>();
    }

    std::shared_ptr<NerveConnection> getNerveConnection() const { return nerve_connection_; }

    // Core Membrane, Nucleus, and Bioenergetics
    CellMembrane& getMembrane() { return membrane_; }
    const CellMembrane& getMembrane() const { return membrane_; }
    CellNucleus& getNucleus() { return nucleus_; }
    const CellNucleus& getNucleus() const { return nucleus_; }

    float getATPPool_uM() const { return cellular_atp_pool_uM_; }
    void setATPPool_uM(float atp) { cellular_atp_pool_uM_ = atp; }

    /**
     * @brief Feeds nutrients and oxygen to mitochondria, generating ATP
     */
    float metabolizeNutrients(float glucose_intake_uM, float oxygen_uM = 200.0f) {
        glucose_level_uM_ = glucose_intake_uM;
        oxygen_level_uM_ = oxygen_uM;
        float generated_atp = nucleus_.respirateMitochondria(glucose_intake_uM, oxygen_uM);
        cellular_atp_pool_uM_ = std::min(5000.0f, cellular_atp_pool_uM_ + generated_atp);
        return generated_atp;
    }

    /**
     * @brief Expresses a gene (transcription + ribosomal translation), consuming ATP
     */
    std::vector<Protein> expressGene(const std::string& gene_symbol, float tf_stimulus = 1.0f) {
        return nucleus_.expressProtein(gene_symbol, cellular_atp_pool_uM_, tf_stimulus);
    }

    SynapticGap& getSynapticGap() {
        auto basal = getPrimaryBasalSurface();
        if (basal) return basal->getSynapticGap();
        static SynapticGap dummy_gap;
        return dummy_gap;
    }

    /**
     * @brief Deflect all ciliated surfaces on this cell by a mechanical displacement
     */
    void deflectStereocilia(float displacement) {
        for (auto& s : surfaces_) {
            if (s) s->deflect(displacement);
        }
    }

    void reset() {
        for (auto& s : surfaces_) {
            if (s) s->reset();
        }
        membrane_.resetPotential();
        nucleus_.reset();
        cellular_atp_pool_uM_ = 3000.0f;
        last_k_current_pA_ = 0.0f;
        last_apical_potential_mV_ = membrane_.getRestingPotential();
        last_basal_potential_mV_ = membrane_.getRestingPotential();
        if (nerve_connection_) nerve_connection_->reset();
    }

    /**
     * @brief Performs full biophysical transduction cascade with ATP consumption for ion pumps
     */
    void stepTransduction(const Endolymph& endolymph) {
        // 1. Sum transduction conductance across all surfaces
        float total_conductance_nS = 0.0f;
        for (const auto& s : surfaces_) {
            if (s) total_conductance_nS += s->computeConductance_nS();
        }

        // 2. Apical membrane potential computed via parallel-conductance circuit
        last_apical_potential_mV_ = voltage_travel_.computeApicalPotential_mV(
            total_conductance_nS,
            endolymph.getElectricalPotential()
        );
        membrane_.setPotential(last_apical_potential_mV_);

        // Inward K+ current
        float driving_force_mV = endolymph.computeDrivingForceK(last_apical_potential_mV_);
        last_k_current_pA_ = total_conductance_nS * driving_force_mV;

        // 3. Basolateral potential via electrotonic propagation
        last_basal_potential_mV_ = voltage_travel_.propagateToBasolateral(
            last_apical_potential_mV_,
            membrane_.getRestingPotential()
        );

        // 4. Update basolateral synaptic surfaces
        auto basal = getPrimaryBasalSurface();
        if (basal) {
            basal->updateBasalPotential(last_basal_potential_mV_);
        }

        // 5. Update lateral electromotile surfaces (if prestin present)
        for (auto& s : surfaces_) {
            auto lateral = std::dynamic_pointer_cast<CellLateralSurface>(s);
            if (lateral) {
                lateral->updateElectromotility(last_apical_potential_mV_);
            }
        }

        // 6. Basal ATP consumption by Na+/K+ ATPase and Ca2+ PMCA ion pumps
        float pump_atp_cost = 10.0f + (std::abs(last_k_current_pA_) * 0.02f);
        cellular_atp_pool_uM_ = std::max(0.0f, cellular_atp_pool_uM_ - pump_atp_cost);

        // 7. Mitochondrial calcium buffering during depolarization
        if (basal && basal->getLastCaCurrent_pA() > 20.0f) {
            for (auto& mito : nucleus_.getMitochondriaNetwork()) {
                mito.bufferCalcium(basal->getLastCaCurrent_pA() * 0.05f);
            }
        }
    }

    /**
     * @brief Steps neural transmission to the attached nerve connection
     */
    bool stepNerveTransmission() {
        if (!nerve_connection_) return false;
        auto basal = getPrimaryBasalSurface();
        if (!basal) return false;
        return nerve_connection_->stepTransmission(basal->getSynapticGap());
    }

    // Diagnostics
    float getLastKCurrent_pA() const { return last_k_current_pA_; }
    float getLastApicalPotential_mV() const { return last_apical_potential_mV_; }
    float getLastBasalPotential_mV() const { return last_basal_potential_mV_; }
    float getLastCaCurrent_pA() const {
        auto basal = getPrimaryBasalSurface();
        return basal ? basal->getLastCaCurrent_pA() : 0.0f;
    }
    float getLastGlutamateReleased_uM() const {
        auto basal = getPrimaryBasalSurface();
        return basal ? basal->getLastGlutamateReleased_uM() : 0.0f;
    }
};