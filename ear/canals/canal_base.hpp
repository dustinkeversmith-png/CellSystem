#pragma once
#include <string>
#include <memory>
#include "fluid/fluid.hpp"
#include "ducts/duct_base.hpp"

/**
 * @brief Abstract base class for the rigid bony canals (Bony Labyrinth).
 * Houses the soft membranous duct surrounded by Perilymph.
 */
class CanalBase {
protected:
    std::string name_{"Generic Bony Canal"};
    float outer_radius_mm_{0.8f};     // Bony shell radius (~0.8 mm)
    float length_mm_{20.0f};          // Length of the bony canal
    Perilymph perilymph_{};           // CSF-like perilymph (0 mV, high Na+)
    std::shared_ptr<DuctBase> enclosed_duct_{nullptr};

public:
    CanalBase() = default;
    explicit CanalBase(const std::string& name, float outer_radius_mm = 0.8f, float length_mm = 20.0f)
        : name_(name), outer_radius_mm_(outer_radius_mm), length_mm_(length_mm) {}
    virtual ~CanalBase() = default;

    const std::string& getName() const { return name_; }
    float getOuterRadius() const { return outer_radius_mm_; }
    float getLength() const { return length_mm_; }
    Perilymph& getPerilymph() { return perilymph_; }
    const Perilymph& getPerilymph() const { return perilymph_; }

    void setEnclosedDuct(std::shared_ptr<DuctBase> duct) {
        enclosed_duct_ = duct;
    }

    std::shared_ptr<DuctBase> getEnclosedDuct() const {
        return enclosed_duct_;
    }
};
