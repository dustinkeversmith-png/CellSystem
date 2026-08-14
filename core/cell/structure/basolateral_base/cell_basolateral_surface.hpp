#pragma once
#include "cell/structure/cell_structural_component.hpp"
#include "cell/structure/attachements/voltage_gated_channels/voltage_gated_channels.hpp"
#include "cell/structure/attachements/ribbon_synapse/cell_ribbon_synapse.hpp"
#include "cell/structure/attachements/calyx_synapse/cell_calyx_synapse.hpp"
#include "cell/structure/attachements/synaptic_gap/synaptic_gap.hpp"
#include "cell/structure/basolateral_base/efferent_bouton/efferent_bouton_attachment.hpp"
#include <memory>
#include <string>

struct CellBasolateralSurfaceConfig {
    UVBounds basolateral_bounds{0.0f, 0.0f, 1.0f, 0.2f};
};

/**
 * @brief Generic Basolateral surface of a cell.
 * Holds modular synaptic components attached via the composite CellStructuralComponent map.
 * Contains no specializations or enums; auto-detects synaptic active zones and channels.
 */
class CellBasolateralSurface : public CellStructuralComponent {
private:
    float last_ca_current_pA_{0.0f};
    float last_glutamate_released_uM_{0.0f};

public:
    CellBasolateralSurface(
        const std::string& name = "Basolateral Surface",
        const UVBounds& bounds = UVBounds(0.0f, 0.0f, 1.0f, 0.2f),
        const std::string& role = "primary_synaptic"
    ) : CellStructuralComponent(name, bounds, role) {
        attributes_.setCategory("basolateral_surface");
    }

    /**
     * @brief Configure with glutamatergic ribbon active zone and voltage-gated channels
     */
    void withRibbonSynapse() {
        attributes_.setRole("primary_synaptic");
        attributes_.addTag("ribbon_synapse");
        attach("voltage_gated_channels", "cav1_3", std::make_shared<VoltageGatedChannels>(-48.0f, -30.0f, 120.0f));
        attach("ribbon_synapse", "ribbon_active_zone", std::make_shared<CellRibbonSynapse>());
        attach("synaptic_gap", "synaptic_cleft", std::make_shared<SynapticGap>());
    }

    /**
     * @brief Configure with giant vestibular calyx envelope
     */
    void withCalyxSynapse() {
        attributes_.setRole("primary_synaptic");
        attributes_.addTag("calyx_synapse");
        attach("voltage_gated_channels", "cav1_3", std::make_shared<VoltageGatedChannels>(-48.0f, -30.0f, 120.0f));
        attach("calyx_synapse", "giant_calyx", std::make_shared<CellCalyxSynapse>());
        attach("synaptic_gap", "synaptic_cleft", std::make_shared<SynapticGap>());
    }

    /**
     * @brief Configure with cholinergic efferent inhibitory bouton
     */
    void withEfferentBouton() {
        attributes_.setRole("secondary_synaptic");
        attributes_.addTag("efferent_bouton");
        attach("efferent_bouton", "efferent_synapse", std::make_shared<EfferentBoutonAttachment>());
        attach("synaptic_gap", "synaptic_cleft", std::make_shared<SynapticGap>());
    }

    /**
     * @brief Configure as uninnervated basement membrane anchor
     */
    void withNonInnervatedAnchor() {
        attributes_.setRole("basal_anchor");
        attributes_.addTag("non_innervated");
    }

    /**
     * @brief Update voltage across all voltage-gated channel attachments and trigger exocytosis
     */
    void updateBasalPotential(float basal_potential_mV) {
        if (attributes_.getRole() == "basal_anchor") {
            last_ca_current_pA_ = 0.0f;
            last_glutamate_released_uM_ = 0.0f;
            return;
        }

        // 1. Update all channel attachments
        updateVoltage(basal_potential_mV);

        // 2. Query calcium current from channels map
        auto ca_comp = getAttachment("voltage_gated_channels", "cav1_3");
        if (!ca_comp) {
            auto ca_group = getAttachmentsOfType("voltage_gated_channels");
            if (ca_group && !ca_group->empty()) {
                ca_comp = ca_group->begin()->second;
            }
        }

        auto ca_chan = std::dynamic_pointer_cast<VoltageGatedChannels>(ca_comp);
        last_ca_current_pA_ = ca_chan ? ca_chan->getCalciumCurrent_pA() : 0.0f;

        // 3. Trigger exocytosis across synapse attachments
        last_glutamate_released_uM_ = triggerExocytosis(last_ca_current_pA_);

        // 4. Deliver exocytosed glutamate to synaptic gap attachment
        auto gap_comp = getAttachment("synaptic_gap", "synaptic_cleft");
        if (!gap_comp) {
            auto gap_group = getAttachmentsOfType("synaptic_gap");
            if (gap_group && !gap_group->empty()) {
                gap_comp = gap_group->begin()->second;
            }
        }
        auto gap = std::dynamic_pointer_cast<SynapticGap>(gap_comp);
        if (gap) {
            gap->flood(last_glutamate_released_uM_);
        }
    }

    VoltageGatedChannels* getVoltageGatedChannels() {
        auto c = getAttachment("voltage_gated_channels", "cav1_3");
        return dynamic_cast<VoltageGatedChannels*>(c.get());
    }

    CellRibbonSynapse* getRibbonSynapse() {
        auto c = getAttachment("ribbon_synapse", "ribbon_active_zone");
        return dynamic_cast<CellRibbonSynapse*>(c.get());
    }

    CellCalyxSynapse* getCalyxSynapse() {
        auto c = getAttachment("calyx_synapse", "giant_calyx");
        return dynamic_cast<CellCalyxSynapse*>(c.get());
    }

    SynapticGap* getSynapticGap() {
        auto c = getAttachment("synaptic_gap", "synaptic_cleft");
        return dynamic_cast<SynapticGap*>(c.get());
    }

    float getLastCaCurrent_pA() const { return last_ca_current_pA_; }
    float getLastGlutamateReleased_uM() const { return last_glutamate_released_uM_; }
};
