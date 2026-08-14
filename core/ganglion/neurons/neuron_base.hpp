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
#include "ganglion/neurons/axon/axon_base.hpp"
#include "ganglion/neurons/axon/myelinated_axon.hpp"
#include "cell/structure/basolateral_base/synaptic_gap/synaptic_gap.hpp"

/**
 * @brief Polymorphic base class for all Neurons and Glial Cells in the nervous system.
 * Inherits from Cell (giving the soma full DNA, Nucleus, Ribosomes, Mitochondria, and ATP bioenergetics),
 * while managing modular peripheral dendritic arbors, spines, glial tentacles, and axon chains.
 */
class NeuronBase : public Cell {
protected:
    std::string neuron_class_name_{"Neuron"};
    float axon_hillock_potential_mV_{-65.0f};
    float resting_potential_mV_{-65.0f};
    std::vector<std::shared_ptr<PeripheralProcessBase>> peripherals_{};
    std::shared_ptr<AxonBase> axon_{std::make_shared<MyelinatedAxon>()};

public:
    NeuronBase() : Cell("Generic Neuron", UVPoint(0.0f, 0.0f)) {}

    explicit NeuronBase(const std::string& name, const UVPoint& pos = UVPoint(0.0f, 0.0f))
        : Cell(name, pos), neuron_class_name_(name) {}

    virtual ~NeuronBase() = default;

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

    void reset() {
        Cell::reset();
        axon_hillock_potential_mV_ = resting_potential_mV_;
        for (auto& p : peripherals_) {
            p->reset();
        }
        if (axon_) axon_->reset();
    }

    float getAxonHillockPotential() const { return axon_hillock_potential_mV_; }
    const std::string& getNeuronClassName() const { return neuron_class_name_; }
};