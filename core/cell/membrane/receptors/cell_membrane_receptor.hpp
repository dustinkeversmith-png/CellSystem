#pragma once
#include <string>

/**
 * @brief Receptor on the hair cell plasma membrane (e.g. purinergic, efferent acetylcholine receptors)
 */
class CellMembraneReceptor {
private:
    std::string type_{"Alpha9Alpha10_nAChR"}; // Efferent cholinergic receptor for olivocochlear feedback
    float binding_affinity_{1.0f};
    bool bound_{false};

public:
    CellMembraneReceptor() = default;
    explicit CellMembraneReceptor(const std::string& type) : type_(type) {}

    void bindLigand(float concentration) {
        bound_ = (concentration > 0.1f);
    }

    bool isBound() const { return bound_; }
    const std::string& getType() const { return type_; }
};