#pragma once
#include <string>
#include "ganglion/vestibular_ganglion.hpp"

/**
 * @brief Vestibular Nerve: Transmits balance and angular/linear acceleration signals
 * from Scarpa's Ganglion to the Vestibular Nuclear Complex in the pons and medulla.
 */
class VestibularNerve {
private:
    std::string name_{"Vestibular Nerve (CN VIII Vestibular Division)"};
    int total_spikes_{0};
    float current_compound_potential_uV_{0.0f};

public:
    VestibularNerve() = default;

    void collectSpikes(const VestibularGanglion& ganglion, int step_spikes) {
        total_spikes_ += step_spikes;
        current_compound_potential_uV_ = static_cast<float>(step_spikes) * 15.0f;
    }

    void reset() {
        total_spikes_ = 0;
        current_compound_potential_uV_ = 0.0f;
    }

    int getTotalSpikes() const { return total_spikes_; }
    float getCurrentCAP() const { return current_compound_potential_uV_; }
    const std::string& getName() const { return name_; }
};
