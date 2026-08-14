#pragma once
#include <string>
#include <cmath>
#include <algorithm>
#include <functional>
#include <iostream>
#include <memory>

/**
 * @brief 3D point in normalized UV-Z space (U in [0,1], V in [0,1], Z in [0,1])
 */
struct UVZPoint {
    float u{0.0f}; // Transverse / Tonotopic coordinate
    float v{0.0f}; // Radial / Lateral coordinate
    float z{0.0f}; // Apical-Basal height coordinate

    UVZPoint() = default;
    UVZPoint(float u_val, float v_val, float z_val = 0.0f) : u(u_val), v(v_val), z(z_val) {}

    float distanceTo(const UVZPoint& other) const {
        float du = u - other.u;
        float dv = v - other.v;
        float dz = z - other.z;
        return std::sqrt(du * du + dv * dv + dz * dz);
    }
};

/**
 * @brief 3D Bounding Box in normalized UV-Z space
 */
struct UVZBounds {
    float min_u{0.0f};
    float min_v{0.0f};
    float min_z{0.0f};
    float max_u{1.0f};
    float max_v{1.0f};
    float max_z{1.0f};

    UVZBounds() = default;
    UVZBounds(float u0, float v0, float u1, float v1, float z0 = 0.0f, float z1 = 1.0f)
        : min_u(u0), min_v(v0), min_z(z0), max_u(u1), max_v(v1), max_z(z1) {}

    bool contains(const UVZPoint& pt) const {
        return pt.u >= min_u && pt.u <= max_u &&
               pt.v >= min_v && pt.v <= max_v &&
               pt.z >= min_z && pt.z <= max_z;
    }
};

/**
 * @brief Evaluates spatial displacement, collision, and shear fields across UV-Z space.
 * Supports symbolic descriptions, algebraic gradient planes, and custom function evaluators.
 */
class UVZFunction {
public:
    enum class FieldType {
        UniformShear,           // Uniform mechanical displacement
        LinearGradientShear,    // Radial gradient shear (e.g. tectorial membrane hinge pivot)
        ParabolicFluidDrag,     // Hagen-Poiseuille fluid flow profile in ampulla
        CollisionPlane,         // Hard contact plane collision
        CustomEvaluator         // User-defined functional mapping
    };

private:
    std::string function_name_{"UniformShear"};
    FieldType type_{FieldType::UniformShear};
    float base_magnitude_{0.0f};
    float shear_angle_rad_{0.0f};
    float slope_u_{0.0f};
    float slope_v_{1.0f};
    std::function<float(float u, float v, float z)> custom_evaluator_{nullptr};

public:
    UVZFunction() = default;

    explicit UVZFunction(float uniform_magnitude, const std::string& name = "UniformShear")
        : function_name_(name), type_(FieldType::UniformShear), base_magnitude_(uniform_magnitude) {}

    static UVZFunction Uniform(float magnitude) {
        return UVZFunction(magnitude, "Uniform Shear Field");
    }

    static UVZFunction TectorialMembraneShear(float max_deflection, float radial_gradient = 1.2f) {
        UVZFunction f;
        f.function_name_ = "Tectorial Membrane Radial Shear";
        f.type_ = FieldType::LinearGradientShear;
        f.base_magnitude_ = max_deflection;
        f.slope_v_ = radial_gradient;
        return f;
    }

    static UVZFunction AmpullaryEndolymphDrag(float flow_velocity_mm_s) {
        UVZFunction f;
        f.function_name_ = "Ampullary Cupular Fluid Drag Profile";
        f.type_ = FieldType::ParabolicFluidDrag;
        f.base_magnitude_ = flow_velocity_mm_s * 0.15f;
        return f;
    }

    static UVZFunction Collision(float plane_height_z, float penetration_strength = 1.0f) {
        UVZFunction f;
        f.function_name_ = "Tectorial Contact Collision Plane";
        f.type_ = FieldType::CollisionPlane;
        f.base_magnitude_ = penetration_strength;
        f.slope_u_ = plane_height_z;
        return f;
    }

    static UVZFunction FromLambda(const std::string& name, std::function<float(float u, float v, float z)> fn) {
        UVZFunction f;
        f.function_name_ = name;
        f.type_ = FieldType::CustomEvaluator;
        f.custom_evaluator_ = fn;
        return f;
    }

    /**
     * @brief Evaluate local displacement / collision intensity at point (u, v, z)
     */
    float evaluate(float u, float v, float z = 1.0f) const {
        switch (type_) {
            case FieldType::UniformShear:
                return base_magnitude_;

            case FieldType::LinearGradientShear:
                // Radial gradient: greater deflection toward outer hair cells (higher v)
                return std::clamp(base_magnitude_ * (0.2f + slope_v_ * v), 0.0f, 1.5f);

            case FieldType::ParabolicFluidDrag: {
                // Parabolic profile: maximum velocity at center (u=0.5, v=0.5)
                float r_sq = (u - 0.5f) * (u - 0.5f) + (v - 0.5f) * (v - 0.5f);
                float profile = std::max(0.0f, 1.0f - (r_sq / 0.25f));
                return base_magnitude_ * profile;
            }

            case FieldType::CollisionPlane: {
                float contact_plane_z = slope_u_; // stored plane height
                if (z >= contact_plane_z) {
                    return (z - contact_plane_z) * base_magnitude_;
                }
                return 0.0f;
            }

            case FieldType::CustomEvaluator:
                if (custom_evaluator_) {
                    return custom_evaluator_(u, v, z);
                }
                return base_magnitude_;
        }
        return base_magnitude_;
    }

    float evaluate(const UVZPoint& pt) const {
        return evaluate(pt.u, pt.v, pt.z);
    }

    const std::string& getName() const { return function_name_; }
    FieldType getType() const { return type_; }
};
