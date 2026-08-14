#pragma once
#include "geometry/uv_coords.hpp"
#include "math/uv_math.hpp"
#include "cell/structure/component_attributes.hpp"
#include <string>
#include <vector>
#include <unordered_map>
#include <memory>
#include <algorithm>
#include <iostream>

/**
 * @brief Unified composite base class for all cellular surfaces, structural components, and attachments.
 * Implements a recursive composite tree where surfaces can contain modular attachments.
 */
class CellStructuralComponent : public std::enable_shared_from_this<CellStructuralComponent> {
protected:
    std::string surface_name_{"Generic Component"};
    UVBounds surface_bounds_{0.0f, 0.0f, 1.0f, 1.0f};
    ComponentAttributes attributes_{"custom"};

    // Typed attachment map: attachments_[type][name] = shared_ptr<CellStructuralComponent>
    std::unordered_map<std::string, std::unordered_map<std::string, std::shared_ptr<CellStructuralComponent>>> attachments_{};

public:
    CellStructuralComponent() = default;
    explicit CellStructuralComponent(
        const std::string& name,
        const UVBounds& bounds = UVBounds(0.0f, 0.0f, 1.0f, 1.0f),
        const std::string& role = "custom"
    ) : surface_name_(name), surface_bounds_(bounds), attributes_(role) {}

    virtual ~CellStructuralComponent() = default;

    virtual void setSurface(float min_u, float min_v, float max_u, float max_v) {
        surface_bounds_ = UVBounds(min_u, min_v, max_u, max_v);
    }

    const UVBounds& getSurfaceBounds() const { return surface_bounds_; }
    const std::string& getSurfaceName() const { return surface_name_; }
    void setSurfaceName(const std::string& name) { surface_name_ = name; }

    ComponentAttributes& getAttributes() { return attributes_; }
    const ComponentAttributes& getAttributes() const { return attributes_; }
    void setAttributes(const ComponentAttributes& attr) { attributes_ = attr; }

    // ==========================================
    // Composite Attachment Management
    // ==========================================

    virtual void attach(const std::string& type, const std::string& name, std::shared_ptr<CellStructuralComponent> component) {
        if (component) {
            attachments_[type][name] = component;
        }
    }

    virtual void attach(std::shared_ptr<CellStructuralComponent> component) {
        if (component) {
            std::string type = component->getAttributes().getCategory();
            if (type.empty()) type = "attachment";
            attachments_[type][component->getSurfaceName()] = component;
        }
    }

    std::shared_ptr<CellStructuralComponent> getAttachment(const std::string& type, const std::string& name) const {
        auto type_it = attachments_.find(type);
        if (type_it != attachments_.end()) {
            auto name_it = type_it->second.find(name);
            if (name_it != type_it->second.end()) {
                return name_it->second;
            }
        }
        return nullptr;
    }

    const std::unordered_map<std::string, std::shared_ptr<CellStructuralComponent>>* getAttachmentsOfType(const std::string& type) const {
        auto it = attachments_.find(type);
        if (it != attachments_.end()) {
            return &(it->second);
        }
        return nullptr;
    }

    const std::unordered_map<std::string, std::unordered_map<std::string, std::shared_ptr<CellStructuralComponent>>>& getAttachmentMap() const {
        return attachments_;
    }

    bool hasAttachmentType(const std::string& type) const {
        return attachments_.find(type) != attachments_.end() && !attachments_.find(type)->second.empty();
    }

    // ==========================================
    // Recursive Sensory & Mechanotransduction Queries
    // ==========================================

    virtual bool hasHairs() const {
        if (hasAttachmentType("steriocilia_patch") || hasAttachmentType("steriocilia")) {
            for (const auto& [type, group] : attachments_) {
                for (const auto& [name, comp] : group) {
                    if (comp && comp->hasHairs()) return true;
                }
            }
        }
        return false;
    }

    virtual size_t getHairCount() const {
        size_t total = 0;
        for (const auto& [type, group] : attachments_) {
            for (const auto& [name, comp] : group) {
                if (comp) total += comp->getHairCount();
            }
        }
        return total;
    }

    virtual size_t getHairCount(const std::string& name) const {
        auto patch = getAttachment("steriocilia_patch", name);
        if (patch) return patch->getHairCount();
        return 0;
    }

    virtual void deflect(const UVZFunction& uvz_func) {
        for (auto& [type, group] : attachments_) {
            for (auto& [name, comp] : group) {
                if (comp) comp->deflect(uvz_func);
            }
        }
    }

    virtual float computeConductance_nS() const {
        float total_g = 0.0f;
        for (const auto& [type, group] : attachments_) {
            for (const auto& [name, comp] : group) {
                if (comp) total_g += comp->computeConductance_nS();
            }
        }
        return total_g;
    }

    virtual float computeTransductionCurrent_pA(float driving_force_mV) const {
        float total_i = 0.0f;
        for (const auto& [type, group] : attachments_) {
            for (const auto& [name, comp] : group) {
                if (comp) total_i += comp->computeTransductionCurrent_pA(driving_force_mV);
            }
        }
        return total_i;
    }

    // ==========================================
    // Voltage Gating, Electromotility & Exocytosis
    // ==========================================

    virtual void updateVoltage(float voltage_mV) {
        for (auto& [type, group] : attachments_) {
            for (auto& [name, comp] : group) {
                if (comp) comp->updateVoltage(voltage_mV);
            }
        }
    }

    virtual void updateElectromotility(float membrane_potential_mV) {
        for (auto& [type, group] : attachments_) {
            for (auto& [name, comp] : group) {
                if (comp) comp->updateElectromotility(membrane_potential_mV);
            }
        }
    }

    virtual float getMechanicalStrain_nm() const {
        float total_strain = 0.0f;
        for (const auto& [type, group] : attachments_) {
            for (const auto& [name, comp] : group) {
                if (comp) total_strain += comp->getMechanicalStrain_nm();
            }
        }
        return total_strain;
    }

    virtual float triggerExocytosis(float ca_current_pA) {
        float released = 0.0f;
        for (auto& [type, group] : attachments_) {
            for (auto& [name, comp] : group) {
                if (comp) released += comp->triggerExocytosis(ca_current_pA);
            }
        }
        return released;
    }

    virtual void reset() {
        for (auto& [type, group] : attachments_) {
            for (auto& [name, comp] : group) {
                if (comp) comp->reset();
            }
        }
    }
};