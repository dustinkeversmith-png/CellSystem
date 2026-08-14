#pragma once
#include "canal_base.hpp"
#include "ducts/semicircular_duct.hpp"

/**
 * @brief Bony Semicircular Canal enclosing the membranous semicircular duct and perilymphatic space.
 */
class SemicircularCanal : public CanalBase {
public:
    enum class CanalPlane {
        Anterior,
        Posterior,
        Lateral
    };

private:
    CanalPlane plane_{CanalPlane::Lateral};
    std::shared_ptr<SemicircularDuct> semicircular_duct_{nullptr};

public:
    SemicircularCanal() : CanalBase("Lateral Bony Semicircular Canal", 0.85f, 20.0f) {
        setPlane(CanalPlane::Lateral);
    }

    explicit SemicircularCanal(CanalPlane plane) : CanalBase("Bony Semicircular Canal", 0.85f, 20.0f) {
        setPlane(plane);
    }

    void setPlane(CanalPlane plane) {
        plane_ = plane;
        switch (plane) {
            case CanalPlane::Lateral:
                name_ = "Lateral Bony Semicircular Canal";
                semicircular_duct_ = std::make_shared<SemicircularDuct>(SemicircularDuct::DuctOrientation::Lateral_Horizontal);
                break;
            case CanalPlane::Anterior:
                name_ = "Anterior Bony Semicircular Canal";
                semicircular_duct_ = std::make_shared<SemicircularDuct>(SemicircularDuct::DuctOrientation::Anterior_Superior);
                break;
            case CanalPlane::Posterior:
                name_ = "Posterior Bony Semicircular Canal";
                semicircular_duct_ = std::make_shared<SemicircularDuct>(SemicircularDuct::DuctOrientation::Posterior);
                break;
        }
        enclosed_duct_ = semicircular_duct_;
    }

    CanalPlane getPlane() const { return plane_; }
    std::shared_ptr<SemicircularDuct> getSemicircularDuct() const { return semicircular_duct_; }
};
