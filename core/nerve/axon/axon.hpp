#pragma once
#include <vector>
#include <cmath>
#include <algorithm>
#include <string>

class Cell; // Forward declaration

/**
 * @brief Node of Ranvier: Unmyelinated gap along the axon rich in voltage-gated Na+ channels
 * enabling fast saltatory conduction.
 */
struct NodeOfRanvier {
    float length_um{1.0f};
    float na_channel_density{1000.0f}; // High density of Nav1.6 channels
    float local_potential_mV{-65.0f};
};

/**
 * @brief Axon Terminal (Synaptic Bouton / End-Bulb) transmitting neurotransmitters to targets.
 */
struct AxonTerminal {
    std::string destination{"CochlearNucleus"};
    float vesicle_count{500.0f};
    bool action_potential_arrived{false};
};

/**
 * @brief Schwann Cell / Oligodendrocyte wrapping the axon internode in myelin sheath.
 */
struct SchwannCell {
    float internode_length_um{250.0f};
    float myelin_layers{50.0f};
    float membrane_resistance_multiplier{20.0f};
    float membrane_capacitance_reduction{0.05f};
};

/**
 * @brief Axon (central process / auditory nerve fiber) conducting all-or-none action potentials.
 * Models myelination, nodes of Ranvier, refractory periods, and spike propagation.
 */
class Axon {
private:
    float spike_threshold_mV_{-45.0f};  // Threshold for action potential initiation at heminode
    float spike_peak_mV_{30.0f};        // Peak amplitude of action potential
    float resting_potential_mV_{-65.0f};
    float current_potential_mV_{-65.0f};
    bool is_refractory_{false};
    int refractory_timer_{0};
    int refractory_duration_{3};        // Refractory steps (~1 ms)
    bool is_myelinated_{true};          // Type I fibers are myelinated, Type II are unmyelinated
    float conduction_velocity_mps_{20.0f}; // 20 m/s for myelinated auditory nerve fibers
    int total_spikes_fired_{0};
    bool fired_this_step_{false};

    std::vector<NodeOfRanvier> ranvier_nodes_{};
    std::vector<AxonTerminal> axon_terminals_{};
    std::vector<SchwannCell> schwann_cells_{};

public:
    Axon() {
        initializeMyelinStructure();
    }

    explicit Axon(bool myelinated, float velocity = 20.0f)
        : is_myelinated_(myelinated), conduction_velocity_mps_(velocity) {
        initializeMyelinStructure();
    }

    void initializeMyelinStructure() {
        if (is_myelinated_) {
            ranvier_nodes_.resize(5);
            schwann_cells_.resize(4);
        }
        axon_terminals_.emplace_back();
    }

    /**
     * @brief Evaluates action potential generation given input soma / dendritic depolarization
     */
    bool evaluateActionPotential(float input_potential_mV) {
        fired_this_step_ = false;

        if (is_refractory_) {
            refractory_timer_--;
            if (refractory_timer_ <= 0) {
                is_refractory_ = false;
                current_potential_mV_ = resting_potential_mV_;
            }
            return false;
        }

        // Check if input crosses spike threshold
        if (input_potential_mV >= spike_threshold_mV_) {
            // Action potential fire!
            fired_this_step_ = true;
            current_potential_mV_ = spike_peak_mV_;
            total_spikes_fired_++;
            is_refractory_ = true;
            refractory_timer_ = refractory_duration_;
            for (auto& term : axon_terminals_) {
                term.action_potential_arrived = true;
            }
            return true;
        }

        current_potential_mV_ = resting_potential_mV_;
        return false;
    }

    void reset() {
        current_potential_mV_ = resting_potential_mV_;
        is_refractory_ = false;
        refractory_timer_ = 0;
        total_spikes_fired_ = 0;
        fired_this_step_ = false;
        for (auto& term : axon_terminals_) {
            term.action_potential_arrived = false;
        }
    }

    bool didFireThisStep() const { return fired_this_step_; }
    int getTotalSpikesFired() const { return total_spikes_fired_; }
    float getPotential() const { return current_potential_mV_; }
    bool isMyelinated() const { return is_myelinated_; }
    float getConductionVelocity() const { return conduction_velocity_mps_; }
    const std::vector<NodeOfRanvier>& getRanvierNodes() const { return ranvier_nodes_; }
    const std::vector<AxonTerminal>& getAxonTerminals() const { return axon_terminals_; }
};
