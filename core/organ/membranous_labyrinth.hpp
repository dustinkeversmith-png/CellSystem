#pragma once
#include <iostream>
#include <memory>
#include <string>

#include "geometry/vector3.hpp"
#include "canals/semicircular_canal.hpp"
#include "ducts/semicircular_duct.hpp"
#include "ducts/common_crus.hpp"
#include "ducts/ductus_reuniens.hpp"
#include "ducts/endolymphatic_duct.hpp"
#include "ampulla/ampulla.hpp"
#include "sac/utricle.hpp"
#include "sac/saccule.hpp"
#include "sac/endolymphatic_sac.hpp"
#include "ganglion/vestibular_ganglion.hpp"
#include "nerve/vestibular_nerve.hpp"

/**
 * @brief Membranous Labyrinth (Labyrinthus Membranaceus):
 * The complete interconnected continuous epithelial system of fluid-filled ducts and sacs
 * comprising the peripheral vestibular and auditory organs.
 */
class MembranousLabyrinth {
private:
    // 1. Semicircular Canals & Ducts (3 orthogonal loops)
    SemicircularCanal anterior_canal_{SemicircularCanal::CanalPlane::Anterior};
    SemicircularCanal posterior_canal_{SemicircularCanal::CanalPlane::Posterior};
    SemicircularCanal lateral_canal_{SemicircularCanal::CanalPlane::Lateral};

    // 2. Ampullae (3 dilated sensory chambers)
    Ampulla anterior_ampulla_{Ampulla::AmpullaType::Anterior, 8};
    Ampulla posterior_ampulla_{Ampulla::AmpullaType::Posterior, 8};
    Ampulla lateral_ampulla_{Ampulla::AmpullaType::Lateral, 8};

    // 3. Connecting Ducts
    CommonCrus common_crus_{};
    DuctusReuniens ductus_reuniens_{};
    EndolymphaticDuct endolymphatic_duct_{};

    // 4. Vestibular Sacs
    Utricle utricle_{};
    Saccule saccule_{};
    EndolymphaticSac endolymphatic_sac_{};

    // 5. Ganglion & Nerve Trunk
    VestibularGanglion vestibular_ganglion_{};
    VestibularNerve vestibular_nerve_{};

public:
    MembranousLabyrinth() = default;

    /**
     * @brief Process complete 3D head kinematics:
     * 1. 3D Angular acceleration -> Inertial endolymph flow in the 3 semicircular ducts.
     * 2. Duct flow into respective Ampullae -> Cupular displacement -> Crista hair cell deflection & transduction.
     * 3. Return flow through Common Crus and Utricle.
     * 4. 3D Linear acceleration and Gravity -> Otoconia crystal displacement in Utricle & Saccule -> Macular transduction.
     * 5. Neural integration in Scarpa's Ganglion (Superior & Inferior divisions) -> Vestibular Nerve spike train.
     */
    void processHeadKinematics(
        const Vector3& angular_acceleration_rad_s2,
        const Vector3& linear_acceleration_mps2,
        const Vector3& gravity_mps2 = Vector3(0.0f, 0.0f, -9.81f)
    ) {
        // --- Stage 1: Semicircular Ducts Flow ---
        float ant_flow = anterior_canal_.getSemicircularDuct()->computeInertialFlow(angular_acceleration_rad_s2);
        float post_flow = posterior_canal_.getSemicircularDuct()->computeInertialFlow(angular_acceleration_rad_s2);
        float lat_flow = lateral_canal_.getSemicircularDuct()->computeInertialFlow(angular_acceleration_rad_s2);

        

        // --- Stage 2: Ampullary Cupula & Crista Activation ---
        anterior_ampulla_.processFlow(ant_flow);
        posterior_ampulla_.processFlow(post_flow);
        lateral_ampulla_.processFlow(lat_flow);

        // --- Stage 3: Common Crus Return Flow ---
        common_crus_.mergeReturnFlow(ant_flow, post_flow);

        // --- Stage 4: Otolith Organs (Utricle & Saccule) ---
        utricle_.processMotion(linear_acceleration_mps2, gravity_mps2);
        saccule_.processMotion(linear_acceleration_mps2, gravity_mps2);

        // --- Stage 5: Fluid Balance (Ductus Reuniens & Endolymphatic Sac) ---
        ductus_reuniens_.equilibratePressure(saccule_.getVolume(), 10.0f);
        endolymphatic_duct_.drainExcessFluid(0.02f);
        endolymphatic_sac_.performPhagocytosis(0.01f);

        // --- Stage 6: Vestibular Ganglion (Scarpa's Ganglion) Neural Transmission ---
        // Superior Division: Anterior Ampulla + Lateral Ampulla + Utricle
        int sup_spikes = 0;
        sup_spikes += vestibular_ganglion_.stepDivision(anterior_ampulla_.getCrista().getHairCells(), VestibularGanglion::Division::Superior);
        sup_spikes += vestibular_ganglion_.stepDivision(lateral_ampulla_.getCrista().getHairCells(), VestibularGanglion::Division::Superior);
        sup_spikes += vestibular_ganglion_.stepDivision(utricle_.getMacula().getHairCells(), VestibularGanglion::Division::Superior);

        // Inferior Division: Posterior Ampulla + Saccule
        int inf_spikes = 0;
        inf_spikes += vestibular_ganglion_.stepDivision(posterior_ampulla_.getCrista().getHairCells(), VestibularGanglion::Division::Inferior);
        inf_spikes += vestibular_ganglion_.stepDivision(saccule_.getMacula().getHairCells(), VestibularGanglion::Division::Inferior);

        // --- Stage 7: Vestibular Nerve Trunk ---
        vestibular_nerve_.collectSpikes(vestibular_ganglion_, sup_spikes + inf_spikes);
    }

    void reset() {
        anterior_canal_.getSemicircularDuct()->resetFlow();
        posterior_canal_.getSemicircularDuct()->resetFlow();
        lateral_canal_.getSemicircularDuct()->resetFlow();
        anterior_ampulla_.reset();
        posterior_ampulla_.reset();
        lateral_ampulla_.reset();
        common_crus_.resetFlow();
        utricle_.reset();
        saccule_.reset();
        vestibular_ganglion_.reset();
        vestibular_nerve_.reset();
    }

    // Accessors
    SemicircularCanal& getAnteriorCanal() { return anterior_canal_; }
    SemicircularCanal& getPosteriorCanal() { return posterior_canal_; }
    SemicircularCanal& getLateralCanal() { return lateral_canal_; }

    Ampulla& getAnteriorAmpulla() { return anterior_ampulla_; }
    Ampulla& getPosteriorAmpulla() { return posterior_ampulla_; }
    Ampulla& getLateralAmpulla() { return lateral_ampulla_; }

    CommonCrus& getCommonCrus() { return common_crus_; }
    DuctusReuniens& getDuctusReuniens() { return ductus_reuniens_; }
    Utricle& getUtricle() { return utricle_; }
    Saccule& getSaccule() { return saccule_; }
    EndolymphaticSac& getEndolymphaticSac() { return endolymphatic_sac_; }

    VestibularGanglion& getVestibularGanglion() { return vestibular_ganglion_; }
    const VestibularGanglion& getVestibularGanglion() const { return vestibular_ganglion_; }
    VestibularNerve& getVestibularNerve() { return vestibular_nerve_; }
    const VestibularNerve& getVestibularNerve() const { return vestibular_nerve_; }
};
