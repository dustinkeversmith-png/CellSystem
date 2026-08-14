#pragma once
#include <string>
#include <vector>
#include <iostream>
#include <algorithm>
#include <cmath>

/**
 * @brief Abstract base class for all neuronal axons.
 * Encapsulates myelination properties, conduction velocity, refractory periods, and spike generation.
 */
class AxonBase {
public:
    enum class MyelinationType {
        Unmyelinated,       // C-fibers, Type-II spiral afferents (~1.0 - 2.0 m/s)
        LightlyMyelinated,  // A-delta fibers (~5 - 15 m/s)
        HeavilyMyelinated   // A-alpha, A-beta, Corticospinal fibers (>25 - 80 m/s)
    };

protected:
    std::string name_{"Axon"};
    float length_mm_{10.0f};
    float diameter_um_{2.0f};
    bool is_myelinated_{true};
    MyelinationType myelination_type_{MyelinationType::HeavilyMyelinated};
    float myelin_thickness_um_{1.2f};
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
    explicit AxonBase(
        const std::string& name,
        bool myelinated = true,
        float velocity = 20.0f,
        float length = 10.0f,
        float diameter = 2.0f
    ) : name_(name),
        length_mm_(length),
        diameter_um_(diameter),
        is_myelinated_(myelinated),
        myelination_type_(myelinated ? MyelinationType::HeavilyMyelinated : MyelinationType::Unmyelinated),
        conduction_velocity_mps_(velocity) {}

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

    void setMyelinated(bool myelinated, float velocity = 25.0f) {
        is_myelinated_ = myelinated;
        myelination_type_ = myelinated ? MyelinationType::HeavilyMyelinated : MyelinationType::Unmyelinated;
        conduction_velocity_mps_ = velocity;
        myelin_thickness_um_ = myelinated ? 1.2f : 0.0f;
    }

    void setMyelinationType(MyelinationType type, float velocity) {
        myelination_type_ = type;
        is_myelinated_ = (type != MyelinationType::Unmyelinated);
        conduction_velocity_mps_ = velocity;
    }

    const std::string& getName() const { return name_; }
    bool isMyelinated() const { return is_myelinated_; }
    MyelinationType getMyelinationType() const { return myelination_type_; }
    float getMyelinThickness_um() const { return myelin_thickness_um_; }
    float getConductionVelocity() const { return conduction_velocity_mps_; }
    float getPotential() const { return current_potential_mV_; }
    bool didFireThisStep() const { return fired_this_step_; }
    int getTotalSpikes() const { return total_spikes_; }
    float getLength() const { return length_mm_; }
    float getDiameter() const { return diameter_um_; }
};
