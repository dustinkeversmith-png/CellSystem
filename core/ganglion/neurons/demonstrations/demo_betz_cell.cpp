#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <memory>

#include "ganglion/neurons/builder/neuron_builder.hpp"

void printHeader(const std::string& title) {
    std::cout << "\n" << std::string(92, '=') << "\n";
    std::cout << "  " << title << "\n";
    std::cout << std::string(92, '=') << "\n";
}

int main() {
    printHeader("DEMONSTRATION: GIANT BETZ PYRAMIDAL CELL (LAYER Vb MOTOR CORTEX)");

    std::cout << "Description:\n";
    std::cout << "  Demonstrates a giant Betz cell built via NeuronBuilder from Layer Vb of the primary motor cortex (M1).\n";
    std::cout << "  Features the largest soma in the human CNS (~100 um), massive apical and basal dendritic arbors,\n";
    std::cout << "  and an ultra-fast giant myelinated corticospinal axon (>75 m/s) driving voluntary motor execution.\n\n";

    // Assemble Giant Betz Cell with 1 giant apical trunk (10 spines) and 5 basal trees
    NeuronBuilder builder;
    builder.named("Giant Betz Cell (Layer Vb Motor Cortex)")
           .withType("BetzCell")
           .withRole("corticospinal_upper_motor")
           .withPosition(0.50f, 0.50f)
           .withDendriticBranch("Giant Apical Dendrite Trunk", 800.0f, 7.0f, "AMPA")
           .withSpines(10, DendriticSpine::SpineType::Mushroom);

    for (int i = 0; i < 5; ++i) {
        builder.withDendriticBranch("Giant Basal Dendritic Tree " + std::to_string(i + 1), 350.0f, 4.5f, "AMPA");
    }

    builder.withMyelinatedAxon(75.0f, 900.0f, 20.0f); // 75 m/s, 900 mm to spinal lumbar cord

    std::shared_ptr<NeuronBase> betz_cell = builder.buildShared();

    std::cout << "1. Giant Structural Metrics:\n";
    std::cout << "  - Cell Name: " << betz_cell->getName() << "\n";
    std::cout << "  - Cell Type: " << betz_cell->getNeuronType() << " | Role: " << betz_cell->getNeuronRole() << "\n";
    std::cout << "  - Dendritic Trees: " << betz_cell->getPeripheralCount() << " massive arborizations (1 Giant Apical + 5 Basal Trees)\n";
    
    auto apical = std::dynamic_pointer_cast<DendriteBranch>(betz_cell->getPeripherals()[0]);
    std::cout << "  - Giant Apical Trunk: Length = " << apical->getLength() << " um | Spine Count = "
              << apical->getSpineCount() << " mushroom spines\n";
    std::cout << "  - Corticospinal Axon: " << betz_cell->getAxon()->getName()
              << " (Conduction Velocity = " << betz_cell->getAxon()->getConductionVelocity() << " m/s, Length = "
              << betz_cell->getAxon()->getLength() << " mm)\n";

    std::cout << "\n2. Voluntary Movement Command (High-Amplitude Cortical Drive = 1000 uM Glutamate):\n";
    betz_cell->receiveSynapticInput(0, 1000.0f);
    betz_cell->receiveSynapticInput(1, 800.0f);

    bool fired = betz_cell->stepNeuron();

    std::cout << "  - Giant Soma / Axon Hillock Potential: " << betz_cell->getAxonHillockPotential() << " mV\n";
    std::cout << "  - Corticospinal Tract Spike: " << (fired ? ">> RAPID CORTICOSPINAL ACTION POTENTIAL FIRED!" : "Subthreshold") << "\n";
    std::cout << "  - Axonal Membrane Spike Peak: " << betz_cell->getAxon()->getPotential() << " mV\n";

    float conduction_time_ms = (betz_cell->getAxon()->getLength() / 1000.0f) / (betz_cell->getAxon()->getConductionVelocity()) * 1000.0f;
    std::cout << "  - Time to reach lumbar spinal cord (1 meter): ~" << conduction_time_ms
              << " milliseconds (Ultra-fast reaction time!)\n";

    printHeader("BETZ CELL DEMONSTRATION COMPLETE");
    return 0;
}
