#pragma once
#include "ganglion/spiral_ganglion.hpp"
#include <vector>
#include <iostream>
#include <iomanip>

/**
 * @brief Cochlear Nerve (Auditory Nerve trunk) bundling 30,000+ axons from the Spiral Ganglion.
 * Transmits spike patterns to the auditory processing centers of the brainstem.
 */
class CochlearNerve {
private:
    std::string name_{"Cochlear Nerve (CN VIII)"};
    int total_compound_spikes_{0};
    float current_compound_action_potential_uV_{0.0f};

public:
    CochlearNerve() = default;

    /**
     * @brief Polls all axons from the connected spiral ganglion, computes compound action potential
     */
    void collectSpikes(const SpiralGanglion& ganglion) {
        int step_spikes = 0;
        for (const auto& neuron : ganglion.getNeurons()) {
            if (neuron && neuron->getAxon() && neuron->getAxon()->didFireThisStep()) {
                step_spikes++;
            }
        }
        total_compound_spikes_ += step_spikes;
        current_compound_action_potential_uV_ = static_cast<float>(step_spikes) * 12.5f;
    }

    int getTotalCompoundSpikes() const { return total_compound_spikes_; }
    float getCurrentCAP() const { return current_compound_action_potential_uV_; }
    const std::string& getName() const { return name_; }

    void reset() {
        total_compound_spikes_ = 0;
        current_compound_action_potential_uV_ = 0.0f;
    }
};
