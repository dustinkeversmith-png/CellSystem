#pragma once
#include <string>

/**
 * @brief Nuclear receptor / transcription factor regulator in sensory hair cell
 */
class CellNucleusReceptor {
private:
    std::string factor_name_{"Atoh1"}; // Key transcription factor for hair cell differentiation & maintenance

public:
    CellNucleusReceptor() = default;
    explicit CellNucleusReceptor(const std::string& name) : factor_name_(name) {}

    const std::string& getName() const { return factor_name_; }
};