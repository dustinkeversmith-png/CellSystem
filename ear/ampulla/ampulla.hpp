#pragma once
#include <string>
#include <memory>
#include "cupula.hpp"
#include "crista_ampullaris.hpp"
#include "fluid/fluid.hpp"

/**
 * @brief Ampulla: Dilated spherical chamber at the terminal of each semicircular duct.
 * Encloses the gelatinous Cupula and sensory Crista Ampullaris.
 */
class Ampulla {
public:
    enum class AmpullaType {
        Anterior,
        Posterior,
        Lateral
    };

private:
    std::string name_{"Lateral Ampulla"};
    AmpullaType type_{AmpullaType::Lateral};
    float radius_mm_{0.8f};          // Ampullary chamber radius (~0.8 mm dilation)
    Cupula cupula_{};
    CristaAmpullaris crista_{};
    Endolymph endolymph_{80.0f};

public:
    Ampulla() : crista_("Lateral Crista Ampullaris", 8) {
        setType(AmpullaType::Lateral);
    }

    explicit Ampulla(AmpullaType type, size_t cell_count = 8)
        : type_(type), crista_("Crista Ampullaris", cell_count) {
        setType(type);
    }

    void setType(AmpullaType type) {
        type_ = type;
        switch (type) {
            case AmpullaType::Lateral:
                name_ = "Lateral (Horizontal) Ampulla";
                crista_ = CristaAmpullaris("Lateral Crista Ampullaris", 8);
                break;
            case AmpullaType::Anterior:
                name_ = "Anterior (Superior) Ampulla";
                crista_ = CristaAmpullaris("Anterior Crista Ampullaris", 8);
                break;
            case AmpullaType::Posterior:
                name_ = "Posterior Ampulla";
                crista_ = CristaAmpullaris("Posterior Crista Ampullaris", 8);
                break;
        }
    }

    /**
     * @brief Process endolymph flow through the ampullary chamber:
     * Flow -> Cupula displacement -> Crista hair cell stereocilia deflection -> Intracellular transduction
     */
    void processFlow(float flow_velocity_mm_s) {
        // 1. Deflect cupula
        float deflection_deg = cupula_.updateFlow(flow_velocity_mm_s);
        
        // 2. Deflect crista hair cells
        float normalized_shear = cupula_.getNormalizedShearDisplacement();
        crista_.deflectHairCells(normalized_shear, endolymph_);
    }

    void reset() {
        cupula_.reset();
        crista_.reset();
    }

    const std::string& getName() const { return name_; }
    AmpullaType getType() const { return type_; }
    Cupula& getCupula() { return cupula_; }
    const Cupula& getCupula() const { return cupula_; }
    CristaAmpullaris& getCrista() { return crista_; }
    const CristaAmpullaris& getCrista() const { return crista_; }
};
