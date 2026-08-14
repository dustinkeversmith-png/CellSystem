#pragma once
#include "cell/cell.hpp"
#include "geometry/uv_coords.hpp"
#include <memory>
#include <string>

/**
 * @brief Fluent builder for constructing modular cells with arbitrary surfaces and nerve attachments.
 */
class CellBuilder {
private:
    std::string name_{"Custom Modular Cell"};
    UVPoint position_{0.0f, 0.0f};
    CellStructuralConfiguration config_{};
    std::vector<std::shared_ptr<CellStructuralComponent>> surfaces_{};
    std::shared_ptr<NerveConnection> nerve_{nullptr};

public:
    CellBuilder() = default;

    CellBuilder& named(const std::string& name) {
        name_ = name;
        return *this;
    }

    CellBuilder& withPosition(float u, float v) {
        position_ = UVPoint(u, v);
        return *this;
    }

    CellBuilder& withConfiguration(const CellStructuralConfiguration& config) {
        config_ = config;
        return *this;
    }

    /**
     * @brief Adds a ciliated apical surface with a stereocilia bundle
     */
    CellBuilder& withApicalHairSurface(
        const std::string& surface_name = "Apical Hair Surface",
        const UVBounds& bounds = UVBounds(0.0f, 0.8f, 1.0f, 1.0f),
        int cilia_count = 15,
        float base_height = 0.8f,
        float base_stiffness = 1.0f,
        float tip_link_k = 4.0f
    ) {
        auto apical = std::make_shared<CellApicalSurface>(surface_name, bounds);
        SteriociliaPatch patch;
        for (int j = 0; j < cilia_count; ++j) {
            float row_factor = static_cast<float>(j % 3 + 1) / 3.0f;
            Steriocilia cilia;
            cilia.setHeight(base_height * row_factor);
            cilia.setStiffness(base_stiffness / std::max(0.2f, row_factor));
            cilia.setPosition(static_cast<float>(j) / static_cast<float>(std::max(1, cilia_count - 1)), row_factor);
            cilia.attach(TipLink(tip_link_k));
            patch.attach(cilia);
        }
        apical->attach(patch);
        surfaces_.push_back(apical);
        return *this;
    }

    /**
     * @brief Adds a non-ciliated smooth apical cuticular surface
     */
    CellBuilder& withSmoothApicalSurface(
        const std::string& surface_name = "Smooth Cuticular Plate",
        const UVBounds& bounds = UVBounds(0.0f, 0.8f, 1.0f, 1.0f)
    ) {
        surfaces_.push_back(std::make_shared<SmoothApicalSurface>(surface_name, bounds));
        return *this;
    }

    /**
     * @brief Adds a lateral surface (e.g. prestin electromotility, phalangeal support, microvilli)
     */
    CellBuilder& withLateralSurface(
        CellLateralSurface::LateralSpecialization specialization,
        const std::string& surface_name = "Specialized Lateral Surface",
        const UVBounds& bounds = UVBounds(0.0f, 0.2f, 1.0f, 0.8f)
    ) {
        surfaces_.push_back(std::make_shared<CellLateralSurface>(specialization, surface_name, bounds));
        return *this;
    }

    /**
     * @brief Adds a basolateral active surface
     */
    CellBuilder& withBasalSurface(
        CellBasolateralSurface::BasalSpecialization specialization,
        const std::string& surface_name = "Basolateral Active Surface",
        const UVBounds& bounds = UVBounds(0.0f, 0.0f, 1.0f, 0.2f)
    ) {
        surfaces_.push_back(std::make_shared<CellBasolateralSurface>(specialization, surface_name, bounds));
        return *this;
    }

    /**
     * @brief Adds an arbitrary custom surface component
     */
    CellBuilder& withSurface(std::shared_ptr<CellStructuralComponent> surface) {
        if (surface) surfaces_.push_back(surface);
        return *this;
    }

    /**
     * @brief Attaches a neural connection
     */
    CellBuilder& withNerveConnection(std::shared_ptr<NerveConnection> nerve) {
        nerve_ = nerve;
        return *this;
    }

    /**
     * @brief Build and return the configured Cell
     */
    Cell build() {
        Cell cell(name_, position_);
        cell.setConfiguration(config_);
        for (auto& s : surfaces_) {
            cell.addSurface(s);
        }
        if (nerve_) {
            cell.setNerveConnection(nerve_);
        }
        return cell;
    }
};
