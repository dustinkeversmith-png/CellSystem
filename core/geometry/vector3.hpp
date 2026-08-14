#pragma once
#include <cmath>
#include <iostream>

/**
 * @brief 3D Vector for angular velocity (rad/s or deg/s) and linear acceleration (m/s^2 or g)
 */
struct Vector3 {
    float x{0.0f}; // Lateral / Horizontal axis (Yaw rotation, Left-Right acceleration)
    float y{0.0f}; // Anterior / Superior axis (Pitch rotation, Forward-Backward acceleration)
    float z{0.0f}; // Posterior / Vertical axis (Roll rotation, Up-Down / Gravitational acceleration)

    Vector3() = default;
    Vector3(float x_val, float y_val, float z_val) : x(x_val), y(y_val), z(z_val) {}

    float length() const {
        return std::sqrt(x * x + y * y + z * z);
    }

    Vector3 normalized() const {
        float len = length();
        if (len <= 0.00001f) return Vector3(0.0f, 0.0f, 0.0f);
        return Vector3(x / len, y / len, z / len);
    }

    float dot(const Vector3& other) const {
        return x * other.x + y * other.y + z * other.z;
    }

    Vector3 cross(const Vector3& other) const {
        return Vector3(
            y * other.z - z * other.y,
            z * other.x - x * other.z,
            x * other.y - y * other.x
        );
    }

    Vector3 operator+(const Vector3& other) const { return Vector3(x + other.x, y + other.y, z + other.z); }
    Vector3 operator-(const Vector3& other) const { return Vector3(x - other.x, y - other.y, z - other.z); }
    Vector3 operator*(float scalar) const { return Vector3(x * scalar, y * scalar, z * scalar); }
};
