#pragma once
#include <string>
#include <vector>
#include <memory>
#include <utility>

#include "ganglion/neurons/neuron_base.hpp"
#include "ganglion/neurons/peripherals/peripheral_base.hpp"
#include "ganglion/neurons/peripherals/dendrite_branch.hpp"
#include "ganglion/neurons/peripherals/dendritic_spine.hpp"
#include "ganglion/neurons/peripherals/glial_endfoot.hpp"
#include "ganglion/neurons/peripherals/microglial_tentacle.hpp"
#include "ganglion/neurons/dendrite/dendrite.hpp"

#include "ganglion/neurons/receptors/ampa_receptor.hpp"
#include "ganglion/neurons/receptors/nmda_receptor.hpp"
#include "ganglion/neurons/receptors/gaba_a_receptor.hpp"
#include "ganglion/neurons/receptors/nicotinic_ach_receptor.hpp"
#include "ganglion/neurons/receptors/purinergic_receptor.hpp"

#include "ganglion/neurons/axon/axon_base.hpp"
#include "ganglion/neurons/axon/myelinated_axon.hpp"
#include "ganglion/neurons/axon/unmyelinated_axon.hpp"
#include "ganglion/neurons/axon/axon_chain.hpp"

/**
 * @brief Fluent Builder for assembling infinitely customizable neurons, interneurons, and glial cells.
 */
class NeuronBuilder {
private:
    std::string name_{"Custom Neuron"};
    std::string neuron_type_{"Neuron"};
    std::string neuron_role_{"sensory"};
    UVPoint position_{0.0f, 0.0f};

    std::vector<std::shared_ptr<PeripheralProcessBase>> peripherals_{};
    std::shared_ptr<AxonBase> axon_{nullptr};

public:
    NeuronBuilder() = default;

    NeuronBuilder& named(const std::string& name) {
        name_ = name;
        return *this;
    }

    NeuronBuilder& withType(const std::string& type) {
        neuron_type_ = type;
        return *this;
    }

    NeuronBuilder& withRole(const std::string& role) {
        neuron_role_ = role;
        return *this;
    }

    NeuronBuilder& withPosition(float u, float v) {
        position_ = UVPoint(u, v);
        return *this;
    }

    /**
     * @brief Attach a primary sensory dendrite with an AMPA receptor
     */
    NeuronBuilder& withSensoryDendrite(
        const std::string& name = "Primary Sensory Dendrite",
        float length_um = 120.0f,
        float diameter_um = 2.0f,
        float max_conductance_nS = 4.0f
    ) {
        auto dendrite = std::make_shared<Dendrite>(name, length_um, diameter_um);
        peripherals_.push_back(dendrite);
        return *this;
    }

    /**
     * @brief Attach a customizable dendritic branch with specific receptors
     */
    NeuronBuilder& withDendriticBranch(
        const std::string& name = "Dendrite Branch",
        float length_um = 150.0f,
        float diameter_um = 2.5f,
        const std::string& primary_receptor = "AMPA"
    ) {
        auto branch = std::make_shared<DendriteBranch>(name, length_um, diameter_um);
        if (primary_receptor == "AMPA") {
            branch->addReceptor(std::make_shared<AMPAReceptor>(4.0f));
        } else if (primary_receptor == "NMDA") {
            branch->addReceptor(std::make_shared<NMDAReceptor>(3.0f));
        } else if (primary_receptor == "GABA_A") {
            branch->addReceptor(std::make_shared<GABAAReceptor>(3.5f));
        } else if (primary_receptor == "ACh") {
            branch->addReceptor(std::make_shared<NicotinicAChReceptor>(4.5f));
        } else if (primary_receptor == "Purinergic") {
            branch->addReceptor(std::make_shared<PurinergicReceptor>(5.0f));
        }
        peripherals_.push_back(branch);
        return *this;
    }

    /**
     * @brief Attach dendritic spines to the most recent dendritic branch
     */
    NeuronBuilder& withSpines(
        size_t spine_count,
        DendriticSpine::SpineType morphology = DendriticSpine::SpineType::Mushroom
    ) {
        if (!peripherals_.empty()) {
            auto branch = std::dynamic_pointer_cast<DendriteBranch>(peripherals_.back());
            if (branch) {
                for (size_t i = 0; i < spine_count; ++i) {
                    auto spine = std::make_shared<DendriticSpine>(
                        "Spine_" + std::to_string(i),
                        morphology
                    );
                    spine->addReceptor(std::make_shared<AMPAReceptor>(2.0f));
                    spine->addReceptor(std::make_shared<NMDAReceptor>(2.0f));
                    branch->addSpine(spine);
                }
            }
        }
        return *this;
    }

    /**
     * @brief Attach astrocyte perivascular / perisynaptic glial end-feet
     */
    NeuronBuilder& withGlialEndfoot(
        const std::string& target_structure = "Cerebral Capillary (BBB)",
        float length_um = 60.0f,
        float footplate_radius_um = 5.0f
    ) {
        peripherals_.push_back(std::make_shared<GlialEndfoot>(
            "Astrocyte Endfoot (" + target_structure + ")",
            target_structure,
            length_um,
            footplate_radius_um
        ));
        return *this;
    }

    /**
     * @brief Attach microglial ramified surveillance tentacles
     */
    NeuronBuilder& withSurveillanceTentacles(
        size_t count = 6,
        float length_um = 80.0f
    ) {
        for (size_t i = 0; i < count; ++i) {
            peripherals_.push_back(std::make_shared<MicroglialTentacle>(
                "Surveillance Tentacle " + std::to_string(i + 1),
                length_um
            ));
        }
        return *this;
    }

    /**
     * @brief Attach an arbitrary custom peripheral process
     */
    NeuronBuilder& withPeripheral(std::shared_ptr<PeripheralProcessBase> peripheral) {
        if (peripheral) peripherals_.push_back(peripheral);
        return *this;
    }

    /**
     * @brief Configure heavily myelinated fast axon
     */
    NeuronBuilder& withMyelinatedAxon(
        float velocity_mps = 35.0f,
        float length_mm = 50.0f,
        float diameter_um = 8.0f
    ) {
        axon_ = std::make_shared<MyelinatedAxon>(velocity_mps, length_mm, diameter_um);
        return *this;
    }

    /**
     * @brief Configure unmyelinated slow axon
     */
    NeuronBuilder& withUnmyelinatedAxon(
        float velocity_mps = 1.5f,
        float length_mm = 10.0f,
        float diameter_um = 1.0f
    ) {
        axon_ = std::make_shared<UnmyelinatedAxon>(velocity_mps, length_mm, diameter_um);
        return *this;
    }

    /**
     * @brief Configure branching axon chain with recurrent collaterals
     */
    NeuronBuilder& withAxonChain(
        size_t collateral_count = 2,
        float velocity_mps = 30.0f,
        float length_mm = 30.0f
    ) {
        axon_ = std::make_shared<AxonChain>("Branching Axon Tree", collateral_count, velocity_mps, length_mm);
        return *this;
    }

    NeuronBuilder& withAxon(std::shared_ptr<AxonBase> axon) {
        axon_ = axon;
        return *this;
    }

    NeuronBuilder& withoutAxon() {
        axon_ = nullptr;
        return *this;
    }

    /**
     * @brief Construct and configure the polymorphic NeuronBase instance
     */
    std::shared_ptr<NeuronBase> buildShared() {
        auto neuron = std::make_shared<NeuronBase>(name_, position_);
        neuron->setNeuronType(neuron_type_);
        neuron->setNeuronRole(neuron_role_);
        for (auto& p : peripherals_) {
            neuron->addPeripheral(p);
        }
        if (axon_) {
            neuron->setAxon(axon_);
        } else {
            neuron->setAxon(nullptr);
        }
        return neuron;
    }

    NeuronBase build() {
        NeuronBase neuron(name_, position_);
        neuron.setNeuronType(neuron_type_);
        neuron.setNeuronRole(neuron_role_);
        for (auto& p : peripherals_) {
            neuron.addPeripheral(p);
        }
        if (axon_) {
            neuron.setAxon(axon_);
        } else {
            neuron.setAxon(nullptr);
        }
        return neuron;
    }
};
