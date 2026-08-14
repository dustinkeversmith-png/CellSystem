#pragma once
#include <string>
#include <vector>
#include <memory>
#include <iostream>
#include <algorithm>

#include "ganglion/neurons/neuron_base.hpp"
#include "cell/cell.hpp"

/**
 * @brief Abstract Polymorphic Base Class for Ganglion Neural Populations (e.g. Spiral Ganglion, Vestibular Ganglion).
 * Encapsulates an ensemble of sensory bipolar neurons, tonotopic / spatial projection maps,
 * spike raster processing, and Compound Action Potential (CAP) signal integration.
 */
class GanglionBase {
protected:
    std::string name_{"Sensory Ganglion"};
    std::string ganglion_type_{"GanglionBase"};
    std::vector<std::shared_ptr<NeuronBase>> neurons_{};
    int last_total_spikes_{0};
    float compound_action_potential_uV_{0.0f};

public:
    GanglionBase() = default;
    explicit GanglionBase(const std::string& name, const std::string& type = "GanglionBase")
        : name_(name), ganglion_type_(type) {}
    virtual ~GanglionBase() = default;

    virtual void addNeuron(std::shared_ptr<NeuronBase> neuron) {
        if (neuron) neurons_.push_back(neuron);
    }

    virtual void setNeurons(const std::vector<std::shared_ptr<NeuronBase>>& neurons) {
        neurons_ = neurons;
    }

    /**
     * @brief Steps all ganglion neurons against an array of presynaptic sensory cells
     */
    virtual int stepGanglion(std::vector<Cell>& sensory_cells) {
        last_total_spikes_ = 0;
        size_t count = std::min(neurons_.size(), sensory_cells.size());

        for (size_t i = 0; i < count; ++i) {
            if (neurons_[i] && neurons_[i]->stepNeuron()) {
                last_total_spikes_++;
            }
        }

        compound_action_potential_uV_ = static_cast<float>(last_total_spikes_) * 30.0f;
        return last_total_spikes_;
    }

    virtual void reset() {
        for (auto& n : neurons_) {
            if (n) n->reset();
        }
        last_total_spikes_ = 0;
        compound_action_potential_uV_ = 0.0f;
    }

    const std::string& getName() const { return name_; }
    const std::string& getGanglionType() const { return ganglion_type_; }
    size_t getNeuronCount() const { return neurons_.size(); }
    const std::vector<std::shared_ptr<NeuronBase>>& getNeurons() const { return neurons_; }
    std::vector<std::shared_ptr<NeuronBase>>& getNeurons() { return neurons_; }
    int getLastTotalSpikes() const { return last_total_spikes_; }
    float getCompoundActionPotential_uV() const { return compound_action_potential_uV_; }
};
