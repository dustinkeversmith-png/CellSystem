#pragma once
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>

/**
 * @brief Dynamic attributes and metadata descriptor for components and surfaces using string-based roles and tags.
 */
class ComponentAttributes {
private:
    std::string role_{"custom"}; // e.g. "primary_apical", "primary_synaptic", "lateral_electromotile", "basal_anchor", etc.
    int priority_{10};          // Lower value = higher priority (e.g. 0 = highest priority)
    std::string category_{"surface"}; // e.g. "apical_surface", "lateral_surface", "basolateral_surface", "attachment"
    std::vector<std::string> tags_{};
    std::unordered_map<std::string, float> parameters_{};

public:
    ComponentAttributes() = default;
    explicit ComponentAttributes(const std::string& role, int priority = 10, const std::string& cat = "surface")
        : role_(role), priority_(priority), category_(cat) {}

    void setRole(const std::string& r) { role_ = r; }
    const std::string& getRole() const { return role_; }
    const std::string& getRoleString() const { return role_; }

    void setPriority(int p) { priority_ = p; }
    int getPriority() const { return priority_; }

    void setCategory(const std::string& cat) { category_ = cat; }
    const std::string& getCategory() const { return category_; }

    void addTag(const std::string& tag) {
        if (std::find(tags_.begin(), tags_.end(), tag) == tags_.end()) {
            tags_.push_back(tag);
        }
    }

    bool hasTag(const std::string& tag) const {
        return std::find(tags_.begin(), tags_.end(), tag) != tags_.end();
    }

    void setParameter(const std::string& key, float val) {
        parameters_[key] = val;
    }

    float getParameter(const std::string& key, float default_val = 0.0f) const {
        auto it = parameters_.find(key);
        return (it != parameters_.end()) ? it->second : default_val;
    }
};
