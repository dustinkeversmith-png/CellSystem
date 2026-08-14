#pragma once
#include "ganglion/ganglion_base.hpp"
#include "cell/cell.hpp"
#include <vector>
#include <memory>
#include <iostream>

/**
 * @brief Vestibular Ganglion of Scarpa (Ganglion Vestibulare):
 * Inherits from GanglionBase.
 * Contains bipolar primary vestibular sensory neurons, divided anatomically into Superior and Inferior divisions.
 */
class VestibularGanglion : public GanglionBase {
public:
    enum class Division {
        Superior, // Receives from: Anterior Ampulla, Lateral Ampulla, Utricle
        Inferior  // Receives from: Posterior Ampulla, Saccule
    };

private:
    int total_superior_spikes_{0};
    int total_inferior_spikes_{0};

public:
    VestibularGanglion() : GanglionBase("Vestibular Ganglion of Scarpa", "VestibularGanglion") {}

    /**
     * @brief Process neural communication from crista or macula hair cells
     */
    int stepDivision(std::vector<Cell>& hair_cells, Division division) {
        int spikes = 0;
        for (auto& cell : hair_cells) {
            bool fired = cell.stepNerveTransmission();
            if (fired) {
                spikes++;
            }
        }
        if (division == Division::Superior) {
            total_superior_spikes_ += spikes;
        } else {
            total_inferior_spikes_ += spikes;
        }
        last_total_spikes_ = total_superior_spikes_ + total_inferior_spikes_;
        compound_action_potential_uV_ = static_cast<float>(last_total_spikes_) * 30.0f;
        return spikes;
    }

    void reset() override {
        GanglionBase::reset();
        total_superior_spikes_ = 0;
        total_inferior_spikes_ = 0;
    }

    int getSuperiorSpikes() const { return total_superior_spikes_; }
    int getInferiorSpikes() const { return total_inferior_spikes_; }
    int getTotalSpikes() const { return total_superior_spikes_ + total_inferior_spikes_; }
};
