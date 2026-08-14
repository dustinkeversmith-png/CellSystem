#pragma once
#include "ganglion/neurons/neuron_base.hpp"
#include "ganglion/neurons/peripherals/microglial_tentacle.hpp"
#include "ganglion/neurons/receptors/purinergic_receptor.hpp"

/**
 * @brief Microglia: Resident immune macrophage and surveillance cell of the CNS.
 * In the resting state, dynamic ramified tentacles survey neural parenchyma.
 * Senses ATP injury gradients and transitions into an activated amoeboid phagocytic state.
 */
class Microglia : public NeuronBase {
public:
    enum class ActivationState {
        Ramified_Surveillance, // Resting branched state
        Primed_Reactive,       // Intermediate reactive state
        Amoeboid_Phagocytic    // Fully activated migratory phagocyte
    };

private:
    ActivationState state_{ActivationState::Ramified_Surveillance};
    float phagocytosed_debris_particles_{0.0f};

public:
    Microglia(const std::string& name = "Resident Microglial Cell", const UVPoint& pos = UVPoint(0.0f, 0.0f))
        : NeuronBase(name, pos) {
        // 6 Highly ramified surveillance tentacles
        for (int t = 0; t < 6; ++t) {
            addPeripheral(std::make_shared<MicroglialTentacle>("Surveillance Tentacle " + std::to_string(t + 1)));
        }

        // Microglia are non-spiking immune cells
        setAxon(nullptr);
    }

    /**
     * @brief Process extracellular injury/ATP gradient
     */
    void senseInjuryAndActivate(float extracellular_atp_uM) {
        for (auto& p : peripherals_) {
            auto tentacle = std::dynamic_pointer_cast<MicroglialTentacle>(p);
            if (tentacle) {
                tentacle->senseInjuryGradient(extracellular_atp_uM);
            }
        }

        if (extracellular_atp_uM > 25.0f) {
            state_ = ActivationState::Amoeboid_Phagocytic;
            phagocytosed_debris_particles_ += extracellular_atp_uM * 0.5f;
        } else if (extracellular_atp_uM > 5.0f) {
            state_ = ActivationState::Primed_Reactive;
        } else {
            state_ = ActivationState::Ramified_Surveillance;
        }
    }

    ActivationState getState() const { return state_; }
    float getPhagocytosedDebris() const { return phagocytosed_debris_particles_; }
};
