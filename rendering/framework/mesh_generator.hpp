#pragma once

#include "mesh_generator_base.hpp"
#include "render_types.hpp"
#include "render_math.hpp"
#include "cell/cell.hpp"
#include "math/uv_math.hpp"

#include <cmath>
#include <vector>
#include <memory>
#include <algorithm>
#include <iostream>

namespace RenderEngine {

/**
 * @brief Concrete Modular Cell Mesh Generator inheriting from MeshGeneratorBase.
 * Investigates surfaces, attachments, organelle states, and execution checklist
 * to automatically generate all 3D mesh components for a modular Cell.
 */
class CellMeshGenerator : public MeshGeneratorBase {
public:
    CellMeshGenerator() = default;

    /**
     * @brief Investigates cell structure, runs the generation checklist, and outputs all scene meshes
     */
    std::vector<RenderMesh> generate(
        const Cell& cell,
        const UVZFunction& deflection_field = UVZFunction::Uniform(0.0f)
    ) override {
        std::vector<RenderMesh> result;
        CellInspectionReport report = inspectCell(cell);

        float height = cell.getCellLength_um();
        float diameter = cell.getCellDiameter_um();
        float radius = diameter * 0.5f;

        // Pass 1: Soma Membrane Mesh
        if (checklist_.generate_soma) {
            result.push_back(generateSomaCylinder(cell, checklist_.u_segments, checklist_.v_segments));
        }

        // Pass 2: Apical Cuticular Plate (Auto-detected if cell has apical surface)
        if (checklist_.generate_cuticular_plate && report.has_apical_hair_bundle) {
            result.push_back(generateCuticularPlate(cell, checklist_.u_segments));
        }

        // Pass 3: Apical Stereocilia Bundle (Auto-detected if cell has stereocilia)
        if (checklist_.generate_stereocilia_hairs && report.stereocilia_count > 0) {
            RenderMesh hairs = generateStereociliaBundle(cell, deflection_field);
            if (hairs.getVertexCount() > 0) {
                result.push_back(hairs);
            }
        }

        // Pass 4: Internal Nucleus (State-aware: intact vs disassembled)
        if (checklist_.generate_nucleus && report.has_nucleus) {
            result.push_back(generateNucleusSphere(cell, radius * 0.60f, checklist_.nucleus_rings, checklist_.nucleus_sectors));
        }

        // Pass 5: Basal Ribbon Synapse Zone (Auto-detected if synaptic zone present)
        if (checklist_.generate_synaptic_active_zones && report.has_synaptic_ribbon_zone) {
            result.push_back(generateSynapticZoneDisc(cell));
        }

        // Pass 6: Mitochondria Network (Optional Bioenergetic Pass)
        if (checklist_.generate_mitochondria_network) {
            result.push_back(generateMitochondriaNetworkMesh(cell));
        }

        return result;
    }

    // =========================================================================
    // Modular Generation Subroutines
    // =========================================================================

    static RenderMesh generateSomaCylinder(const Cell& cell, int u_segments = 32, int v_segments = 20) {
        RenderMesh mesh("Cell Soma Membrane");
        float radius = cell.getCellDiameter_um() * 0.5f;
        float height = cell.getCellLength_um();

        for (int j = 0; j <= v_segments; ++j) {
            float v = static_cast<float>(j) / static_cast<float>(v_segments);
            float z = v * height;

            for (int i = 0; i <= u_segments; ++i) {
                float u = static_cast<float>(i) / static_cast<float>(u_segments);
                float theta = u * 2.0f * 3.1415926535f;

                float nx = std::cos(theta);
                float ny = std::sin(theta);
                float nz = 0.0f;

                float x = radius * nx;
                float y = radius * ny;

                // Color gradient: Basal (amber) -> Lateral (cyan) -> Apical (gold)
                float r = 0.15f + 0.70f * v;
                float g = 0.60f + 0.25f * (1.0f - v);
                float b = 0.85f - 0.60f * v;

                mesh.addVertex({x, y, z, nx, ny, nz, u, v, r, g, b, 0.85f});
            }
        }

        for (int j = 0; j < v_segments; ++j) {
            for (int i = 0; i < u_segments; ++i) {
                unsigned int row1 = j * (u_segments + 1);
                unsigned int row2 = (j + 1) * (u_segments + 1);

                mesh.addTriangle(row1 + i, row2 + i, row1 + i + 1);
                mesh.addTriangle(row1 + i + 1, row2 + i, row2 + i + 1);
            }
        }

        return mesh;
    }

    static RenderMesh generateNucleusSphere(const Cell& cell, float nucleus_radius_um = 3.2f, int rings = 16, int sectors = 24) {
        RenderMesh mesh("Cell Nucleus");
        float center_z = cell.getCellLength_um() * 0.40f;

        bool is_intact = cell.getNucleus().getEnvelope().isIntact();
        float alpha = is_intact ? 0.95f : 0.25f;

        for (int r = 0; r <= rings; ++r) {
            float phi = 3.1415926535f * static_cast<float>(r) / static_cast<float>(rings);
            float sp = std::sin(phi);
            float cp = std::cos(phi);

            for (int s = 0; s <= sectors; ++s) {
                float theta = 2.0f * 3.1415926535f * static_cast<float>(s) / static_cast<float>(sectors);
                float st = std::sin(theta);
                float ct = std::cos(theta);

                float nx = sp * ct;
                float ny = sp * st;
                float nz = cp;

                float x = nucleus_radius_um * nx;
                float y = nucleus_radius_um * ny;
                float z = center_z + nucleus_radius_um * nz;

                // Deep Purple / Violet nuclear envelope
                mesh.addVertex({x, y, z, nx, ny, nz, static_cast<float>(s)/sectors, static_cast<float>(r)/rings, 0.70f, 0.20f, 0.85f, alpha});
            }
        }

        for (int r = 0; r < rings; ++r) {
            for (int s = 0; s < sectors; ++s) {
                unsigned int row1 = r * (sectors + 1);
                unsigned int row2 = (r + 1) * (sectors + 1);

                mesh.addTriangle(row1 + s, row2 + s, row1 + s + 1);
                mesh.addTriangle(row1 + s + 1, row2 + s, row2 + s + 1);
            }
        }

        return mesh;
    }

    static RenderMesh generateCuticularPlate(const Cell& cell, int segments = 32) {
        RenderMesh mesh("Apical Cuticular Plate");
        float radius = cell.getCellDiameter_um() * 0.48f;
        float z = cell.getCellLength_um();

        unsigned int center_idx = static_cast<unsigned int>(mesh.getVertexCount());
        mesh.addVertex({0.0f, 0.0f, z, 0.0f, 0.0f, 1.0f, 0.5f, 0.5f, 0.90f, 0.80f, 0.30f, 1.0f});

        for (int i = 0; i <= segments; ++i) {
            float theta = i * 2.0f * 3.1415926535f / static_cast<float>(segments);
            float x = radius * std::cos(theta);
            float y = radius * std::sin(theta);
            float u = 0.5f + 0.5f * std::cos(theta);
            float v = 0.5f + 0.5f * std::sin(theta);

            mesh.addVertex({x, y, z, 0.0f, 0.0f, 1.0f, u, v, 0.85f, 0.75f, 0.25f, 1.0f});
        }

        for (int i = 1; i <= segments; ++i) {
            mesh.addTriangle(center_idx, center_idx + i, center_idx + i + 1);
        }

        return mesh;
    }

    static RenderMesh generateStereociliaBundle(const Cell& cell, const UVZFunction& deflection_field) {
        RenderMesh mesh("Apical Stereocilia Bundle");
        float soma_height = cell.getCellLength_um();
        float plate_radius = cell.getCellDiameter_um() * 0.45f;

        auto apical = cell.getPrimaryApicalSurface();
        if (!apical) return mesh;

        auto patches = apical->getAttachmentsOfType("steriocilia_patch");
        if (!patches) return mesh;

        for (const auto& [pname, pcomp] : *patches) {
            auto patch = std::dynamic_pointer_cast<SteriociliaPatch>(pcomp);
            if (!patch) continue;

            auto cilia_map = patch->getAttachmentsOfType("steriocilia");
            if (!cilia_map) continue;

            for (const auto& [cname, ccomp] : *cilia_map) {
                auto cilia = std::dynamic_pointer_cast<Steriocilia>(ccomp);
                if (!cilia) continue;

                UVPoint uv = cilia->getRelativePosition();
                float cilia_h = cilia->getHeight();
                float cilia_r = 0.16f;

                float base_x = (uv.u * 2.0f - 1.0f) * plate_radius;
                float base_y = (uv.v * 2.0f - 1.0f) * plate_radius;
                float base_z = soma_height;

                float disp = deflection_field.evaluate(uv.u, uv.v, 1.0f);
                float tip_x = base_x + disp * 1.5f;
                float tip_y = base_y;
                float tip_z = base_z + cilia_h;

                unsigned int base_idx = static_cast<unsigned int>(mesh.getVertexCount());
                for (int k = 0; k < 4; ++k) {
                    float angle = k * 1.5707963f;
                    float dx = cilia_r * std::cos(angle);
                    float dy = cilia_r * std::sin(angle);

                    mesh.addVertex({base_x + dx, base_y + dy, base_z, dx, dy, 0.0f, uv.u, uv.v, 0.95f, 0.85f, 0.20f, 1.0f});
                    mesh.addVertex({tip_x + dx, tip_y + dy, tip_z, dx, dy, 0.0f, uv.u, uv.v, 1.0f, 0.95f, 0.40f, 1.0f});
                }

                for (unsigned int f = 0; f < 4; ++f) {
                    unsigned int b0 = base_idx + f * 2;
                    unsigned int t0 = base_idx + f * 2 + 1;
                    unsigned int b1 = base_idx + ((f + 1) % 4) * 2;
                    unsigned int t1 = base_idx + ((f + 1) % 4) * 2 + 1;

                    mesh.addTriangle(b0, t0, b1);
                    mesh.addTriangle(b1, t0, t1);
                }
            }
        }

        return mesh;
    }

    static RenderMesh generateSynapticZoneDisc(const Cell& cell, int segments = 24) {
        RenderMesh mesh("Basal Synaptic Active Zone");
        float radius = cell.getCellDiameter_um() * 0.40f;
        float z = 0.5f;

        unsigned int center_idx = static_cast<unsigned int>(mesh.getVertexCount());
        mesh.addVertex({0.0f, 0.0f, z, 0.0f, 0.0f, -1.0f, 0.5f, 0.5f, 0.90f, 0.35f, 0.20f, 1.0f});

        for (int i = 0; i <= segments; ++i) {
            float theta = i * 2.0f * 3.1415926535f / static_cast<float>(segments);
            float x = radius * std::cos(theta);
            float y = radius * std::sin(theta);
            mesh.addVertex({x, y, z, 0.0f, 0.0f, -1.0f, 0.5f + 0.5f*std::cos(theta), 0.5f + 0.5f*std::sin(theta), 0.80f, 0.25f, 0.15f, 1.0f});
        }

        for (int i = 1; i <= segments; ++i) {
            mesh.addTriangle(center_idx, center_idx + i, center_idx + i + 1);
        }

        return mesh;
    }

    static RenderMesh generateMitochondriaNetworkMesh(const Cell& cell) {
        RenderMesh mesh("Mitochondrial Network");
        float z_base = cell.getCellLength_um() * 0.25f;
        size_t count = cell.getNucleus().getMitochondriaNetwork().size();

        for (size_t i = 0; i < count; ++i) {
            float angle = i * (2.0f * 3.1415926535f / count);
            float x = 2.0f * std::cos(angle);
            float y = 2.0f * std::sin(angle);
            float z = z_base + (i % 2) * 4.0f;

            unsigned int base_idx = static_cast<unsigned int>(mesh.getVertexCount());
            mesh.addVertex({x - 0.5f, y, z, 0, 0, 1, 0, 0, 0.2f, 0.85f, 0.4f, 1.0f});
            mesh.addVertex({x + 0.5f, y, z, 0, 0, 1, 1, 0, 0.2f, 0.85f, 0.4f, 1.0f});
            mesh.addVertex({x, y + 0.8f, z + 0.5f, 0, 0, 1, 0.5f, 1, 0.3f, 0.95f, 0.5f, 1.0f});

            mesh.addTriangle(base_idx, base_idx + 1, base_idx + 2);
        }

        return mesh;
    }

    static RenderMesh generateUVZParametricSurface(
        const UVZFunction& uvz_field,
        const UVBounds& bounds = UVBounds(0.0f, 0.0f, 1.0f, 1.0f),
        int u_steps = 25,
        int v_steps = 25,
        float scale_xy = 20.0f,
        float scale_disp = 10.0f
    ) {
        RenderMesh mesh("UVZ Parametric Displacement Surface");

        for (int j = 0; j <= v_steps; ++j) {
            float v = bounds.min_v + (bounds.max_v - bounds.min_v) * (static_cast<float>(j) / v_steps);
            float y = (v - 0.5f) * scale_xy;

            for (int i = 0; i <= u_steps; ++i) {
                float u = bounds.min_u + (bounds.max_u - bounds.min_u) * (static_cast<float>(i) / u_steps);
                float x = (u - 0.5f) * scale_xy;

                float disp = uvz_field.evaluate(u, v, 0.5f);
                float z = disp * scale_disp;

                float norm_disp = std::clamp(disp / 1.0f, 0.0f, 1.0f);
                float r = norm_disp;
                float g = 1.0f - 0.5f * norm_disp;
                float b = 1.0f - norm_disp;

                mesh.addVertex({x, y, z, 0.0f, 0.0f, 1.0f, u, v, r, g, b, 0.90f});
            }
        }

        for (int j = 0; j < v_steps; ++j) {
            for (int i = 0; i < u_steps; ++i) {
                unsigned int row1 = j * (u_steps + 1);
                unsigned int row2 = (j + 1) * (u_steps + 1);

                mesh.addTriangle(row1 + i, row2 + i, row1 + i + 1);
                mesh.addTriangle(row1 + i + 1, row2 + i, row2 + i + 1);
            }
        }

        return mesh;
    }
};

// Convenient alias
using MeshGenerator = CellMeshGenerator;

} // namespace RenderEngine
