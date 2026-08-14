#pragma once
#include "render_math.hpp"
#include <cmath>
#include <algorithm>
#include <iostream>

namespace RenderEngine {

/**
 * @brief Interactive 3D Camera with Orbital, Pan, Zoom, and Demonstration Presets.
 */
class Camera3D {
public:
    enum class PresetView {
        Isometric,          // Standard 3D 45-degree angle
        ApicalCloseUp,      // Focused on apical cuticular plate & stereocilia tips
        NucleusFocus,       // Translucent soma view focusing on the internal nucleus
        TopDownUV,          // Top-down orthographic/perspective UV projection
        SynapseBase,        // Basolateral synaptic cleft & active zone
        NeuronArborOverview // Wide overview of extended dendritic trees and axonal projections
    };

private:
    Vec3 target_{0.0f, 0.0f, 15.0f}; // Orbit center point (um)
    float distance_{45.0f};           // Distance to target (um)
    float yaw_deg_{35.0f};            // Horizontal azimuth angle
    float pitch_deg_{25.0f};          // Vertical elevation angle
    float fov_deg_{45.0f};            // Field of view
    float aspect_ratio_{16.0f / 9.0f};
    float near_clip_{0.1f};
    float far_clip_{1000.0f};

public:
    Camera3D() = default;

    /**
     * @brief Orbit rotation around target point
     */
    void orbit(float delta_yaw_deg, float delta_pitch_deg) {
        yaw_deg_ += delta_yaw_deg;
        pitch_deg_ = std::clamp(pitch_deg_ + delta_pitch_deg, -89.0f, 89.0f);
    }

    /**
     * @brief Zoom in / out (dolly distance)
     */
    void zoom(float delta_distance) {
        distance_ = std::clamp(distance_ + delta_distance, 1.0f, 500.0f);
    }

    /**
     * @brief Pan target point in screen-space
     */
    void pan(float delta_x, float delta_y) {
        float yaw_rad = yaw_deg_ * 3.1415926535f / 180.0f;
        Vec3 right{std::cos(yaw_rad), -std::sin(yaw_rad), 0.0f};
        Vec3 up{0.0f, 0.0f, 1.0f};

        target_ = target_ + (right * delta_x) + (up * delta_y);
    }

    /**
     * @brief Apply camera preset tailored for specific cellular demonstrations
     */
    void applyPreset(PresetView preset, float cell_height = 30.0f, float cell_radius = 5.0f) {
        switch (preset) {
            case PresetView::Isometric:
                target_ = Vec3(0.0f, 0.0f, cell_height * 0.5f);
                distance_ = cell_height * 1.6f;
                yaw_deg_ = 40.0f;
                pitch_deg_ = 25.0f;
                break;

            case PresetView::ApicalCloseUp:
                target_ = Vec3(0.0f, 0.0f, cell_height + 2.0f);
                distance_ = cell_radius * 3.5f;
                yaw_deg_ = 30.0f;
                pitch_deg_ = 15.0f;
                break;

            case PresetView::NucleusFocus:
                target_ = Vec3(0.0f, 0.0f, cell_height * 0.35f);
                distance_ = cell_radius * 2.8f;
                yaw_deg_ = 45.0f;
                pitch_deg_ = 10.0f;
                break;

            case PresetView::TopDownUV:
                target_ = Vec3(0.0f, 0.0f, cell_height);
                distance_ = cell_radius * 3.0f;
                yaw_deg_ = 0.0f;
                pitch_deg_ = 89.0f;
                break;

            case PresetView::SynapseBase:
                target_ = Vec3(0.0f, 0.0f, 2.0f);
                distance_ = cell_radius * 3.0f;
                yaw_deg_ = 60.0f;
                pitch_deg_ = -15.0f;
                break;

            case PresetView::NeuronArborOverview:
                target_ = Vec3(0.0f, 0.0f, 100.0f);
                distance_ = 450.0f;
                yaw_deg_ = 45.0f;
                pitch_deg_ = 20.0f;
                break;
        }
    }

    /**
     * @brief Computes 3D eye position from orbital angles
     */
    Vec3 getEyePosition() const {
        float yaw_rad = yaw_deg_ * 3.1415926535f / 180.0f;
        float pitch_rad = pitch_deg_ * 3.1415926535f / 180.0f;

        float x = target_.x + distance_ * std::cos(pitch_rad) * std::sin(yaw_rad);
        float y = target_.y + distance_ * std::cos(pitch_rad) * std::cos(yaw_rad);
        float z = target_.z + distance_ * std::sin(pitch_rad);

        return {x, y, z};
    }

    Mat4 getViewMatrix() const {
        return Mat4::LookAt(getEyePosition(), target_, Vec3(0.0f, 0.0f, 1.0f));
    }

    Mat4 getProjectionMatrix() const {
        return Mat4::Perspective(fov_deg_ * 3.1415926535f / 180.0f, aspect_ratio_, near_clip_, far_clip_);
    }

    void setAspectRatio(float aspect) { aspect_ratio_ = aspect; }
    const Vec3& getTarget() const { return target_; }
    float getDistance() const { return distance_; }
    float getYaw() const { return yaw_deg_; }
    float getPitch() const { return pitch_deg_; }
};

} // namespace RenderEngine
