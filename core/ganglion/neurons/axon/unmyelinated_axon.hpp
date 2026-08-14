#pragma once
#include "axon_base.hpp"

/**
 * @brief Thin Unmyelinated Axon (C-fibers / Type-II auditory fibers / autonomic postganglionic axons):
 * Propagates action potentials continuously with slow conduction velocity (0.5 - 2.0 m/s).
 */
class UnmyelinatedAxon : public AxonBase {
public:
    UnmyelinatedAxon(float velocity = 1.2f, float length_mm = 5.0f, float diameter_um = 0.5f)
        : AxonBase("Unmyelinated Slow Axon (C-Fiber)", velocity, length_mm, diameter_um) {}
};
