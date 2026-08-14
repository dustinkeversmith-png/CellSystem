#pragma once
#include <string>
#include <memory>
#include "geometry/uv_coords.hpp"
#include "fluid/fluid.hpp"

/**
 * @brief Abstract base class for vestibular sacs (Utricle, Saccule, Endolymphatic Sac).
 */
class SacBase {
protected:
    std::string name_{"Vestibular Sac"};
    float volume_mm3_{12.0f};
    Endolymph endolymph_{80.0f};

public:
    SacBase() = default;
    explicit SacBase(const std::string& name, float volume_mm3 = 12.0f)
        : name_(name), volume_mm3_(volume_mm3) {}
    virtual ~SacBase() = default;

    const std::string& getName() const { return name_; }
    float getVolume() const { return volume_mm3_; }
    Endolymph& getEndolymph() { return endolymph_; }
    const Endolymph& getEndolymph() const { return endolymph_; }
};
