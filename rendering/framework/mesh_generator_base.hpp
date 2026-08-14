#pragma once

#include "render_types.hpp"
#include "render_math.hpp"
#include "cell/cell.hpp"
#include "math/uv_math.hpp"

#include <vector>
#include <string>
#include <memory>
#include <iostream>
#include <unordered_map>
#include <algorithm>

namespace RenderEngine {

/**
 * @brief Configuration checklist controlling which cellular organelles, surfaces, and features are generated.
 */
struct GenerationChecklist {
    bool generate_soma{true};
    bool generate_nucleus{true};
    bool generate_cuticular_plate{true};
    bool generate_stereocilia_hairs{true};
    bool generate_lateral_specializations{true};
    bool generate_synaptic_active_zones{true};
    bool generate_mitochondria_network{false};
    bool generate_nerve_terminals{true};

    // Level of Detail (LOD) settings
    int u_segments{32};
    int v_segments{20};
    int hair_radial_segments{4};
    int nucleus_rings{16};
    int nucleus_sectors{24};
};

/**
 * @brief Diagnostic report produced when a MeshGenerator inspects a Cell's modular topology.
 */
struct CellInspectionReport {
    std::string cell_name;
    std::string cell_type;
    float height_um{0.0f};
    float diameter_um{0.0f};
    size_t surface_count{0};
    size_t stereocilia_count{0};
    size_t nerve_connection_count{0};
    bool has_nucleus{false};
    bool is_nuclear_envelope_intact{true};
    bool has_apical_hair_bundle{false};
    bool has_electromotile_lateral_wall{false};
    bool has_synaptic_ribbon_zone{false};
    std::vector<std::string> detected_attachment_types{};

    void print() const {
        std::cout << "--- [Cell Topology Inspection Report] ---\n";
        std::cout << "  - Name: " << cell_name << " (" << cell_type << ")\n";
        std::cout << "  - Soma Dimensions: Height = " << height_um << " um, Diameter = " << diameter_um << " um\n";
        std::cout << "  - Surfaces Detected: " << surface_count << " attached surfaces\n";
        std::cout << "  - Stereocilia Hairs: " << stereocilia_count << (has_apical_hair_bundle ? " (Apical Bundle Detected)" : "") << "\n";
        std::cout << "  - Lateral Wall: " << (has_electromotile_lateral_wall ? "Electromotile Prestin Motor Matrix" : "Standard Junctional") << "\n";
        std::cout << "  - Basal Synapse: " << (has_synaptic_ribbon_zone ? "Active Ribbon Synapse Zone" : "Standard Basal Zone") << "\n";
        std::cout << "  - Nuclear Organelle: " << (has_nucleus ? (is_nuclear_envelope_intact ? "Intact Interphase Nucleus" : "Mitotic Disassembled Nucleus") : "Anucleated") << "\n";
        std::cout << "  - Innervating Nerves: " << nerve_connection_count << " nerve connections\n";
        std::cout << "-----------------------------------------\n";
    }
};

/**
 * @brief Abstract Base Class for Modular Mesh Generators.
 * Subclasses inspect cellular structures, surfaces, attachments, and settings,
 * then execute a checklist of modular generation passes.
 */
class MeshGeneratorBase {
protected:
    GenerationChecklist checklist_{};
    CellInspectionReport last_report_{};

public:
    virtual ~MeshGeneratorBase() = default;

    /**
     * @brief Inspects cell surfaces, roles, attachments, and organelles to generate a structural report
     */
    virtual CellInspectionReport inspectCell(const Cell& cell) {
        CellInspectionReport report;
        report.cell_name = cell.getName();
        report.cell_type = cell.getConfig().cell_type;
        report.height_um = cell.getCellLength_um();
        report.diameter_um = cell.getCellDiameter_um();
        report.surface_count = cell.getSurfaceCount();
        report.stereocilia_count = cell.getTotalHairCount();
        report.nerve_connection_count = cell.getNerveConnectionCount();
        report.has_nucleus = true;
        report.is_nuclear_envelope_intact = cell.getNucleus().getEnvelope().isIntact();

        // Inspect surfaces
        for (const auto& surf : cell.getSurfaces()) {
            if (!surf) continue;
            std::string role = surf->getAttributes().getRoleString();

            if (role == "primary_apical" || surf->hasAttachmentType("steriocilia_patch") || surf->hasAttachmentType("steriocilia")) {
                report.has_apical_hair_bundle = true;
            }
            if (role == "lateral_electromotile" || surf->hasAttachmentType("prestin_motors")) {
                report.has_electromotile_lateral_wall = true;
            }
            if (role == "primary_synaptic" || surf->hasAttachmentType("synaptic_gap") || surf->hasAttachmentType("ribbon_synapse")) {
                report.has_synaptic_ribbon_zone = true;
            }

            for (const auto& [atype, amap] : surf->getAttachmentMap()) {
                report.detected_attachment_types.push_back(atype);
            }
        }

        last_report_ = report;
        return report;
    }

    /**
     * @brief Generates complete composite scene geometry for a Cell under an optional UVZ deflection field
     */
    virtual std::vector<RenderMesh> generate(
        const Cell& cell,
        const UVZFunction& deflection_field = UVZFunction::Uniform(0.0f)
    ) = 0;

    GenerationChecklist& getChecklist() { return checklist_; }
    const GenerationChecklist& getChecklist() const { return checklist_; }
    void setChecklist(const GenerationChecklist& cl) { checklist_ = cl; }
    const CellInspectionReport& getLastReport() const { return last_report_; }
};

} // namespace RenderEngine
