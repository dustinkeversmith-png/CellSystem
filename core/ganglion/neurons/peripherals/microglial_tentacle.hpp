#pragma once
#include "peripheral_base.hpp"
#include "ganglion/neurons/receptors/purinergic_receptor.hpp"
#include <string>
#include <memory>

/**
 * @brief Microglial Ramified Surveillance Tentacle / Lamellipodium:
 * Highly motile process continuously probing the neural parenchyma for ATP danger signals.
 */
class MicroglialTentacle : public PeripheralProcessBase {
private:
    float extension_velocity_um_min_{1.5f}; // Rapid process extension toward injury (~1-2 um/min)
    float detected_atp_signal_uM_{0.0f};
    bool is_engulfing_debris_{false};

public:
    MicroglialTentacle() : PeripheralProcessBase("Microglial Surveillance Tentacle", 50.0f, 1.2f) {
        addReceptor(std::make_shared<PurinergicReceptor>());
    }

    explicit MicroglialTentacle(const std::string& name, float length_um = 50.0f, float diameter_um = 1.2f)
        : PeripheralProcessBase(name, length_um, diameter_um) {
        addReceptor(std::make_shared<PurinergicReceptor>());
    }

    /**
     * @brief Senses extracellular ATP gradient and extends process towards the focus of injury
     */
    void senseInjuryGradient(float extracellular_atp_uM) {
        detected_atp_signal_uM_ = extracellular_atp_uM;
        receiveSynapse(extracellular_atp_uM);

        if (extracellular_atp_uM > 10.0f) {
            length_um_ += extension_velocity_um_min_ * 5.0f; // Rapid chemotactic extension
            is_engulfing_debris_ = true;
        }
    }

    void reset() override {
        PeripheralProcessBase::reset();
        detected_atp_signal_uM_ = 0.0f;
        is_engulfing_debris_ = false;
        length_um_ = 50.0f;
    }

    float getDetectedATPSignal() const { return detected_atp_signal_uM_; }
    bool isEngulfingDebris() const { return is_engulfing_debris_; }
};
