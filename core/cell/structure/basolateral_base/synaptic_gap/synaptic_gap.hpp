#pragma once
#include <algorithm>
#include <cmath>

/**
 * @brief Synaptic Gap / Cleft between the hair cell basolateral ribbon synapse
 * and the spiral ganglion neuron postsynaptic dendrite terminal.
 */
class SynapticGap {
private:
    float cleft_width_nm_{20.0f};           // Synaptic cleft width (~20 nm)
    float glutamate_concentration_uM_{0.0f};// Instantaneous glutamate concentration (micromolar)
    float clearance_rate_{0.85f};           // Glial / neuronal transporter (EAAT) uptake rate per step
    float diffusion_loss_{0.10f};

public:
    SynapticGap() = default;

    /**
     * @brief Receive glutamate influx from presynaptic ribbon exocytosis
     */
    void flood(float released_glutamate_uM) {
        glutamate_concentration_uM_ += released_glutamate_uM;
    }

    /**
     * @brief Update neurotransmitter dynamics (diffusion and reuptake) over a time step
     */
    void stepDecay() {
        glutamate_concentration_uM_ *= (1.0f - (clearance_rate_ + diffusion_loss_));
        if (glutamate_concentration_uM_ < 0.001f) {
            glutamate_concentration_uM_ = 0.0f;
        }
    }

    float getGlutamateConcentration_uM() const {
        return glutamate_concentration_uM_;
    }

    void clear() {
        glutamate_concentration_uM_ = 0.0f;
    }
};