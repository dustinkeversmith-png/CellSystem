#pragma once
#include "cell/cell.hpp"
#include "geometry/uv_coords.hpp"
#include <memory>
#include <string>
#include <vector>

/**
 * @brief Fluent builder for constructing modular cells with arbitrary surfaces, attachments, and multiple nerves.
 */
class CellBuilder {
private:
    std::string name_{"Custom Modular Cell"};
    UVPoint position_{0.0f, 0.0f};
    CellStructuralConfiguration config_{};
    std::vector<std::shared_ptr<CellStructuralComponent>> surfaces_{};
    std::vector<std::pair<std::string, std::shared_ptr<NerveConnection>>> nerves_{};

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
        float base_height = 1.5f,
        float base_stiffness = 0.002f,
        float actin_density = 1.0f
    ) {
        auto apical = std::make_shared<CellApicalSurface>(surface_name, bounds);
        SteriociliaPatch patch(cilia_count, base_height * 0.6f, base_height * 1.4f, base_stiffness, actin_density);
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
     * @brief Adds a lateral surface with prestin electromotility
     */
    CellBuilder& withPrestinMotors(
        float motor_density = 10000.0f,
        const std::string& surface_name = "Prestin Electromotile Wall",
        const UVBounds& bounds = UVBounds(0.0f, 0.2f, 1.0f, 0.8f)
    ) {
        auto lateral = std::make_shared<CellLateralSurface>(surface_name, bounds);
        lateral->withElectromotileMotors(motor_density);
        surfaces_.push_back(lateral);
        return *this;
    }

    /**
     * @brief Adds a standard junctional lateral surface (supporting cells, pillar cells)
     */
    CellBuilder& withLateralSurface(
        const std::string& surface_name = "Standard Lateral Surface",
        const UVBounds& bounds = UVBounds(0.0f, 0.2f, 1.0f, 0.8f),
        const std::string& role = "lateral_junctional"
    ) {
        surfaces_.push_back(std::make_shared<CellLateralSurface>(surface_name, bounds, role));
        return *this;
    }

    /**
     * @brief Adds a glutamatergic presynaptic ribbon active zone
     */
    CellBuilder& withRibbonSynapse(
        const std::string& surface_name = "Basolateral Ribbon Active Zone",
        const UVBounds& bounds = UVBounds(0.0f, 0.0f, 1.0f, 0.2f)
    ) {
        auto basal = std::make_shared<CellBasolateralSurface>(surface_name, bounds);
        basal->withRibbonSynapse();
        surfaces_.push_back(basal);
        return *this;
    }

    /**
     * @brief Adds a vestibular calyx synaptic envelope
     */
    CellBuilder& withCalyxSynapse(
        const std::string& surface_name = "Basolateral Calyx Synapse",
        const UVBounds& bounds = UVBounds(0.0f, 0.0f, 1.0f, 0.2f)
    ) {
        auto basal = std::make_shared<CellBasolateralSurface>(surface_name, bounds);
        basal->withCalyxSynapse();
        surfaces_.push_back(basal);
        return *this;
    }

    /**
     * @brief Adds a cholinergic efferent inhibitory bouton
     */
    CellBuilder& withEfferentBouton(
        const std::string& surface_name = "Basolateral Efferent Bouton",
        const UVBounds& bounds = UVBounds(0.0f, 0.0f, 1.0f, 0.2f)
    ) {
        auto basal = std::make_shared<CellBasolateralSurface>(surface_name, bounds);
        basal->withEfferentBouton();
        surfaces_.push_back(basal);
        return *this;
    }

    /**
     * @brief Adds a non-innervated basement membrane anchor
     */
    CellBuilder& withBasalAnchor(
        const std::string& surface_name = "Basement Membrane Footplate",
        const UVBounds& bounds = UVBounds(0.0f, 0.0f, 1.0f, 0.2f)
    ) {
        auto basal = std::make_shared<CellBasolateralSurface>(surface_name, bounds);
        basal->withNonInnervatedAnchor();
        surfaces_.push_back(basal);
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
     * @brief Attaches a neural connection (can be called multiple times for multi-nerve innervation)
     */
    CellBuilder& withNerveConnection(std::shared_ptr<NerveConnection> nerve) {
        if (nerve) nerves_.emplace_back("primary", nerve);
        return *this;
    }

    CellBuilder& withNerveConnection(const std::string& name, std::shared_ptr<NerveConnection> nerve) {
        if (nerve) nerves_.emplace_back(name, nerve);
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
        for (auto& [n_name, nerve] : nerves_) {
            cell.addNerveConnection(n_name, nerve);
        }
        return cell;
    }
};
