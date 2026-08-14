#pragma once
#include "cell/structure/cell_structural_component.hpp"
#include "cell/structure/basolateral_base/voltage_gated_channels/voltage_gated_channels.hpp"
#include "cell/structure/basolateral_base/ribbon_synapse/cell_ribbon_synapse.hpp"
#include "cell/structure/basolateral_base/calyx_synapse/cell_calyx_synapse.hpp"
#include "cell/structure/basolateral_base/synaptic_gap/synaptic_gap.hpp"
#include <memory>

/**
 * @brief Basolateral surface of a cell (can contain ribbon synapses, calyx synapses, or non-innervated basement membranes).
 */
class CellBasolateralSurface : public CellStructuralComponent {
public:
    enum class BasalSpecialization {
        NonInnervatedBasement, // Anchors cell to basement membrane without synaptic active zones
        RibbonSynapseActiveZone,// Contains CaV1.3 channels and synaptic ribbon for glutamatergic exocytosis
        CalyxEnvelopedZone,    // Enveloped by giant vestibular calyx nerve terminal
        EfferentBoutonTarget   // Directly contacted by inhibitory cholinergic efferent bouton
    };

private:
    BasalSpecialization specialization_{BasalSpecialization::RibbonSynapseActiveZone};
    VoltageGatedChannels voltage_gated_channels_{};
    CellRibbonSynapse ribbon_synapse_{};
    CellCalyxSynapse calyx_synapse_{};
    SynapticGap synaptic_gap_{};
    float last_ca_current_pA_{0.0f};
    float last_glutamate_released_uM_{0.0f};

public:
    CellBasolateralSurface()
        : CellStructuralComponent("Basolateral Synaptic Surface", UVBounds(0.0f, 0.0f, 1.0f, 0.2f)) {}

    explicit CellBasolateralSurface(
        BasalSpecialization spec,
        const std::string& name = "Basolateral Surface",
        const UVBounds& bounds = UVBounds(0.0f, 0.0f, 1.0f, 0.2f)
    ) : CellStructuralComponent(name, bounds), specialization_(spec) {}

    bool hasHairs() const override { return false; }
    size_t getHairCount() const override { return 0; }

    void updateBasalPotential(float basal_potential_mV) {
        if (specialization_ == BasalSpecialization::NonInnervatedBasement) {
            last_ca_current_pA_ = 0.0f;
            last_glutamate_released_uM_ = 0.0f;
            return;
        }

        voltage_gated_channels_.updateVoltage(basal_potential_mV);
        last_ca_current_pA_ = voltage_gated_channels_.getCalciumCurrent_pA();

        if (specialization_ == BasalSpecialization::RibbonSynapseActiveZone ||
            specialization_ == BasalSpecialization::EfferentBoutonTarget) {
            last_glutamate_released_uM_ = ribbon_synapse_.triggerExocytosis(last_ca_current_pA_);
            synaptic_gap_.flood(last_glutamate_released_uM_);
        } else if (specialization_ == BasalSpecialization::CalyxEnvelopedZone) {
            last_glutamate_released_uM_ = calyx_synapse_.triggerExocytosis(last_ca_current_pA_);
            synaptic_gap_.flood(last_glutamate_released_uM_);
        }
    }

    void reset() override {
        voltage_gated_channels_.reset();
        ribbon_synapse_.reset();
        calyx_synapse_.reset();
        synaptic_gap_.clear();
        last_ca_current_pA_ = 0.0f;
        last_glutamate_released_uM_ = 0.0f;
    }

    BasalSpecialization getSpecialization() const { return specialization_; }
    VoltageGatedChannels& getVoltageGatedChannels() { return voltage_gated_channels_; }
    const VoltageGatedChannels& getVoltageGatedChannels() const { return voltage_gated_channels_; }
    CellRibbonSynapse& getRibbonSynapse() { return ribbon_synapse_; }
    const CellRibbonSynapse& getRibbonSynapse() const { return ribbon_synapse_; }
    CellCalyxSynapse& getCalyxSynapse() { return calyx_synapse_; }
    const CellCalyxSynapse& getCalyxSynapse() const { return calyx_synapse_; }
    SynapticGap& getSynapticGap() { return synaptic_gap_; }
    const SynapticGap& getSynapticGap() const { return synaptic_gap_; }

    float getLastCaCurrent_pA() const { return last_ca_current_pA_; }
    float getLastGlutamateReleased_uM() const { return last_glutamate_released_uM_; }
};
