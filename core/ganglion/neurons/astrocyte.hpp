#pragma once
#include "ganglion/neurons/neuron_base.hpp"
#include "ganglion/neurons/peripherals/glial_endfoot.hpp"
#include "ganglion/neurons/receptors/purinergic_receptor.hpp"

/**
 * @brief Astrocyte: Star-shaped macroglial cell maintaining CNS homeostasis.
 * Ensheathes tripartite synapses, maintains the Blood-Brain Barrier (BBB) via perivascular end-feet,
 * buffers extracellular potassium [K+]o, and clears neurotransmitters.
 */
class Astrocyte : public NeuronBase {
private:
    float intracellular_ca_wave_uM_{0.1f}; // Intracellular calcium wave signaling
    float total_potassium_buffered_mM_{0.0f};

public:
    Astrocyte(const std::string& name = "Protoplasmic Astrocyte", const UVPoint& pos = UVPoint(0.0f, 0.0f))
        : NeuronBase(name, pos) {
        // 1. Perivascular End-Foot contacting blood capillary
        addPeripheral(std::make_shared<GlialEndfoot>("Capillary Perivascular End-Foot", true));

        // 2. Perisynaptic Glial Processes contacting tripartite synapses
        for (int p = 0; p < 4; ++p) {
            auto syn_foot = std::make_shared<GlialEndfoot>("Perisynaptic Process " + std::to_string(p + 1), false);
            syn_foot->addReceptor(std::make_shared<PurinergicReceptor>(4.0f));
            addPeripheral(syn_foot);
        }

        // Astrocytes are non-spiking glial cells
        setAxon(nullptr);
    }

    /**
     * @brief Spatial K+ buffering across the astrocyte syncytium
     */
    void bufferExtracellularPotassium(float extracellular_k_mM) {
        for (auto& p : peripherals_) {
            auto endfoot = std::dynamic_pointer_cast<GlialEndfoot>(p);
            if (endfoot) {
                endfoot->bufferExtracellularPotassium(extracellular_k_mM);
                total_potassium_buffered_mM_ += endfoot->getPotassiumBuffered();
            }
        }
    }

    /**
     * @brief Trigger calcium wave via purinergic ATP activation
     */
    void propagateCalciumWave(float atp_stimulus_uM) {
        if (atp_stimulus_uM > 1.0f) {
            intracellular_ca_wave_uM_ = std::min(5.0f, intracellular_ca_wave_uM_ + atp_stimulus_uM * 0.2f);
        }
    }

    float getCalciumWave() const { return intracellular_ca_wave_uM_; }
    float getTotalPotassiumBuffered() const { return total_potassium_buffered_mM_; }
};
