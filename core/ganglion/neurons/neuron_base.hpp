#pragma once
#include <string>
#include <vector>
#include <memory>
#include <iostream>
#include <algorithm>

#include "cell/cell.hpp"
#include "geometry/uv_coords.hpp"
#include "ganglion/neurons/peripherals/peripheral_base.hpp"
#include "ganglion/neurons/peripherals/dendrite_branch.hpp"
#include "ganglion/neurons/dendrite/dendrite.hpp"
#include "ganglion/neurons/axon/axon_base.hpp"
#include "ganglion/neurons/axon/myelinated_axon.hpp"
#include "cell/structure/attachements/synaptic_gap/synaptic_gap.hpp"

/**
 * @brief Unified Polymorphic base class for all Neurons and Glial Cells in the nervous system.
 * Inherits from Cell (giving the soma full DNA, Nucleus, Ribosomes, Mitochondria, and ATP bioenergetics),
 * while managing modular peripheral dendritic arbors, spines, glial tentacles, and axon chains.
 * Integrates specialized glial and neuronal routines into the base interface for seamless polymorphic passing.
 */
class NeuronBase : public Cell {
protected:
    std::string neuron_type_{"SensoryNeuron"}; // e.g. "SensoryNeuron", "MotorNeuron", "PyramidalNeuron", "Astrocyte", "Microglia", "BetzCell", "BipolarNeuron"
    std::string neuron_role_{"sensory"};       // e.g. "sensory", "motor", "projection", "homeostatic_macroglia", "immune_microglia"
    
    float axon_hillock_potential_mV_{-65.0f};
    float resting_potential_mV_{-65.0f};

    std::vector<std::shared_ptr<PeripheralProcessBase>> peripherals_{};
    std::shared_ptr<AxonBase> axon_{std::make_shared<MyelinatedAxon>()};

    // Glial Specialization State (Astrocyte / Microglia)
    float buffered_k_mM_{0.0f};
    float cleared_glutamate_uM_{0.0f};
    float intracellular_ca_uM_{0.1f};
    std::string microglia_state_{"RAMIFIED"};
    int phagocytosed_debris_{0};

public:
    NeuronBase() : Cell("Generic Neuron", UVPoint(0.0f, 0.0f)) {}

    explicit NeuronBase(const std::string& name, const UVPoint& pos = UVPoint(0.0f, 0.0f))
        : Cell(name, pos) {}

    virtual ~NeuronBase() = default;

    void setNeuronType(const std::string& type) { neuron_type_ = type; }
    const std::string& getNeuronType() const { return neuron_type_; }

    void setNeuronRole(const std::string& role) { neuron_role_ = role; }
    const std::string& getNeuronRole() const { return neuron_role_; }

    void addPeripheral(std::shared_ptr<PeripheralProcessBase> peripheral) {
        if (peripheral) peripherals_.push_back(peripheral);
    }

    void setAxon(std::shared_ptr<AxonBase> axon) {
        if (axon) axon_ = axon;
    }

    std::shared_ptr<AxonBase> getAxon() const { return axon_; }
    const std::vector<std::shared_ptr<PeripheralProcessBase>>& getPeripherals() const { return peripherals_; }
    size_t getPeripheralCount() const { return peripherals_.size(); }

    /**
     * @brief Receive synaptic neurotransmitter input on a specific peripheral dendritic branch
     */
    virtual void receiveSynapticInput(size_t peripheral_index, float agonist_concentration_uM) {
        if (peripheral_index < peripherals_.size()) {
            peripherals_[peripheral_index]->receiveSynapse(agonist_concentration_uM);
        }
    }

    /**
     * @brief Electrotonic spatial summation: Sums attenuated postsynaptic potentials
     * from all peripheral branches arriving at the soma / axon hillock.
     */
    virtual float computeSomaPotential() {
        if (peripherals_.empty()) {
            axon_hillock_potential_mV_ = resting_potential_mV_;
            return resting_potential_mV_;
        }

        float total_delta_v = 0.0f;
        for (const auto& p : peripherals_) {
            float v_at_soma = p->computePotentialAtSoma();
            total_delta_v += (v_at_soma - resting_potential_mV_);
        }

        axon_hillock_potential_mV_ = resting_potential_mV_ + total_delta_v;
        return axon_hillock_potential_mV_;
    }

    /**
     * @brief Integrate all dendritic inputs and evaluate all-or-none action potential firing
     */
    virtual bool stepNeuron() {
        computeSomaPotential();
        if (!axon_) return false;
        return axon_->evaluateActionPotential(axon_hillock_potential_mV_);
    }

    /**
     * @brief Synaptic exocytosis: Deliver neurotransmitter to a target synaptic gap upon action potential arrival
     */
    virtual void communicate(SynapticGap& target_gap, float neurotransmitter_uM = 1000.0f) {
        if (axon_ && axon_->didFireThisStep()) {
            target_gap.flood(neurotransmitter_uM);
        }
    }

    // =========================================================================
    // Integrated Glial & Homeostatic Capabilities (Astrocyte & Microglia)
    // =========================================================================

    virtual float bufferExtracellularPotassium(float extracellular_k_mM) {
        if (extracellular_k_mM > 3.0f) {
            float excess = extracellular_k_mM - 3.0f;
            buffered_k_mM_ += excess * 4.0f;
            return buffered_k_mM_;
        }
        return 0.0f;
    }

    virtual float clearSynapticGlutamate(float synaptic_glutamate_uM) {
        cleared_glutamate_uM_ += synaptic_glutamate_uM;
        intracellular_ca_uM_ = 0.1f + (synaptic_glutamate_uM / 150.0f);
        return cleared_glutamate_uM_;
    }

    virtual void activateMicroglia(float danger_signal_atp_uM) {
        if (danger_signal_atp_uM > 20.0f) {
            microglia_state_ = "AMOEBOID / PHAGOCYTIC";
        } else if (danger_signal_atp_uM > 2.0f) {
            microglia_state_ = "RAMIFIED (Primed Motile)";
        } else {
            microglia_state_ = "RAMIFIED";
        }
    }

    virtual int phagocytoseDebris(int debris_units) {
        if (microglia_state_ != "RAMIFIED") {
            phagocytosed_debris_ += debris_units;
        }
        return phagocytosed_debris_;
    }

    float getBufferedPotassium() const { return buffered_k_mM_; }
    float getClearedGlutamate() const { return cleared_glutamate_uM_; }
    float getIntracellularCalcium() const { return intracellular_ca_uM_; }
    const std::string& getMicrogliaState() const { return microglia_state_; }
    int getPhagocytosedDebris() const { return phagocytosed_debris_; }

    virtual void reset() {
        Cell::reset();
        axon_hillock_potential_mV_ = resting_potential_mV_;
        buffered_k_mM_ = 0.0f;
        cleared_glutamate_uM_ = 0.0f;
        intracellular_ca_uM_ = 0.1f;
        microglia_state_ = "RAMIFIED";
        phagocytosed_debris_ = 0;
        for (auto& p : peripherals_) {
            p->reset();
        }
        if (axon_) axon_->reset();
    }

    float getAxonHillockPotential() const { return axon_hillock_potential_mV_; }
    const std::string& getNeuronClassName() const { return neuron_type_; }
};