#pragma once
#include "axon_base.hpp"
#include "nerve/axon/axon.hpp"

/**
 * @brief Heavily Myelinated Axon (A-alpha / A-beta / Corticospinal fibers):
 * Employs saltatory conduction between Nodes of Ranvier wrapped by Schwann cells or Oligodendrocytes.
 */
class MyelinatedAxon : public AxonBase {
private:
    std::vector<NodeOfRanvier> ranvier_nodes_{};
    std::vector<SchwannCell> schwann_internodes_{};

public:
    MyelinatedAxon(float velocity = 35.0f, float length_mm = 50.0f, float diameter_um = 8.0f)
        : AxonBase("Myelinated Fast Axon", velocity, length_mm, diameter_um) {
        ranvier_nodes_.resize(8);
        schwann_internodes_.resize(7);
    }

    size_t getNodeCount() const { return ranvier_nodes_.size(); }
};
