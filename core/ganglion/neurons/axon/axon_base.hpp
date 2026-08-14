#pragma once
#include <string>
#include <vector>
#include <iostream>
#include <algorithm>
#include <cmath>

/**
 * @brief Abstract base class for all neuronal axons.
 * Handles action potential propagation, refractory periods, and neurotransmitter release at terminals.
 */
class AxonBase {
protected:
    std::string name_{"Axon"};
    float length_mm_{10.0f};
    float diameter_um_{2.0f};
    float conduction_velocity_mps_{20.0f};
    float spike_threshold_mV_{-45.0f};
    float spike_peak_mV_{30.0f};
    float resting_potential_mV_{-65.0f};
    float current_potential_mV_{-65.0f};
    bool is_refractory_{false};
    int refractory_timer_{0};
    int refractory_duration_{3};
    int total_spikes_{0};
    bool fired_this_step_{false};

public:
    AxonBase() = default;
    explicit AxonBase(const std::string& name, float velocity = 20.0f, float length = 10.0f, float diameter = 2.0f)
        : name_(name), length_mm_(length), diameter_um_(diameter), conduction_velocity_mps_(velocity) {}
    virtual ~AxonBase() = default;

    virtual bool evaluateActionPotential(float soma_potential_mV) {
        fired_this_step_ = false;

        if (is_refractory_) {
            refractory_timer_--;
            if (refractory_timer_ <= 0) {
                is_refractory_ = false;
                current_potential_mV_ = resting_potential_mV_;
            }
            return false;
        }

        if (soma_potential_mV >= spike_threshold_mV_) {
            fired_this_step_ = true;
            current_potential_mV_ = spike_peak_mV_;
            total_spikes_++;
            is_refractory_ = true;
            refractory_timer_ = refractory_duration_;
            return true;
        }

        current_potential_mV_ = resting_potential_mV_;
        return false;
    }

    virtual void reset() {
        current_potential_mV_ = resting_potential_mV_;
        is_refractory_ = false;
        refractory_timer_ = 0;
        total_spikes_ = 0;
        fired_this_step_ = false;
    }

    const std::string& getName() const { return name_; }
    float getConductionVelocity() const { return conduction_velocity_mps_; }
    float getPotential() const { return current_potential_mV_; }
    bool didFireThisStep() const { return fired_this_step_; }
    int getTotalSpikes() const { return total_spikes_; }
    float getLength() const { return length_mm_; }
    float getDiameter() const { return diameter_um_; }
};
