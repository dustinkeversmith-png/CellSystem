#pragma once
#include <vector>
#include <memory>
#include <string>
#include <iostream>
#include <algorithm>
#include <utility>
#include <unordered_map>

#include "geometry/uv_coords.hpp"
#include "math/uv_math.hpp"
#include "fluid/fluid.hpp"
#include "cell/structure/cell_structural_component.hpp"
#include "cell/structure/component_attributes.hpp"
#include "cell/structure/cell_structural_configuration.hpp"

#include "cell/structure/apical_surface/cell_apical_surface.hpp"
#include "cell/structure/lateral_surface/cell_lateral_surface.hpp"
#include "cell/structure/basolateral_base/cell_basolateral_surface.hpp"
#include "cell/membrane/cell_membrane.hpp"
#include "cell/nucleus/cell_nucleus.hpp"
#include "cell/voltage/voltage_travel.hpp"
#include "nerve/nerve_connection.hpp"
#include "chemistry/molecule/molecule.hpp"
#include "chemistry/protein/protein.hpp"

/**
 * @brief Modular Sensory and Epithelial Cell composed of a map of polymorphic surfaces,
 * nuclear genetic machinery, ribosomal translation, mitochondrial bioenergetics,
 * multiple nerve connections, and continuous UV-Z mechanosensory deflection / collision modeling.
 */
class Cell {
private:
    std::string name_{"Modular Cell"};
    UVPoint position_{0.0f, 0.0f}; // Normalized position on the sensory organ [0.0, 1.0]
    CellStructuralConfiguration config_{};
    CellMembrane membrane_{};
    CellNucleus nucleus_{};

    VoltageTravel voltage_travel_{};

    // Cellular Bioenergetics & Energy Storage
    float cellular_atp_pool_uM_{3000.0f};        // 3.0 mM physiological ATP pool
    float phosphocreatine_storage_uM_{10000.0f}; // 10.0 mM high-energy phosphocreatine buffer
    float glycogen_storage_ug_{5.0f};            // Energy reserve for prolonged metabolic workloads
    float glucose_level_uM_{5000.0f};            // 5.0 mM physiological glucose
    float oxygen_level_uM_{200.0f};              // 200 uM tissue oxygen

    // Structural Dimensions
    float cell_length_um_{30.0f};                // Dynamic cell somatic length
    float cell_diameter_um_{10.0f};

    // Surfaces Map: surfaces_[surface_name] = shared_ptr<CellStructuralComponent>
    std::unordered_map<std::string, std::shared_ptr<CellStructuralComponent>> surfaces_{};
    std::vector<std::string> surface_order_{};

    // Multiple Attached Neural Connections (Type-I Afferent, Type-II Afferent, Efferent, Calyx)
    std::unordered_map<std::string, std::shared_ptr<NerveConnection>> nerve_connections_{};

    // Diagnostics
    float last_k_current_pA_{0.0f};
    float last_apical_potential_mV_{-60.0f};
    float last_basal_potential_mV_{-60.0f};
    float last_ca_current_pA_{0.0f};
    float last_glutamate_released_uM_{0.0f};

public:
    Cell() {
        config_ = CellStructuralConfiguration::default_config();
        membrane_ = CellMembrane(-60.0f, 10.0f, 500.0f);

        auto basal = std::make_shared<CellBasolateralSurface>("Primary Basal Synaptic Surface");
        basal->withRibbonSynapse();
        addSurface(basal);
    }

    explicit Cell(const std::string& name, const UVPoint& pos = UVPoint(0.0f, 0.0f))
        : name_(name), position_(pos) {
        config_ = CellStructuralConfiguration::default_config();
        membrane_ = CellMembrane(-60.0f, 10.0f, 500.0f);
    }

    void setName(const std::string& name) { name_ = name; }
    const std::string& getName() const { return name_; }

    void setPosition(float u, float v) { position_ = UVPoint(u, v); }
    const UVPoint& getPosition() const { return position_; }

    void setConfiguration(const CellStructuralConfiguration& config) {
        config_ = config;
        cell_length_um_ = config.height;
        cell_diameter_um_ = config.diameter;
        membrane_.setPotential(config.restPotential);
    }
    const CellStructuralConfiguration& getConfig() const { return config_; }

    // ==========================================
    // Surface & Attachment Management
    // ==========================================

    void addSurface(std::shared_ptr<CellStructuralComponent> surface) {
        if (!surface) return;
        std::string s_name = surface->getSurfaceName();
        if (s_name.empty()) {
            s_name = "surface_" + std::to_string(surfaces_.size());
            surface->setSurfaceName(s_name);
        }
        surfaces_[s_name] = surface;
        if (std::find(surface_order_.begin(), surface_order_.end(), s_name) == surface_order_.end()) {
            surface_order_.push_back(s_name);
        }
    }

    /**
     * @brief Attach surface or component with explicit type and name
     */
    void attach(const std::string& type, const std::string& name, std::shared_ptr<CellStructuralComponent> comp) {
        if (!comp) return;
        comp->setSurfaceName(name);
        comp->getAttributes().setCategory(type);
        addSurface(comp);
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
            apical->attach("steriocilia_patch", patch.getSurfaceName(), std::make_shared<SteriociliaPatch>(patch));
        } else {
            auto new_apical = std::make_shared<CellApicalSurface>("Apical Hair Surface");
            new_apical->attach("steriocilia_patch", patch.getSurfaceName(), std::make_shared<SteriociliaPatch>(patch));
            addSurface(new_apical);
        }
    }

    std::shared_ptr<CellStructuralComponent> getSurface(const std::string& name) const {
        auto it = surfaces_.find(name);
        return (it != surfaces_.end()) ? it->second : nullptr;
    }

    const std::unordered_map<std::string, std::shared_ptr<CellStructuralComponent>>& getSurfaceMap() const {
        return surfaces_;
    }

    std::vector<std::shared_ptr<CellStructuralComponent>> getSurfaces() const {
        std::vector<std::shared_ptr<CellStructuralComponent>> list;
        for (const auto& name : surface_order_) {
            auto it = surfaces_.find(name);
            if (it != surfaces_.end() && it->second) {
                list.push_back(it->second);
            }
        }
        return list;
    }

    size_t getSurfaceCount() const { return surfaces_.size(); }

    bool hasHairs() const {
        for (const auto& [name, s] : surfaces_) {
            if (s && s->hasHairs()) return true;
        }
        return false;
    }

    size_t getTotalHairCount() const {
        size_t total = 0;
        for (const auto& [name, s] : surfaces_) {
            if (s) total += s->getHairCount();
        }
        return total;
    }

    // Role-based surface queries (string based)
    std::shared_ptr<CellStructuralComponent> getPrimaryApicalSurface() const {
        for (const auto& [name, s] : surfaces_) {
            if (s && s->getAttributes().getRole() == "primary_apical") return s;
        }
        for (const auto& [name, s] : surfaces_) {
            if (s && s->getAttributes().getCategory() == "apical_surface") return s;
        }
        return nullptr;
    }

    std::shared_ptr<CellStructuralComponent> getPrimaryBasalSurface() const {
        for (const auto& [name, s] : surfaces_) {
            if (s && s->getAttributes().getRole() == "primary_synaptic") return s;
        }
        for (const auto& [name, s] : surfaces_) {
            if (s && s->getAttributes().getCategory() == "basolateral_surface") return s;
        }
        return nullptr;
    }

    // ==========================================
    // Multiple Nerve Connections Management
    // ==========================================

    void addNerveConnection(const std::string& name, std::shared_ptr<NerveConnection> nerve) {
        if (nerve) {
            nerve_connections_[name] = nerve;
        }
    }

    void setNerveConnection(std::shared_ptr<NerveConnection> nerve) {
        if (nerve) {
            nerve_connections_["primary"] = nerve;
        } else {
            nerve_connections_["primary"] = std::make_shared<UninnervatedConnection>();
        }
    }

    std::shared_ptr<NerveConnection> getNerveConnection(const std::string& name = "") const {
        if (!name.empty()) {
            auto it = nerve_connections_.find(name);
            if (it != nerve_connections_.end()) return it->second;
        }
        auto it = nerve_connections_.find("primary");
        if (it != nerve_connections_.end()) return it->second;
        if (!nerve_connections_.empty()) return nerve_connections_.begin()->second;
        return std::make_shared<UninnervatedConnection>();
    }

    const std::unordered_map<std::string, std::shared_ptr<NerveConnection>>& getNerveConnections() const {
        return nerve_connections_;
    }

    size_t getNerveConnectionCount() const {
        return nerve_connections_.size();
    }

    // Core Membrane, Nucleus, and Bioenergetics
    CellMembrane& getMembrane() { return membrane_; }
    const CellMembrane& getMembrane() const { return membrane_; }
    CellNucleus& getNucleus() { return nucleus_; }
    const CellNucleus& getNucleus() const { return nucleus_; }

    float getATPPool_uM() const { return cellular_atp_pool_uM_; }
    void setATPPool_uM(float atp) { cellular_atp_pool_uM_ = atp; }
    float getPhosphocreatine_uM() const { return phosphocreatine_storage_uM_; }
    float getGlycogen_ug() const { return glycogen_storage_ug_; }

    float getCellLength_um() const { return cell_length_um_; }
    float getCellDiameter_um() const { return cell_diameter_um_; }

    float getActinDensity() const {
        for (const auto& [name, s] : surfaces_) {
            if (s) {
                auto patch_comp = s->getAttachment("steriocilia_patch", "Stereocilia Bundle Patch");
                if (!patch_comp) {
                    auto patches = s->getAttachmentsOfType("steriocilia_patch");
                    if (patches && !patches->empty()) patch_comp = patches->begin()->second;
                }
                auto patch = std::dynamic_pointer_cast<SteriociliaPatch>(patch_comp);
                if (patch) return patch->getActinDensity();
            }
        }
        return 1.0f;
    }

    float metabolizeNutrients(float glucose_intake_uM, float oxygen_uM = 200.0f) {
        glucose_level_uM_ = glucose_intake_uM;
        oxygen_level_uM_ = oxygen_uM;
        float generated_atp = nucleus_.respirateMitochondria(glucose_intake_uM, oxygen_uM);
        cellular_atp_pool_uM_ += generated_atp;

        if (cellular_atp_pool_uM_ > 3500.0f) {
            float excess = cellular_atp_pool_uM_ - 3500.0f;
            cellular_atp_pool_uM_ = 3500.0f;
            phosphocreatine_storage_uM_ += excess * 2.0f;
            glycogen_storage_ug_ += excess * 0.001f;
        }

        return generated_atp;
    }

    void remodelStructure(float actin_synthesis_delta, float somatic_length_delta) {
        float energy_cost = (std::abs(actin_synthesis_delta) * 100.0f) + (std::abs(somatic_length_delta) * 50.0f);
        bool can_pay = false;

        if (cellular_atp_pool_uM_ >= energy_cost) {
            cellular_atp_pool_uM_ -= energy_cost;
            can_pay = true;
        } else if (phosphocreatine_storage_uM_ >= energy_cost) {
            phosphocreatine_storage_uM_ -= energy_cost;
            can_pay = true;
        }

        if (can_pay) {
            cell_length_um_ = std::clamp(cell_length_um_ + somatic_length_delta, 10.0f, 90.0f);
            for (auto& [name, s] : surfaces_) {
                if (s) {
                    auto patches = s->getAttachmentsOfType("steriocilia_patch");
                    if (patches) {
                        for (auto& [pname, pcomp] : *patches) {
                            auto patch = std::dynamic_pointer_cast<SteriociliaPatch>(pcomp);
                            if (patch) {
                                patch->setActinDensity(patch->getActinDensity() + actin_synthesis_delta);
                            }
                        }
                    }
                }
            }
        }
    }

    std::vector<Protein> expressGene(const std::string& gene_symbol, float tf_stimulus = 1.0f) {
        return nucleus_.expressProtein(gene_symbol, cellular_atp_pool_uM_, tf_stimulus);
    }

    std::pair<Cell, Cell> replicateAndDivide(float childA_u, float childA_v, float childB_u, float childB_v) {
        nucleus_.getEnvelope().disassembleForMitosis();

        Cell daughterA(name_ + " (Daughter A)", UVPoint(childA_u, childA_v));
        Cell daughterB(name_ + " (Daughter B)", UVPoint(childB_u, childB_v));

        daughterA.setConfiguration(config_);
        daughterB.setConfiguration(config_);

        for (const auto& [s_name, s] : surfaces_) {
            if (s) {
                daughterA.addSurface(s);
                daughterB.addSurface(s);
            }
        }

        for (const auto& [n_name, nerve] : nerve_connections_) {
            daughterA.addNerveConnection(n_name, nerve);
            daughterB.addNerveConnection(n_name, nerve);
        }

        daughterA.setATPPool_uM(cellular_atp_pool_uM_ * 0.5f);
        daughterB.setATPPool_uM(cellular_atp_pool_uM_ * 0.5f);

        daughterA.getNucleus().getEnvelope().reassembleAfterMitosis();
        daughterB.getNucleus().getEnvelope().reassembleAfterMitosis();
        nucleus_.getEnvelope().reassembleAfterMitosis();

        return {daughterA, daughterB};
    }

    SynapticGap& getSynapticGap() {
        auto basal = getPrimaryBasalSurface();
        if (basal) {
            auto gap_comp = basal->getAttachment("synaptic_gap", "synaptic_cleft");
            if (!gap_comp) {
                auto gaps = basal->getAttachmentsOfType("synaptic_gap");
                if (gaps && !gaps->empty()) gap_comp = gaps->begin()->second;
            }
            auto gap = std::dynamic_pointer_cast<SynapticGap>(gap_comp);
            if (gap) return *gap;
        }
        static SynapticGap dummy_gap;
        return dummy_gap;
    }

    void deflectStereocilia(float displacement) {
        deflectStereocilia(UVZFunction::Uniform(displacement));
    }

    void deflectStereocilia(const UVZFunction& uvz_func) {
        for (auto& [name, s] : surfaces_) {
            if (s) s->deflect(uvz_func);
        }
    }

    void deflectAboutSurface(const UVZFunction& uvz_func) {
        deflectStereocilia(uvz_func);
    }

    void reset() {
        for (auto& [name, s] : surfaces_) {
            if (s) s->reset();
        }
        membrane_.resetPotential();
        nucleus_.reset();
        cellular_atp_pool_uM_ = 3000.0f;
        phosphocreatine_storage_uM_ = 10000.0f;
        glycogen_storage_ug_ = 5.0f;
        last_k_current_pA_ = 0.0f;
        last_apical_potential_mV_ = membrane_.getRestingPotential();
        last_basal_potential_mV_ = membrane_.getRestingPotential();
        last_ca_current_pA_ = 0.0f;
        last_glutamate_released_uM_ = 0.0f;
        for (auto& [n_name, nerve] : nerve_connections_) {
            if (nerve) nerve->reset();
        }
    }

    void stepTransduction(const Endolymph& endolymph) {
        float total_conductance_nS = 0.0f;
        for (const auto& [name, s] : surfaces_) {
            if (s) total_conductance_nS += s->computeConductance_nS();
        }

        last_apical_potential_mV_ = voltage_travel_.computeApicalPotential_mV(
            total_conductance_nS,
            endolymph.getElectricalPotential()
        );
        membrane_.setPotential(last_apical_potential_mV_);

        float driving_force_mV = endolymph.computeDrivingForceK(last_apical_potential_mV_);
        last_k_current_pA_ = total_conductance_nS * driving_force_mV;

        last_basal_potential_mV_ = voltage_travel_.propagateToBasolateral(
            last_apical_potential_mV_,
            membrane_.getRestingPotential()
        );

        auto basal = getPrimaryBasalSurface();
        if (basal) {
            auto basal_typed = std::dynamic_pointer_cast<CellBasolateralSurface>(basal);
            if (basal_typed) {
                basal_typed->updateBasalPotential(last_basal_potential_mV_);
                last_ca_current_pA_ = basal_typed->getLastCaCurrent_pA();
                last_glutamate_released_uM_ = basal_typed->getLastGlutamateReleased_uM();
            } else {
                basal->updateVoltage(last_basal_potential_mV_);
            }
        }

        // Delegate electromotility directly to surfaces
        for (auto& [name, s] : surfaces_) {
            if (s) {
                s->updateElectromotility(last_apical_potential_mV_);
            }
        }

        float pump_atp_cost = 10.0f + (std::abs(last_k_current_pA_) * 0.02f);
        cellular_atp_pool_uM_ = std::max(0.0f, cellular_atp_pool_uM_ - pump_atp_cost);

        if (last_ca_current_pA_ > 20.0f) {
            for (auto& mito : nucleus_.getMitochondriaNetwork()) {
                mito.bufferCalcium(last_ca_current_pA_ * 0.05f);
            }
        }
    }

    /**
     * @brief Steps all attached nerve connections simultaneously (multi-nerve support)
     */
    bool stepNerveTransmission() {
        if (nerve_connections_.empty()) return false;
        bool any_fired = false;
        for (auto& [n_name, nerve] : nerve_connections_) {
            if (nerve && nerve->stepTransmission(getSynapticGap())) {
                any_fired = true;
            }
        }
        return any_fired;
    }

    // Diagnostics
    float getLastKCurrent_pA() const { return last_k_current_pA_; }
    float getLastApicalPotential_mV() const { return last_apical_potential_mV_; }
    float getLastBasalPotential_mV() const { return last_basal_potential_mV_; }
    float getLastCaCurrent_pA() const { return last_ca_current_pA_; }
    float getLastGlutamateReleased_uM() const { return last_glutamate_released_uM_; }
};