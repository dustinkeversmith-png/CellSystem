#pragma once
#include <vector>
#include <memory>
#include <iostream>
#include "cell/cell.hpp"

/**
 * @brief Vestibular Ganglion of Scarpa (Ganglion Vestibulare):
 * Contains bipolar primary vestibular sensory neurons, divided anatomically into Superior and Inferior divisions.
 */
class VestibularGanglion {
public:
    enum class Division {
        Superior, // Receives from: Anterior Ampulla, Lateral Ampulla, Utricle
        Inferior  // Receives from: Posterior Ampulla, Saccule
    };

private:
    std::string name_{"Vestibular Ganglion of Scarpa"};
    int total_superior_spikes_{0};
    int total_inferior_spikes_{0};

public:
    VestibularGanglion() = default;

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
        return spikes;
    }

    void reset() {
        total_superior_spikes_ = 0;
        total_inferior_spikes_ = 0;
    }

    int getSuperiorSpikes() const { return total_superior_spikes_; }
    int getInferiorSpikes() const { return total_inferior_spikes_; }
    int getTotalSpikes() const { return total_superior_spikes_ + total_inferior_spikes_; }
    const std::string& getName() const { return name_; }
};
