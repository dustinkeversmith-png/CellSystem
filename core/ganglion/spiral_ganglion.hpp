#pragma once
#include "ganglion/ganglion_base.hpp"
#include "ganglion/neurons/bipolar_neuron.hpp"
#include "cell/cell.hpp"
#include <vector>
#include <memory>
#include <iostream>

/**
 * @brief Spiral Ganglion containing the cell bodies of primary auditory bipolar neurons.
 * Inherits from GanglionBase.
 * Arranged tonotopically along Rosenthal's canal parallel to the Organ of Corti.
 */
class SpiralGanglion : public GanglionBase {
private:
    UVBounds bounds_{0.0f, 0.0f, 1.0f, 1.0f};

public:
    SpiralGanglion() : GanglionBase("Spiral Ganglion (Cochlear)", "SpiralGanglion") {}

    /**
     * @brief Initialize ganglion neurons tonotopically mapped along u in [0, 1]
     */
    void initialize(size_t count, bool myelinated = true) {
        neurons_.clear();
        neurons_.reserve(count);
        for (size_t i = 0; i < count; ++i) {
            float u = (count > 1) ? static_cast<float>(i) / static_cast<float>(count - 1) : 0.5f;
            float v = myelinated ? 0.2f : 0.7f;
            auto neuron = std::make_shared<BipolarNeuron>(UVPoint(u, v), myelinated);
            neurons_.push_back(neuron);
        }
    }

    void addNeuron(const BipolarNeuron& neuron) {
        neurons_.push_back(std::make_shared<BipolarNeuron>(neuron));
    }

    /**
     * @brief Step all ganglion neurons connected to a corresponding vector of hair cells
     */
    int stepNeuralTransmission(std::vector<Cell>& hair_cells) {
        last_total_spikes_ = 0;
        size_t n = std::min(neurons_.size(), hair_cells.size());
        for (size_t i = 0; i < n; ++i) {
            auto bipolar = std::dynamic_pointer_cast<BipolarNeuron>(neurons_[i]);
            if (bipolar) {
                if (bipolar->step(hair_cells[i].getSynapticGap())) {
                    last_total_spikes_++;
                }
            } else if (neurons_[i] && neurons_[i]->stepNeuron()) {
                last_total_spikes_++;
            }
        }
        compound_action_potential_uV_ = static_cast<float>(last_total_spikes_) * 30.0f;
        return last_total_spikes_;
    }

    size_t size() const { return neurons_.size(); }
};
