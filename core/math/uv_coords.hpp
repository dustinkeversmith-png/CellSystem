#pragma once
#include <cmath>
#include <algorithm>
#include <iostream>

/**
 * @brief Normalized 2D UV coordinate (range [0.0, 1.0])
 * Used for relative positioning across membranes, sensory patches, and cellular surfaces.
 */
struct UVPoint {
    float u{0.0f}; // Longitudinal axis (e.g. Base [0.0] -> Apex [1.0])
    float v{0.0f}; // Transverse axis (e.g. Inner rows [0.0] -> Outer rows [1.0])

    UVPoint() : u(0.0f), v(0.0f) {}
    UVPoint(float u_val, float v_val) 
        : u(std::clamp(u_val, 0.0f, 1.0f)), 
          v(std::clamp(v_val, 0.0f, 1.0f)) {}

    float distanceTo(const UVPoint& other) const {
        float du = u - other.u;
        float dv = v - other.v;
        return std::sqrt(du * du + dv * dv);
    }

    UVPoint lerp(const UVPoint& target, float t) const {
        t = std::clamp(t, 0.0f, 1.0f);
        return UVPoint(u + (target.u - u) * t, v + (target.v - v) * t);
    }
};

/**
 * @brief Normalized UV bounding region [min_u, min_v] to [max_u, max_v]
 */
struct UVBounds {
    float min_u{0.0f};
    float min_v{0.0f};
    float max_u{1.0f};
    float max_v{1.0f};

    UVBounds() = default;
    UVBounds(float u_min, float v_min, float u_max, float v_max)
        : min_u(std::clamp(u_min, 0.0f, 1.0f)),
          min_v(std::clamp(v_min, 0.0f, 1.0f)),
          max_u(std::clamp(u_max, 0.0f, 1.0f)),
          max_v(std::clamp(v_max, 0.0f, 1.0f)) {}

    bool contains(const UVPoint& pt) const {
        return (pt.u >= min_u && pt.u <= max_u && pt.v >= min_v && pt.v <= max_v);
    }

    float width() const { return std::max(0.0f, max_u - min_u); }
    float height() const { return std::max(0.0f, max_v - min_v); }

    UVPoint center() const {
        return UVPoint((min_u + max_u) * 0.5f, (min_v + max_v) * 0.5f);
    }
};
