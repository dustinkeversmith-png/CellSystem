#pragma once
#include <string>
#include <memory>
#include <iostream>
#include "nerve/axon/axon.hpp"
#include "ganglion/neurons/dendrite/dendrite.hpp"
#include "cell/structure/basolateral_base/synaptic_gap/synaptic_gap.hpp"

/**
 * @brief Abstract base class for all neural connections attached to a cell
 */
class NerveConnection {
protected:
    std::string connection_type_{"Uninnervated"};
    bool is_afferent_{true};
    bool is_myelinated_{false};
    float conduction_velocity_mps_{0.0f};

public:
    NerveConnection() = default;
    NerveConnection(const std::string& type, bool afferent, bool myelinated, float velocity)
        : connection_type_(type),
          is_afferent_(afferent),
          is_myelinated_(myelinated),
          conduction_velocity_mps_(velocity) {}
    virtual ~NerveConnection() = default;

    virtual bool stepTransmission(SynapticGap& synaptic_gap) = 0;
    virtual void reset() = 0;
    virtual bool didFire() const = 0;
    virtual float getPostsynapticPotential() const = 0;

    const std::string& getConnectionType() const { return connection_type_; }
    bool isAfferent() const { return is_afferent_; }
    bool isMyelinated() const { return is_myelinated_; }
    float getConductionVelocity() const { return conduction_velocity_mps_; }
};

/**
 * @brief Uninnervated dummy connection (for supporting epithelial cells)
 */
class UninnervatedConnection : public NerveConnection {
public:
    UninnervatedConnection() : NerveConnection("None (Uninnervated)", false, false, 0.0f) {}

    bool stepTransmission(SynapticGap& gap) override { return false; }
    void reset() override {}
    bool didFire() const override { return false; }
    float getPostsynapticPotential() const override { return 0.0f; }
};

/**
 * @brief Type-I Myelinated Bipolar Afferent (contacts single IHC via ribbon synapse)
 */
class TypeIAfferentNerve : public NerveConnection {
private:
    Dendrite dendrite_{};
    Axon axon_{true, 25.0f};

public:
    TypeIAfferentNerve()
        : NerveConnection("Type-I Myelinated Bipolar Afferent", true, true, 25.0f) {}

    bool stepTransmission(SynapticGap& synaptic_gap) override {
        dendrite_.sampleSynapse(synaptic_gap);
        return axon_.evaluateActionPotential(dendrite_.getPotential());
    }

    void reset() override {
        dendrite_.reset();
        axon_.reset();
    }

    bool didFire() const override { return axon_.didFireThisStep(); }
    float getPostsynapticPotential() const override { return dendrite_.getPotential(); }
    Dendrite& getDendrite() { return dendrite_; }
    Axon& getAxon() { return axon_; }
};

/**
 * @brief Type-II Thin Unmyelinated Spiral Afferent (contacts multiple OHCs)
 */
class TypeIIAfferentNerve : public NerveConnection {
private:
    Dendrite dendrite_{};
    Axon axon_{false, 1.5f};

public:
    TypeIIAfferentNerve()
        : NerveConnection("Type-II Unmyelinated Spiral Afferent", true, false, 1.5f) {}

    bool stepTransmission(SynapticGap& synaptic_gap) override {
        dendrite_.sampleSynapse(synaptic_gap);
        return axon_.evaluateActionPotential(dendrite_.getPotential());
    }

    void reset() override {
        dendrite_.reset();
        axon_.reset();
    }

    bool didFire() const override { return axon_.didFireThisStep(); }
    float getPostsynapticPotential() const override { return dendrite_.getPotential(); }
};

/**
 * @brief Vestibular Calyx Nerve Terminal (envelops entire basolateral body of Type-I vestibular hair cells)
 */
class VestibularCalyxNerve : public NerveConnection {
private:
    Dendrite giant_calyx_dendrite_{};
    Axon calyx_axon_{true, 30.0f};

public:
    VestibularCalyxNerve()
        : NerveConnection("Vestibular Calyx Terminal (Scarpa's Ganglion)", true, true, 30.0f) {}

    bool stepTransmission(SynapticGap& synaptic_gap) override {
        giant_calyx_dendrite_.sampleSynapse(synaptic_gap);
        return calyx_axon_.evaluateActionPotential(giant_calyx_dendrite_.getPotential());
    }

    void reset() override {
        giant_calyx_dendrite_.reset();
        calyx_axon_.reset();
    }

    bool didFire() const override { return calyx_axon_.didFireThisStep(); }
    float getPostsynapticPotential() const override { return giant_calyx_dendrite_.getPotential(); }
};

/**
 * @brief Efferent Cholinergic Feedback Terminal (Medial Olivocochlear bundle to OHCs or vestibular cells)
 */
class EfferentFeedbackNerve : public NerveConnection {
private:
    float ach_release_uM_{0.0f};
    bool active_{false};

public:
    EfferentFeedbackNerve()
        : NerveConnection("Medial Olivocochlear Efferent Feedback", false, true, 18.0f) {}

    bool stepTransmission(SynapticGap& gap) override {
        // Efferent release modulates/hyperpolarizes target cell via alpha-9 ACh receptors
        if (active_) {
            ach_release_uM_ = 50.0f;
        } else {
            ach_release_uM_ = 0.0f;
        }
        return false;
    }

    void reset() override {
        ach_release_uM_ = 0.0f;
        active_ = false;
    }

    void setStimulateEfferent(bool state) { active_ = state; }
    bool didFire() const override { return active_; }
    float getPostsynapticPotential() const override { return ach_release_uM_; }
    float getAChRelease_uM() const { return ach_release_uM_; }
};
