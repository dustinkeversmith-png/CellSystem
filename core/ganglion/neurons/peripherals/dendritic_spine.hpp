#pragma once
#include "peripheral_base.hpp"
#include <string>

/**
 * @brief Dendritic Spine (Mushroom, Thin, Stubby): Small micro-protrusion receiving individual synaptic inputs.
 */
class DendriticSpine : public PeripheralProcessBase {
public:
    enum class SpineType { Mushroom, Thin, Stubby, Filopodia };

private:
    SpineType type_{SpineType::Mushroom};
    float neck_resistance_Mohm_{50.0f}; // High spine neck electrical resistance

public:
    DendriticSpine() : PeripheralProcessBase("Mushroom Dendritic Spine", 1.5f, 0.4f) {}
    explicit DendriticSpine(SpineType type, const std::string& name = "Dendritic Spine")
        : PeripheralProcessBase(name, 1.5f, 0.4f), type_(type) {}

    DendriticSpine(const std::string& name, SpineType type = SpineType::Mushroom)
        : PeripheralProcessBase(name, 1.5f, 0.4f), type_(type) {}

    SpineType getSpineType() const { return type_; }
    float getNeckResistance() const { return neck_resistance_Mohm_; }
};
