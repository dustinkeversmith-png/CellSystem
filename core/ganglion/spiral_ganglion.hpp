#pragma once
#include "ganglion/neurons/bipolar_neuron.hpp"
#include "cell/cell.hpp"
#include <vector>
#include <memory>
#include <iostream>

/**
 * @brief Spiral Ganglion containing the cell bodies of primary auditory bipolar neurons.
 * Arranged tonotopically along Rosenthal's canal parallel to the Organ of Corti.
 */
class SpiralGanglion {
private:
    std::vector<BipolarNeuron> neurons_{};
    UVBounds bounds_{0.0f, 0.0f, 1.0f, 1.0f};

public:
    SpiralGanglion() = default;

    /**
     * @brief Initialize ganglion neurons tonotopically mapped along u in [0, 1]
     */
    void initialize(size_t count, BipolarNeuron::NeuronType default_type = BipolarNeuron::NeuronType::TypeI_Myelinated) {
        neurons_.clear();
        neurons_.reserve(count);
        for (size_t i = 0; i < count; ++i) {
            float u = (count > 1) ? static_cast<float>(i) / static_cast<float>(count - 1) : 0.5f;
            float v = (default_type == BipolarNeuron::NeuronType::TypeI_Myelinated) ? 0.2f : 0.7f;
            neurons_.emplace_back(UVPoint(u, v), default_type);
        }
    }

    void addNeuron(const BipolarNeuron& neuron) {
        neurons_.push_back(neuron);
    }

    /**
     * @brief Step all ganglion neurons connected to a corresponding vector of hair cells
     */
    int stepNeuralTransmission(std::vector<Cell>& hair_cells) {
        int total_spikes = 0;
        size_t n = std::min(neurons_.size(), hair_cells.size());
        for (size_t i = 0; i < n; ++i) {
            bool fired = neurons_[i].step(hair_cells[i].getSynapticGap());
            if (fired) {
                total_spikes++;
            }
        }
        return total_spikes;
    }

    void reset() {
        for (auto& neuron : neurons_) {
            neuron.reset();
        }
    }

    size_t size() const { return neurons_.size(); }
    std::vector<BipolarNeuron>& getNeurons() { return neurons_; }
    const std::vector<BipolarNeuron>& getNeurons() const { return neurons_; }
};
