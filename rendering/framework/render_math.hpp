#pragma once
#include <cmath>
#include <array>
#include <iostream>

namespace RenderEngine {

struct Vec3 {
    float x{0.0f}, y{0.0f}, z{0.0f};

    Vec3() = default;
    Vec3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}

    Vec3 operator+(const Vec3& o) const { return {x + o.x, y + o.y, z + o.z}; }
    Vec3 operator-(const Vec3& o) const { return {x - o.x, y - o.y, z - o.z}; }
    Vec3 operator*(float s) const       { return {x * s, y * s, z * s}; }
    Vec3 operator/(float s) const       { return {x / s, y / s, z / s}; }

    float length() const {
        return std::sqrt(x * x + y * y + z * z);
    }

    Vec3 normalized() const {
        float l = length();
        return (l > 1e-6f) ? (*this / l) : Vec3(0, 0, 0);
    }

    static float dot(const Vec3& a, const Vec3& b) {
        return a.x * b.x + a.y * b.y + a.z * b.z;
    }

    static Vec3 cross(const Vec3& a, const Vec3& b) {
        return {
            a.y * b.z - a.z * b.y,
            a.z * b.x - a.x * b.z,
            a.x * b.y - a.y * b.x
        };
    }
};

struct Mat4 {
    std::array<float, 16> m{
        1, 0, 0, 0,
        0, 1, 0, 0,
        0, 0, 1, 0,
        0, 0, 0, 1
    };

    static Mat4 Identity() {
        return Mat4();
    }

    static Mat4 LookAt(const Vec3& eye, const Vec3& target, const Vec3& up) {
        Vec3 f = (target - eye).normalized();
        Vec3 s = Vec3::cross(f, up).normalized();
        Vec3 u = Vec3::cross(s, f);

        Mat4 res;
        res.m = {
             s.x,  u.x, -f.x, 0.0f,
             s.y,  u.y, -f.y, 0.0f,
             s.z,  u.z, -f.z, 0.0f,
            -Vec3::dot(s, eye), -Vec3::dot(u, eye), Vec3::dot(f, eye), 1.0f
        };
        return res;
    }

    static Mat4 Perspective(float fov_rad, float aspect, float near_z, float far_z) {
        float tan_half_fov = std::tan(fov_rad * 0.5f);
        Mat4 res;
        res.m.fill(0.0f);
        res.m[0]  = 1.0f / (aspect * tan_half_fov);
        res.m[5]  = 1.0f / tan_half_fov;
        res.m[10] = -(far_z + near_z) / (far_z - near_z);
        res.m[11] = -1.0f;
        res.m[14] = -(2.0f * far_z * near_z) / (far_z - near_z);
        return res;
    }

    Vec3 transformPoint(const Vec3& p) const {
        float x = p.x * m[0] + p.y * m[4] + p.z * m[8]  + m[12];
        float y = p.x * m[1] + p.y * m[5] + p.z * m[9]  + m[13];
        float z = p.x * m[2] + p.y * m[6] + p.z * m[10] + m[14];
        float w = p.x * m[3] + p.y * m[7] + p.z * m[11] + m[15];
        return (std::abs(w) > 1e-6f) ? Vec3(x / w, y / w, z / w) : Vec3(x, y, z);
    }
};

} // namespace RenderEngine
